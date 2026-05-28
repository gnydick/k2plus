// Support for the Chipsea CS1237 24-bit load-cell ADC
//
// Copyright (C) 2025  K2 Plus mainline-integration project
//
// This file may be distributed under the terms of the GNU GPLv3 license.
//
// Hardware notes:
//   - 2-wire interface: SCK (host drives) + SDO (sensor drives normally;
//     host drives only while sending an opcode).
//   - 24-bit signed conversion. Sample rate / PGA gain / reference source
//     selectable via a single 8-bit configuration register.
//   - DRDY signalling: SDO transitions high→low when a new conversion is
//     ready to be clocked out.
//
// Protocol (per CS1237 datasheet — verified against a known-working CS1237
// driver in production firmware):
//
//   normal sample read:
//       wait SDO low → clock 24 SCK pulses, sampling SDO on each high phase
//       (gives the 24-bit signed result MSB-first) → emit 3 trailing clocks
//       so the chip retains its programmed rate/gain.
//   write config register:
//       clock 24 sample bits → switch SDO to host output → clock 7-bit
//       opcode 0x65 MSB-first → 1 gap clock → clock the 8-bit cfg byte
//       MSB-first → switch SDO back to input → 1 finishing clock.
//   read config register:
//       same as write, but opcode 0x56 → 1 gap clock → switch SDO back to
//       input → clock the 8-bit register read MSB-first → 1 finishing
//       clock.
//
// Driver layout:
//   - Mirrors src/sensor_hx71x.c (the existing 2-wire load-cell driver):
//     same timer/task split, same `sensor_bulk` framing (4-byte LE int32
//     samples), same `trigger_analog` attachment pattern. That lets
//     klippy/extras/load_cell.py and load_cell_probe.py consume CS1237
//     samples without any host-side special-casing.
//   - At start-of-stream the host's requested config byte is written and
//     read back; mismatches surface as `SAMPLE_ERROR_CFG_MISMATCH` so the
//     host can fail loudly rather than silently produce wrong gain/rate.

#include <stdbool.h>
#include <stdint.h>
#include "autoconf.h"           // CONFIG_*
#include "basecmd.h"            // oid_alloc
#include "board/gpio.h"
#include "board/irq.h"          // irq_disable
#include "board/misc.h"         // timer_read_time
#include "command.h"            // DECL_COMMAND
#include "sched.h"              // sched_add_timer / DECL_TASK
#include "sensor_bulk.h"        // sensor_bulk_report
#include "trigger_analog.h"     // trigger_analog_update

// CS1237 opcodes (datasheet §"Command set").
#define CS1237_CMD_WRITE_CFG    0x65
#define CS1237_CMD_READ_CFG     0x56

#define BYTES_PER_SAMPLE        4
#define SAMPLE_ERROR_DESYNC         (1L << 31)
#define SAMPLE_ERROR_CFG_MISMATCH   (1L << 30)

// SCK half-cycle delay. CS1237 t_SCK_min is ~100 ns; we hold each half
// for at least ~200ns via a short timer-spin (mirrors hx71x_delay_noirq).
#define CS_MIN_PULSE_TIME       nsecs_to_ticks(200)

struct cs1237_adc {
    struct timer timer;
    uint8_t flags;
    uint8_t target_cfg;       // requested config-register value (host-set)
    uint8_t current_cfg;      // last value read back from the chip
    uint32_t rest_ticks;
    uint32_t last_error;
    uint8_t sclk_pin;
    uint8_t sdo_pin;
    struct gpio_out sclk;
    struct gpio_in  sdo_in;
    struct sensor_bulk sb;
    struct trigger_analog *ta;
};

enum {
    CS_PENDING    = 1 << 0,   // task should service a sample / cfg step
    CS_OVERFLOW   = 1 << 1,   // last cycle missed a sample
    CS_CFG_DIRTY  = 1 << 2,   // target_cfg differs from current_cfg
    CS_CFG_PHASE  = 1 << 3,   // 0 = write next, 1 = verify next
};

static struct task_wake cs1237_wake;

static uint32_t
nsecs_to_ticks(uint32_t ns)
{
    return timer_from_us(ns * 1000) / 1000000;
}

// Pause for ~200ns. Splits irq-disabled and irq-enabled variants so we
// can use the noirq form during a tight read loop without starving other
// timers.
static void
cs1237_delay_noirq(void)
{
    if (CONFIG_MACH_AVR) {
        asm("nop\n    nop");
        return;
    }
    uint32_t end = timer_read_time() + CS_MIN_PULSE_TIME;
    while (timer_is_before(timer_read_time(), end))
        ;
}

static void
cs1237_delay(void)
{
    if (CONFIG_MACH_AVR)
        return;
    uint32_t end = timer_read_time() + CS_MIN_PULSE_TIME;
    while (timer_is_before(timer_read_time(), end))
        irq_poll();
}

/****************************************************************
 * Low-level bit-banging
 ****************************************************************/

// Single SCK pulse with SDO read on the high phase. Returns the SDO bit
// observed while SCK was high (CS1237 updates SDO on the falling edge,
// so the high phase is the stable window).
static inline uint8_t
cs1237_pulse_in(struct cs1237_adc *cs)
{
    gpio_out_toggle_noirq(cs->sclk);
    cs1237_delay_noirq();
    uint_fast8_t bit = gpio_in_read(cs->sdo_in);
    gpio_out_toggle_noirq(cs->sclk);
    cs1237_delay();
    return bit & 1;
}

// Single SCK pulse while the host drives SDO at `bit`. Caller is
// responsible for gpio_out_setup() on the SDO pin before the first call.
static inline void
cs1237_pulse_out(struct cs1237_adc *cs, struct gpio_out sdo_out, uint8_t bit)
{
    gpio_out_toggle_noirq(cs->sclk);
    gpio_out_write(sdo_out, bit & 1);
    cs1237_delay_noirq();
    gpio_out_toggle_noirq(cs->sclk);
    cs1237_delay();
}

// Single SCK pulse without touching SDO — used for gap clocks and the
// 3 trailing "keep config" clocks at end of a sample read.
static inline void
cs1237_pulse_blank(struct cs1237_adc *cs)
{
    gpio_out_toggle_noirq(cs->sclk);
    cs1237_delay_noirq();
    gpio_out_toggle_noirq(cs->sclk);
    cs1237_delay();
}

// Read 24 bits MSB-first. Caller must have already confirmed DRDY.
static uint32_t
cs1237_raw_read24(struct cs1237_adc *cs)
{
    uint32_t bits = 0;
    for (uint8_t i = 0; i < 24; i++)
        bits = (bits << 1) | cs1237_pulse_in(cs);
    return bits;
}

// Send a 7-bit opcode MSB-first plus the gap clock the chip expects.
static void
cs1237_send_opcode(struct cs1237_adc *cs, struct gpio_out sdo_out, uint8_t op)
{
    for (int8_t i = 6; i >= 0; i--)
        cs1237_pulse_out(cs, sdo_out, (op >> i) & 1);
    cs1237_pulse_blank(cs);
}

// Write the configuration register. Discards the 24-bit sample that the
// chip emits at the start of the transaction (the chip always sends the
// latest conversion first, even when we're issuing a config command).
static void
cs1237_write_cfg(struct cs1237_adc *cs, uint8_t cfg)
{
    cs1237_raw_read24(cs);
    struct gpio_out sdo_out = gpio_out_setup(cs->sdo_pin, 0);
    cs1237_send_opcode(cs, sdo_out, CS1237_CMD_WRITE_CFG);
    for (int8_t i = 7; i >= 0; i--)
        cs1237_pulse_out(cs, sdo_out, (cfg >> i) & 1);
    cs->sdo_in = gpio_in_setup(cs->sdo_pin, 1);
    cs1237_pulse_blank(cs);
}

// Read the configuration register. Same preamble as write but switches
// SDO back to input before clocking out the readback byte.
static uint8_t
cs1237_read_cfg(struct cs1237_adc *cs)
{
    cs1237_raw_read24(cs);
    struct gpio_out sdo_out = gpio_out_setup(cs->sdo_pin, 0);
    cs1237_send_opcode(cs, sdo_out, CS1237_CMD_READ_CFG);
    cs->sdo_in = gpio_in_setup(cs->sdo_pin, 1);
    uint8_t reg = 0;
    for (uint8_t i = 0; i < 8; i++)
        reg = (uint8_t)((reg << 1) | cs1237_pulse_in(cs));
    cs1237_pulse_blank(cs);
    return reg;
}

/****************************************************************
 * Sample accumulation
 ****************************************************************/

// Append a 4-byte little-endian int32 sample to the bulk stream.
// `force_flush` mirrors the hx71x convention: callers pass true at end-
// of-cycle to push partial buffers without waiting for an overflow.
static void
add_sample(struct cs1237_adc *cs, uint8_t oid, uint32_t counts,
           uint8_t force_flush)
{
    cs->sb.data[cs->sb.data_count]     = counts;
    cs->sb.data[cs->sb.data_count + 1] = counts >> 8;
    cs->sb.data[cs->sb.data_count + 2] = counts >> 16;
    cs->sb.data[cs->sb.data_count + 3] = counts >> 24;
    cs->sb.data_count += BYTES_PER_SAMPLE;
    if (cs->sb.data_count + BYTES_PER_SAMPLE > ARRAY_SIZE(cs->sb.data)
        || force_flush)
        sensor_bulk_report(&cs->sb, oid);
}

// Read one sample, update trigger_analog, and add it to the bulk stream.
static void
cs1237_read_adc(struct cs1237_adc *cs, uint8_t oid)
{
    uint32_t adc = cs1237_raw_read24(cs);
    // 3 trailing clocks keep the previously-programmed rate/gain.
    for (uint8_t i = 0; i < 3; i++)
        cs1237_pulse_blank(cs);

    // Sign-extend the 24-bit value into a 32-bit signed int.
    uint32_t counts = adc;
    if (counts & 0x00800000UL)
        counts |= 0xFF000000UL;

    irq_disable();
    uint8_t flags = cs->flags;
    cs->flags = (uint8_t)(flags & ~(CS_PENDING | CS_OVERFLOW));
    irq_enable();
    if (flags & CS_OVERFLOW)
        cs->last_error = SAMPLE_ERROR_DESYNC;

    if (cs->last_error != 0)
        counts = cs->last_error;
    else
        trigger_analog_update(cs->ta, counts);

    add_sample(cs, oid, counts, false);
}

/****************************************************************
 * Timer + task
 ****************************************************************/

// DRDY check: SDO low means a conversion is ready.
static inline uint_fast8_t
cs1237_is_data_ready(struct cs1237_adc *cs)
{
    return !gpio_in_read(cs->sdo_in);
}

// Polling timer — mirrors hx71x_event. Fires faster than the sample
// rate; sets CS_PENDING when DRDY is asserted so the task can do the
// actual bit-bang read at task priority.
static uint_fast8_t
cs1237_event(struct timer *timer)
{
    struct cs1237_adc *cs = container_of(timer, struct cs1237_adc, timer);
    uint32_t rest_ticks = cs->rest_ticks;
    uint8_t flags = cs->flags;
    if (flags & CS_PENDING) {
        cs->sb.possible_overflows++;
        cs->flags = (uint8_t)(flags | CS_PENDING | CS_OVERFLOW);
        rest_ticks *= 4;
    } else if (cs1237_is_data_ready(cs)) {
        cs->flags = (uint8_t)(flags | CS_PENDING);
        sched_wake_task(&cs1237_wake);
        rest_ticks *= 8;
    }
    cs->timer.waketime += rest_ticks;
    return SF_RESCHEDULE;
}

/****************************************************************
 * Commands
 ****************************************************************/

void
command_config_cs1237(uint32_t *args)
{
    struct cs1237_adc *cs = oid_alloc(args[0], command_config_cs1237,
                                      sizeof(*cs));
    cs->timer.func = cs1237_event;
    cs->sclk_pin = (uint8_t)args[1];
    cs->sdo_pin  = (uint8_t)args[2];
    cs->sclk     = gpio_out_setup(cs->sclk_pin, 0);
    cs->sdo_in   = gpio_in_setup(cs->sdo_pin, 1);
    cs->target_cfg  = 0;
    cs->current_cfg = 0xFF;        // forces a verify-on-first-start
}
DECL_COMMAND(command_config_cs1237,
             "config_cs1237 oid=%c sclk_pin=%u sdo_pin=%u");

// Attach a trigger_analog OID so the load_cell_probe path can compare
// each new sample against its configured thresholds. Compiled only when
// trigger_analog itself is compiled in (matches the hx71x convention).
void
cs1237_attach_trigger_analog(uint32_t *args)
{
    uint8_t oid = args[0];
    struct cs1237_adc *cs = oid_lookup(oid, command_config_cs1237);
    cs->ta = trigger_analog_oid_lookup(args[1]);
}
#if CONFIG_WANT_TRIGGER_ANALOG
DECL_COMMAND(cs1237_attach_trigger_analog,
             "cs1237_attach_trigger_analog oid=%c trigger_analog_oid=%c");
#endif

void
command_query_cs1237(uint32_t *args)
{
    uint8_t oid = args[0];
    struct cs1237_adc *cs = oid_lookup(oid, command_config_cs1237);
    sched_del_timer(&cs->timer);
    cs->flags = 0;
    cs->last_error = 0;
    cs->rest_ticks = args[1];

    uint8_t new_cfg = (uint8_t)args[2];
    if (!cs->rest_ticks) {
        // End measurements. Leave the chip powered; the next query will
        // pick the cfg back up. Don't flush — load_cell.py handles its
        // own stream lifecycle.
        return;
    }

    // Synchronously program the cfg register at start-of-stream. This is
    // ~40 SCK pulses (≈16µs at 200ns/half-clock) so well within the
    // budget for a one-shot command-handler operation.
    if (new_cfg != cs->current_cfg) {
        // Wait for DRDY up to ~5ms; if it never asserts, surface the
        // error via the next sample and let the host decide.
        uint32_t start = timer_read_time();
        uint32_t timeout = timer_from_us(5000);
        while (gpio_in_read(cs->sdo_in)) {
            if ((uint32_t)(timer_read_time() - start) > timeout) {
                cs->last_error = SAMPLE_ERROR_CFG_MISMATCH;
                break;
            }
            irq_poll();
        }
        if (cs->last_error == 0) {
            cs1237_write_cfg(cs, new_cfg);
            // Need a fresh DRDY before reading the register back.
            start = timer_read_time();
            while (gpio_in_read(cs->sdo_in)) {
                if ((uint32_t)(timer_read_time() - start) > timeout) {
                    cs->last_error = SAMPLE_ERROR_CFG_MISMATCH;
                    break;
                }
                irq_poll();
            }
            if (cs->last_error == 0) {
                cs->current_cfg = cs1237_read_cfg(cs);
                cs->target_cfg = new_cfg;
                if (cs->current_cfg != new_cfg)
                    cs->last_error = SAMPLE_ERROR_CFG_MISMATCH;
            }
        }
    }

    sensor_bulk_reset(&cs->sb);
    irq_disable();
    cs->timer.waketime = timer_read_time() + cs->rest_ticks;
    sched_add_timer(&cs->timer);
    irq_enable();
}
DECL_COMMAND(command_query_cs1237,
             "query_cs1237 oid=%c rest_ticks=%u cfg=%c");

void
command_query_cs1237_status(const uint32_t *args)
{
    uint8_t oid = args[0];
    struct cs1237_adc *cs = oid_lookup(oid, command_config_cs1237);
    irq_disable();
    uint32_t start_t = timer_read_time();
    uint8_t is_data_ready = cs1237_is_data_ready(cs);
    irq_enable();
    uint8_t pending_bytes = is_data_ready ? BYTES_PER_SAMPLE : 0;
    sensor_bulk_status(&cs->sb, oid, start_t, 0, pending_bytes);
}
DECL_COMMAND(command_query_cs1237_status, "query_cs1237_status oid=%c");

/****************************************************************
 * Task
 ****************************************************************/

void
cs1237_capture_task(void)
{
    if (!sched_check_wake(&cs1237_wake))
        return;
    uint8_t oid;
    struct cs1237_adc *cs;
    foreach_oid(oid, cs, command_config_cs1237) {
        if (cs->flags & CS_PENDING)
            cs1237_read_adc(cs, oid);
    }
}
DECL_TASK(cs1237_capture_task);
