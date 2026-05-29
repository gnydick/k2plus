# RE 101 · Chapter 8 — The Host↔MCU Vocabulary: Finding the Wire Commands

> **Objective.** After this chapter you can take the *human-readable* host code of a
> split host/MCU device and recover, with nothing but grep, the **exact named commands
> and responses** the firmware on the chip speaks — the protocol vocabulary, each command's
> parameter list, and the handlers that consume each response. These names become your
> literal search terms when you open the MCU binary in Volume 201. You will also learn the
> cautionary half of the lesson: the names in *your own re-implementation* are not the
> firmware's names, and only the device's own artifacts are authoritative.

---

## 1. Objective restated

Ch. 6 (*Read the readable layer first*) made the case that on a Klipper printer the
readable layer is the host Python in `klippy/extras/`, and that you should mine it before
ever opening a disassembler; Ch. 7 then enumerated the operator-facing commands from the
`register_command` idiom. This chapter turns that same readable-layer habit to a harder
target — the *specific, mechanical* payoff for one of the hardest things to recover later:
**the wire protocol between the two processors.**

The K2 Plus is a split device. A Linux host (the Allwinner T113 running OpenWrt) runs the
Python; one or more **GD32F303** microcontrollers run compiled C firmware and own the
real-time hardware — steppers, the load-cell ADC, the heaters. The host and the MCU talk
over a serial link in a compact binary protocol. If you only had the MCU binary, recovering
that protocol — *which command bytes mean what, in which order, with which parameters* —
would be a multi-day disassembly slog (it is the capstone of Volume 201).

But you do not start with only the binary. You start with the host, and **the host literally
contains the command names as text.** This chapter teaches you to lift them out.

---

## 2. Concept — the four registration idioms (target-agnostic)

On any split host/MCU system where one side is scriptable and the other is firmware, the
scriptable side must name the messages it sends and receives. It cannot send an anonymous
packet; somewhere it says "the command is *called this*, and its arguments pack like *that*."
Those declarations are your gift. Find the idiom your framework uses to declare them, grep
for it, and the protocol vocabulary falls out as plain strings.

For Klipper specifically there are exactly **four idioms**, and the project's own field notes
list them in one place. Verbatim from `course/03_python_host_side.md:20-29`:

```python
   mcu.lookup_command("query_cs1237 oid=%c rest_ticks=%u cfg=%c")
   mcu.add_config_cmd("config_cs1237 oid=%d sclk_pin=%s sdo_pin=%s")
   self.mcu.register_response(self._handle_data, "cs1237_data", self.oid)
   mcu.lookup_query_command(...)
```

```text
   Every string in there is a name you will later grep for in the MCU firmware. The
   host side literally tells you what to search for on the chip.
```

Read that last sentence as the thesis of the chapter. The first string argument to each of
those calls is a **wire-command or response name**, and the rest of the string is its
**parameter format** — the names *and* the packed types of every field. Four functions,
and you have the protocol.

The roles split cleanly by direction and lifecycle:

| Idiom | Direction | When | What the string names |
|---|---|---|---|
| `mcu.add_config_cmd("NAME ...")` | host → MCU | **config time** (once, at startup) | a setup command the MCU runs while initialising |
| `mcu.lookup_command("NAME ...")` | host → MCU | **runtime** (repeatedly, hot path) | a command sent during operation; returns a sendable handle |
| `mcu.register_response(handler, "NAME", oid)` | MCU → host | runtime | an *asynchronous message the MCU emits*, routed to `handler` |
| `mcu.register_config_callback(cb)` | (no name) | startup | not a named command — schedules *when* the config commands above are emitted |

The fourth idiom (`register_config_callback`) is the odd one out: it carries **no command
name**. It registers a Python callback that the MCU framework invokes during the config
phase; that callback is *where the `add_config_cmd` / `lookup_command` calls live*. So it is
not part of the vocabulary itself — it is the **signpost that tells you which method to read**
to find the vocabulary. When you grep a driver and see `register_config_callback(self._build_config)`,
you know to open `_build_config`, and that is where the command names are declared. (Klipper
also has a fifth convenience wrapper, `lookup_query_command(cmd, response, ...)`, which is just
a `lookup_command` + `register_response` fused into one call — it names *both* a request and
its paired reply in a single line. We'll see it commented-out in the worked example.)

**The cautionary half — read this before you grep anything.** The four strings in the snippet
above (`query_cs1237`, `config_cs1237`, `cs1237_data`) are **not Creality's command names.**
They come from *our own mainline re-implementation*, shown in source note 03
(`course/03_python_host_side.md`) only because it is clean readable host code. The project
flags this explicitly — verbatim from `course/03_python_host_side.md:31-36`:

```text
   > The names above (`query_cs1237`, …) are from *our mainline re-implementation*,
   > shown because it's clean readable host code. **Creality's actual** load-cell
   > commands turned out to be `config_prtouch_pres` / `start_prtouch_pres` /
   > `resault_prtouch_pres` — we confirm that from the MCU's own data dictionary in
   > Ch. 4, and Ch. 4 also tells the cautionary tale of mistaking the port's names
   > for the firmware's.
```

(The verbatim source note above numbers the MCU data dictionary as "Ch. 4" in the casual
00–13 source-note layer; in this RE-101 volume that material is **Ch. 9** — *The MCU's Own
Dictionary* — and the cautionary tale of mistaking the port's names for the firmware's is
§6 of this chapter.)

This is anti-fabrication rule #4 (Ch. 1, §3) in its native habitat. A name you read in code
*you wrote* is a class-③ source for *your port's* behavior — never a class-① fact about the
firmware. The idioms tell you *what to search for*; only the device's own artifacts (the MCU
data dictionary, the binary's strings, a runtime trace) tell you *what the firmware actually
calls it*. Hold that thought; §6 makes it concrete and §7 builds the diagram on it.

---

## 3. Worked example — the four idioms in one real file

We could demonstrate this on the polished port, but the port is *our* code — and the whole
point of §2's cautionary note is that the port's names prove nothing about the firmware. So
we do the worked example on a file that is **Creality's own shipped host code**: the
load-cell ADC driver `hx711s.py`, present in the K2 Plus rootfs as readable Python. It
contains all four idioms within a 30-line window of its constructor and `_build_config`
method, which is exactly why it makes the canonical example.

Here is the constructor of `HX711S`, verbatim, with its full lead-in so you can orient — this
is the top of the class, `__init__` from its first line through the registration block.
From `rootfs/usr/share/klipper/klippy/extras/hx711s.py:11-45`:

```python
class HX711S:
    def __init__(self, config):
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object("gcode")
        self.s_count = config.getint('count', 1, 1, 4)
        self.base_avgs = [0, 0, 0, 0]
        self.del_dirty = False
        self.index_dirty = 0
        self.start_tick = 0
        self.need_wait = False
        self.s_clk_pin = []
        self.s_sdo_pin = []
        self.all_params = []
        self.all_vals = [[], [], [], []]
        for i in range(self.s_count):
            self.s_clk_pin.append(config.get('sensor%d_clk_pin' % i, None if i == 0 else self.s_clk_pin[i - 1]))
            self.s_sdo_pin.append(config.get('sensor%d_sdo_pin' % i, None if i == 0 else self.s_sdo_pin[i - 1]))
        self.mcu = mcu.get_printer_mcu(self.printer, config.get('use_mcu'))
        self.oid = self.mcu.create_oid()
        self.mcu.register_config_callback(self._build_config)
        self.mcu.register_response(self._handle_debug_hx711s, "debug_hx711s", self.oid)
        self.mcu.register_response(self._handle_result_hx711s, "result_hx711s", self.oid)
        self.printer.register_event_handler('klippy:mcu_identify', self._handle_mcu_identify)
        self.printer.register_event_handler("klippy:shutdown", self._handle_shutdown)
        self.printer.register_event_handler("klippy:disconnect", self._handle_disconnect)
        self.gcode.register_command('READ_HX711', self.cmd_READ_HX711, desc=self.cmd_READ_HX711_help)
        self.pi_count = int(0)
        self.show_msg = False
        self.filter = None 
        self.query_cmd = None
        self.mcu_freq = 72000000
        self.last_send_heart = 0.
        self.is_shutdown = True
        self.is_timeout = True
        pass
```

Everything above `self.mcu = mcu.get_printer_mcu(...)` is ordinary state setup — config keys,
pin lists, zeroed accumulators. You read past it to get bearings. The dense, load-bearing
block is the seven lines starting at `self.mcu =`:

- **`self.mcu = mcu.get_printer_mcu(self.printer, config.get('use_mcu'))`** — the driver
  resolves *which* MCU object it talks to, by name, from the `use_mcu` config key. This is the
  binding that the next chapter's `prtouch.py` will *borrow* (§4). Hold onto it.
- **`self.oid = self.mcu.create_oid()`** — an **object id**. Every command and response below
  carries this `oid` so the MCU can route a message to the right instance of the driver. The
  `oid` is the first parameter of essentially every command string you'll see.
- **`self.mcu.register_config_callback(self._build_config)`** — idiom #4. *No command name.*
  It says "when you reach the config phase, call `self._build_config`." So the config-time
  command vocabulary is **not here** — it's in `_build_config`, which we read next. This line
  is the breadcrumb.
- **`self.mcu.register_response(self._handle_debug_hx711s, "debug_hx711s", self.oid)`** and
  **`self.mcu.register_response(self._handle_result_hx711s, "result_hx711s", self.oid)`** —
  idiom #3, twice. These name **two MCU→host messages**: `debug_hx711s` and `result_hx711s`.
  The first argument is the Python handler the framework will call when a message with that
  name and matching `oid` arrives. So we already know: the firmware *emits* a `result_hx711s`
  message (the sample data) and a `debug_hx711s` message (diagnostics), and we know which
  Python function consumes each.

Note what is *not* in this block: the parameter formats of the two responses. `register_response`
names the message but does not declare its fields — those are unpacked inside the handler by
dict key. We'll read that in the landmark walkthrough (§5).

Now the second half. The config-time and runtime command names live in `_build_config`, the
method `register_config_callback` pointed us to. Verbatim, the whole method,
from `hx711s.py:47-58`:

```python
    def _build_config(self):
        self.mcu.add_config_cmd("config_hx711s oid=%d hx711_count=%d" % (self.oid, self.s_count))
        pins = self.printer.lookup_object("pins") 
        for i in range(self.s_count):
            clk_pin_params = pins.lookup_pin(self.s_clk_pin[i])
            sdo_pin_params = pins.lookup_pin(self.s_sdo_pin[i])
            self.mcu.add_config_cmd("add_hx711s oid=%d index=%d clk_pin=%s sdo_pin=%s" % (self.oid, i, clk_pin_params['pin'], sdo_pin_params['pin']))
        # self.query_cmd = self.mcu.lookup_command("query_hx711s oid=%c times_read=%hu is_ck_con=%c", cq=None)
        self.query_cmd = self.mcu.lookup_command("query_hx711s oid=%c times_read=%hu", cq=None)
        self.filter = self.printer.lookup_object('filter')
        self.mcu_freq = self.mcu.get_constant_float('CLOCK_FREQ')
        pass
```

This nine-line method is the densest protocol-vocabulary in the file. Three command names,
all host→MCU:

- **`add_config_cmd("config_hx711s oid=%d hx711_count=%d" % (...))`** — idiom #2 (config time).
  Command name `config_hx711s`. Two parameters: `oid` and `hx711_count`. This is the *one-time
  init* — it tells the MCU "an HX711 cluster lives here, with this many sensors."
- **`add_config_cmd("add_hx711s oid=%d index=%d clk_pin=%s sdo_pin=%s" % (...))`** inside the
  `for i in range(self.s_count)` loop — idiom #2 again. Command name `add_hx711s`. Four params:
  `oid`, `index`, `clk_pin`, `sdo_pin`. Sent *once per sensor*; this is where the GPIO pins get
  handed to the firmware. Reading the format string tells you the firmware expects a pin
  *per channel*, indexed.
- **`self.query_cmd = self.mcu.lookup_command("query_hx711s oid=%c times_read=%hu", cq=None)`**
  — idiom #1 (runtime). Command name `query_hx711s`. This one *returns a handle* (`self.query_cmd`),
  which is the tell that it's a hot-path runtime command sent many times, not a one-shot config
  command. Its params are `oid` and `times_read`, and crucially they pack as `%c`/`%hu`, not
  `%d` — more on that distinction in the landmark walk.

**One subtlety the verbatim text rewards.** Notice the *commented-out* line directly above the
live one:

```python
        # self.query_cmd = self.mcu.lookup_command("query_hx711s oid=%c times_read=%hu is_ck_con=%c", cq=None)
```

There was an earlier version of `query_hx711s` with a *third* parameter, `is_ck_con=%c`, that
Creality removed (commented out) — but the MCU firmware may still understand the longer form.
This is a free hint for Volume 201: when you grep the binary for `query_hx711s` and find it
parses three fields, the commented host line explains why. Commented-out idioms are still
vocabulary; read them.

So from one file, two methods, grep'd for four idioms, the complete HX711 host↔MCU vocabulary
is:

| Name | Idiom | Direction | Params (verbatim format) |
|---|---|---|---|
| `config_hx711s` | `add_config_cmd` | host→MCU (config) | `oid=%d hx711_count=%d` |
| `add_hx711s` | `add_config_cmd` | host→MCU (config) | `oid=%d index=%d clk_pin=%s sdo_pin=%s` |
| `query_hx711s` | `lookup_command` | host→MCU (runtime) | `oid=%c times_read=%hu` |
| `result_hx711s` | `register_response` | MCU→host | (fields unpacked in handler — see §5) |
| `debug_hx711s` | `register_response` | MCU→host | (fields unpacked in handler — see §5) |

Five names. Every one of them is now a grep target for the GD32 firmware. You have not opened
the binary and you already know what to look for.

---

## 4. Landmark walkthrough — the format codes, and the MCU borrow

Two landmarks in the worked example deserve a closer read, because they each teach something
that pays off two volumes later.

### Landmark A — the `%c`/`%hu`/`%u`/`%i` codes are the wire-encoding spec

Look again at the two ways `oid` is written across the idioms:

```python
        self.mcu.add_config_cmd("config_hx711s oid=%d hx711_count=%d" % (self.oid, self.s_count))
```
```python
        self.query_cmd = self.mcu.lookup_command("query_hx711s oid=%c times_read=%hu", cq=None)
```

In `config_hx711s` the `oid` is `%d`; in `query_hx711s` it's `%c`. These are **not** C `printf`
codes and they do not just mean "an integer." In Klipper's command framework the format code is
the **on-the-wire packing width** of that parameter:

| Code | Wire type | Width |
|---|---|---|
| `%c` | unsigned byte | 1 byte (VLQ-encoded, but conceptually a `uint8`) |
| `%hu` | unsigned 16-bit | `uint16` |
| `%u` | unsigned 32-bit | `uint32` |
| `%i` | signed 32-bit | `int32` |
| `%s` | byte string | length-prefixed bytes (here, a pin name) |

So `query_hx711s oid=%c times_read=%hu` is not just "two ints" — it is a precise binary record:
a one-byte `oid` followed by a two-byte `times_read`. When you later disassemble the MCU's
`query_hx711s` handler, you expect to see it read **one byte** then **two bytes** in that order;
if the decomp instead reads four bytes for `oid`, either you're in the wrong handler or you
misread the format. The format string is a *checkable prediction* about the binary. (The
`config_hx711s` vs `query_hx711s` `oid` mismatch — `%d` vs `%c` — is benign here because the
values are tiny, but it's a real reminder that *config-time* and *runtime* commands are encoded
by independent declarations; trust each string for its own command.)

This is as far as RE 101 takes the encoding. **The full decode** — how `%c`/`%u`/`%hu`/`%i`
serialize as VLQ on the wire, how the MCU's generated command parser dispatches on the command
ID, how the response blobs (`ticks=%.*s datas=%.*s`) delta-decompress — is the protocol-recovery
work of Volume 201, Ch. 4. Here you only need to know: **the format codes ARE the wire spec,
read them as types, carry them to the binary as predictions.**

### Landmark B — `self.mcu = self.hx711s.mcu`: the probe borrows the ADC's MCU

The HX711 driver is the *load-cell* driver. But the thing that uses the load cell is the
*probe* — `prtouch`. How does the probe reach the MCU? It does not resolve its own. It borrows
the ADC driver's. Here is the v1 probe's object-wiring method, verbatim, with lead-in so you
see where the borrow sits among the other lookups. From
`rootfs/usr/share/klipper/klippy/extras/prtouch.py:92-103`:

```python
    def find_objs(self):
        self.toolhead = self.printer.lookup_object('toolhead')
        self.hx711s = self.printer.lookup_object('hx711s')
        self.pheaters = self.printer.lookup_object('heaters')
        self.heater_hot = self.printer.lookup_object('extruder').heater
        self.heater_bed = self.printer.lookup_object('heater_bed').heater
        self.bed_mesh = self.printer.lookup_object('bed_mesh')
        self.dirzctl = self.printer.lookup_object('dirzctl')
        self.mcu = self.hx711s.mcu
        self.filter = self.printer.lookup_object('filter')
        self.kin = self.toolhead.get_kinematics()
        pass
```

The landmark is the line:

```python
        self.mcu = self.hx711s.mcu
```

`prtouch` looks up the `hx711s` object (line above) and then takes **`self.mcu = self.hx711s.mcu`**
— it does not call `get_printer_mcu` itself. The probe deliberately speaks to the *same* MCU the
load-cell driver bound to, because the load cell and the probe are physically on the same board.
This single line is a structural fact you would otherwise have to infer from the binary: *whatever
MCU owns the load-cell ADC also owns the probe's commands.* In the v3 firmware that MCU is the
**nozzle board GD32F303**, which is exactly where the CS1237 load-cell ADC lives — confirmed from
the MCU data dictionaries in `deliverables/prtouch_v3.md:141-142`:

```text
- **pres → nozzle MCU** (`gd32f303xb`, CLOCK_FREQ 120 MHz, `[NOZ]`): `[CFG]` pins are
  `nozzle_mcu:*`. The CS1237 is on the nozzle board.
```

The `find_objs` line and the deliverable's MCU-ownership finding are two independent sources
(class ③ host code + class ①/② MCU dictionary) agreeing that the probe and the load cell share a
processor — a CONFIRMED fact, by the Ch. 1 rule, recovered partly from a single host-side
assignment.

---

## 5. Landmark walkthrough — where the response *fields* hide

`register_response` named two MCU→host messages (`result_hx711s`, `debug_hx711s`) but did **not**
declare their fields. That is by design: a response's parameters are unpacked by the **handler**,
by dict key. So to recover the response vocabulary you read the handler. Here is
`_handle_result_hx711s` verbatim, with lead-in from the small handlers above it so you can see it
in context. From `hx711s.py:71-100`:

```python
    def _handle_debug_hx711s(self, params):
        self.printer.lookup_object('prtouch').pnt_msg(str(params))
        pass

    def _handle_shutdown(self):
        self.is_shutdown = True
        pass

    def _handle_disconnect(self):
        self.is_timeout = True
        pass

    def _handle_result_hx711s(self, params):
        while self.need_wait:
            self.delay_s(0.001)
        self.start_tick = self.start_tick if len(self.all_params) != 0 else params['nt']
        if self.del_dirty and (params['vd'] != 0 or params['it'] > 20) and self.index_dirty == 0:
            self.index_dirty = 1
            return
        self.index_dirty -= 1 if self.index_dirty == 1 else 0
        self.all_params.append(params)
        for i in range(self.s_count):
            self.all_vals[i].append(params['v%d' % i] - self.base_avgs[i])
        if self.show_msg:
            self.gcode.respond_info('Hx711 Val=' + str(params))
        if len(self.all_params) > self.pi_count:
            del self.all_params[0]
            for i in range(self.s_count):
                del self.all_vals[i][0]
        pass
```

The handler receives a single `params` dict and indexes it by key — and *those keys are the
response's field names*:

- **`params['nt']`** — a timestamp/tick (`start_tick` is seeded from it). 
- **`params['vd']`** and **`params['it']`** — a "dirty"/validity flag and an index/iteration
  count, gating whether the sample is kept.
- **`params['v%d' % i]`** for `i in range(self.s_count)` — the actual sample value **per
  channel**: `v0`, `v1`, `v2`, `v3`. The load cell can have up to four sensors (`count` is
  bounded `1..4` in the constructor), so the response carries up to four values, each baselined
  by `self.base_avgs[i]`.

So the full `result_hx711s` field vocabulary — recovered purely from the handler's dict keys — is
`nt`, `vd`, `it`, and `v0..v3`. You would never get these from `register_response` alone; the
handler is where the response's wire format is *consumed*, so the handler is where its fields are
named. **Rule: to recover a response's parameters, read the registered handler and harvest every
`params[...]` key.**

For contrast, here is the *v3* generation's response vocabulary, where the fields **are** declared
inline in the firmware's data dictionary (because v3's host is compiled, so the readable source is
the MCU dict instead). From `deliverables/prtouch_v3.md:127-134`:

```text
Responses (MCU→host) `[NOZ]`:
ack_prtouch              oid=%c err=%c expar0=%u expar1=%u
resault_prtouch_pres     oid=%c tri_chxs=%c buf_len=%c ch=%c idx=%c len=%c ticks=%.*s datas=%.*s
resault_prtouch_step     oid=%c buf_len=%c idx=%c len=%c ticks=%.*s datas=%.*s
resault_prtouch_step_cnt oid=%c cnt_x=%i cnt_y=%i cnt_z=%i
resault_prtouch_apax     oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s
```

Two things to carry forward. First, `resault` is **Creality's standing misspelling of "result"**
(`deliverables/prtouch_v3.md:135`) — a fingerprint that recurs across the firmware (you met it in
the exemplar as `_handle_resault`). Spelling quirks are *identity*: a misspelling this consistent
is a reliable marker that you're looking at Creality code and not a mainline borrow. Second, the
v3 names are `*_prtouch_pres` / `*_prtouch_step` / `*_prtouch_apax`, **not** `*_hx711s` — which is
exactly the §6 lesson: the *generation you're reading* dictates the vocabulary, and reading the v1
`hx711s` names does not tell you what v3 calls them.

---

## 6. The cautionary tale, made concrete

You now have, from readable host code, two distinct vocabularies for what is arguably the *same
job* (read a load cell):

- From v1 `hx711s.py` (this chapter): `config_hx711s`, `add_hx711s`, `query_hx711s`,
  `result_hx711s`, `debug_hx711s`.
- From the mainline port snippet in source note 03 (quoted in §2): `config_cs1237`,
  `query_cs1237`, `cs1237_data`.
- From the v3 firmware's own dictionary (`deliverables/prtouch_v3.md:111-134`):
  `config_prtouch_pres`, `start_prtouch_pres`, `stop_prtouch_pres`, `read_prtouch_pres`, and
  the `resault_prtouch_pres` response.

Three different naming schemes, one underlying function. **Which is the firmware's?** Only the
third — and you know that *only because it came from the device's own artifact* (the MCU data
dictionary `[NOZ]`/`[MCU]`, the firmware's authoritative class-① / class-② source). The first set
is from a *different generation* of Creality's own host code (v1, which used the HX711, not the
CS1237). The second set is from **our re-implementation** — code we wrote — and is therefore a
class-③ source about *our port*, carrying exactly zero authority about what Creality's binary
calls anything.

State the rule sharply, because it is the half of this chapter people forget: **the idioms tell
you the *shape* of the vocabulary and give you grep targets; they do not certify the *spelling*.**
A name is only the firmware's name when a device artifact says so. The host idioms are where you
*start* the search (RE 101); the MCU binary and dictionary are where you *confirm* it (RE 201).
If you ever find yourself writing "the firmware uses `query_cs1237`" with only your own port as
evidence, you have committed anti-fabrication rule #4 (Ch. 1 §3) — you've mirrored your own code
as a derived finding. Cite the artifact or label it HYPOTHESIS.

---

## 7. Diagram — host idiom → named string → MCU side (searched in 201)

The vocabulary recovery flows left to right: a host Python **idiom** declares a **named
command/response string**, which is the thing the **MCU firmware must implement** — the right
column is greyed because in RE 101 it is still *unsearched*; finding it there is Volume 201's job.
The bottom group is the v3 `prtouch_pres` family, whose names came from the device's own dictionary
(solid arrow = authoritative) rather than from host idioms.

```{mermaid}
flowchart LR
  subgraph HOST["Host Python idiom (readable — RE 101)"]
    direction TB
    I_cfg["add_config_cmd(...)"]
    I_add["add_config_cmd(...)  (in loop)"]
    I_qry["lookup_command(...)"]
    I_res["register_response(handler, ...)"]
    I_dbg["register_response(handler, ...)"]
    I_dev["MCU data dictionary [NOZ]/[MCU]<br/>(device's OWN artifact)"]
  end

  subgraph VOCAB["Named wire string (the vocabulary)"]
    direction TB
    V_cfg["config_hx711s oid=%d hx711_count=%d"]
    V_add["add_hx711s oid=%d index=%d clk_pin=%s sdo_pin=%s"]
    V_qry["query_hx711s oid=%c times_read=%hu"]
    V_res["result_hx711s  (fields nt/vd/it/v0..v3<br/>read from handler)"]
    V_dbg["debug_hx711s"]
    V_pres["config/start/stop/read_prtouch_pres<br/>resault_prtouch_pres (v3)"]
  end

  subgraph MCU["MCU GD32F303 side — searched in RE 201"]
    direction TB
    M["command parser + handlers<br/>(grep these NAMES in the binary)"]
  end

  I_cfg --> V_cfg
  I_add --> V_add
  I_qry --> V_qry
  I_res --> V_res
  I_dbg --> V_dbg
  I_dev ==>|authoritative| V_pres

  V_cfg -.->|"host→MCU (config)"| M
  V_add -.->|"host→MCU (config)"| M
  V_qry -.->|"host→MCU (runtime)"| M
  V_res -.->|"MCU→host"| M
  V_dbg -.->|"MCU→host"| M
  V_pres -.->|"host→MCU / MCU→host"| M

  classDef grey fill:#eee,stroke:#999,color:#666;
  class MCU,M grey;
```

The dotted edges into the grey column are *predictions*, not yet facts: "the binary must contain
a handler named `query_hx711s` that reads a byte then a uint16." Volume 201 turns each dotted edge
solid by finding the handler in the disassembly and confirming the parameter widths match the
format codes from §4.

---

## 8. Recreate-anywhere recipe

The target was Klipper; the move is universal to any split scriptable-host / firmware-MCU system.

1. **Identify the scriptable side and its messaging framework.** Klipper → Python `klippy/extras`.
   Other systems: a Lua/Python plugin host over USB-HID; an Electron app talking to firmware over
   WebUSB; a desktop tool driving a device via a vendor SDK. Find the layer that is *text*.
2. **Find the framework's registration/lookup idioms.** Every such framework has them, under
   different names: Klipper's `add_config_cmd` / `lookup_command` / `register_response`; a generic
   `send_command("NAME", ...)` / `on_message("NAME", handler)`; an RPC stub's `client.NAME(args)`;
   a USB protocol's report-ID-to-name table. The pattern is always: a **string/ID that names a
   message** plus a **declared argument shape**.
3. **Grep for each idiom and harvest `(name, format)` pairs.** The first string argument is the
   wire name; the rest is the parameter spec. Don't skip commented-out idioms — they reveal
   removed/legacy fields the firmware may still parse.
4. **Recover response fields from the handler, not the registration.** Where the registration only
   names the message (Klipper's `register_response`), open the registered callback and harvest
   every field access (`params['key']`, `msg.field`, struct unpack offsets). The handler is where
   the response's format is consumed, so it is where the fields are named.
5. **Read the format codes as a wire-encoding prediction.** Translate each code to a type/width
   (`%c`→u8, `%hu`→u16, `%u`→u32, `%i`→i32, `%s`→length-prefixed bytes, or your framework's
   equivalents). This is a *checkable claim* about the binary you'll later disassemble.
6. **Carry the names to the firmware as grep targets — and only confirm spelling against a device
   artifact.** The host gives you candidates; the binary's strings, the firmware's own command
   dictionary, or a runtime capture is what certifies them. Never promote a name you read in your
   *own* re-implementation to a firmware fact.

**What changes off-target.** No text host at all (two firmwares talking to each other)? You lose
class ③ entirely and must recover the protocol from the binaries (Volume 201 from the start). A
binary RPC with a generated stub (gRPC/protobuf, FlatBuffers)? The `.proto`/schema *is* the
vocabulary, often shipped alongside — read it like the format strings here. A USB/HID device? The
report descriptor and the host driver's `ioctl`/report-ID constants are the names. A closed
protocol with no schema? Fall back to strings in the host binary, then a packet capture (the
oracle) — the same five-class evidence ladder from Ch. 1.

---

## 9. Pitfalls

- **Mistaking your port's names for the firmware's.** The headline trap (§6). Symptom: a sentence
  like "the MCU command is `query_cs1237`" sourced only to host code you wrote. Fix: that name is a
  class-③ fact about *your port*; cite the MCU dictionary/binary/trace, or label it HYPOTHESIS
  (anti-fabrication rule #4).
- **Reading `register_response` and stopping there.** Symptom: you list a response name but no
  fields, then can't decode the message in the binary. Fix: open the *handler* and harvest every
  `params[...]` key (§5) — that's where the response format actually lives.
- **Treating `%c`/`%d`/`%hu` as interchangeable "ints".** Symptom: your binary prediction says
  "reads 4 bytes for `oid`" but the handler reads 1, and you conclude you're in the wrong function.
  Fix: the code is the *wire width* (§4) — `%c` is one byte, `%hu` two. Different declarations of
  the "same" parameter (e.g. `oid=%d` in `config_hx711s` vs `oid=%c` in `query_hx711s`) are
  independent; trust each per its own command.
- **Skipping commented-out idioms.** Symptom: the binary parses a field your vocabulary doesn't
  list (e.g. `query_hx711s`'s third `is_ck_con=%c`). Fix: the commented line at `hx711s.py:54`
  declared it; commented vocabulary is still vocabulary — the firmware may still understand it.
- **Assuming the right generation.** Symptom: you grep the v3 binary for `result_hx711s` and find
  nothing, concluding the host code was wrong. Fix: v1 used the HX711 (`*_hx711s`); v3 uses the
  CS1237 (`*_prtouch_pres`). Read the vocabulary from the *generation that ships on the target*
  (Ch. 11's "read the old version" trick is for *structure*, not for the exact names).
- **Ignoring the `oid` routing field.** Symptom: you can't explain why every command and response
  starts with `oid`. Fix: it's the per-instance object id from `create_oid()`; it's how the MCU
  routes a message to the right driver instance, and it's the first field of nearly every wire
  record — not payload, addressing.

---

## 10. Exercise

Use only files already in this repo; do not flash or command the device.

1. **Grep the four idioms and produce the full vocabulary.** In
   `rootfs/usr/share/klipper/klippy/extras/hx711s.py`, search for the four idioms —
   `register_response`, `add_config_cmd`, `lookup_command`, and `register_config_callback`. For
   each command/response, write down: the **name**, the **idiom** (and thus direction + lifecycle),
   and the **parameter format string verbatim**. You should reproduce the five-row table in §3.
   (Hint: `register_config_callback` contributes *no* name — it points you to `_build_config`.
   Why is that still essential to do step 1 correctly?)
2. **Recover a response's fields the hard way.** `register_response` named `result_hx711s` and
   `debug_hx711s` but not their fields. Open `_handle_result_hx711s` (`hx711s.py:83`) and list
   every `params[...]` key it reads. Confirm you get `nt`, `vd`, `it`, and `v0..v3`. Then explain,
   in one line, why the per-channel keys are written `params['v%d' % i]` rather than a fixed list.
3. **Decode the wire record.** Translate `query_hx711s oid=%c times_read=%hu` into a byte-by-byte
   description of the request packet's payload (ignore framing/VLQ subtleties — just the field
   types and order). State the *prediction* this makes about the MCU's `query_hx711s` handler that
   you would verify in Volume 201.
4. **The cautionary check (the one-sentence answer the chapter demands).** Suppose your mainline
   port's `_build_config` contains `self.mcu.lookup_command("query_cs1237 oid=%c rest_ticks=%u cfg=%c")`.
   In **one sentence**, state why finding `query_cs1237` in *your own port* does **not** prove the
   K2 Plus firmware uses that name — and name the specific device artifact in this repo that *would*
   establish the firmware's real load-cell command names. (Answer shape: the port is class-③
   evidence about code you wrote; the authoritative artifact is the MCU data dictionary
   `[NOZ]`/`[MCU]` in `deliverables/prtouch_v3.md:127-134`, which gives the real
   `config_prtouch_pres` / `resault_prtouch_pres` family.)

> **Checkpoint.** You can now open the readable host of a split device, grep four idioms, and walk
> out with the complete protocol vocabulary — command names, parameter formats, response handlers,
> and the per-instance `oid` routing — *for free*, before touching the binary. You can read the
> format codes as a wire-encoding spec, recover response fields from handlers, and you know the one
> rule that keeps the recovery honest: the idioms hand you grep targets, but only the device's own
> artifacts certify what the firmware actually calls things. Next volume (RE 201): take these names
> into the GD32 firmware and turn every dotted edge in §7's diagram into a confirmed handler.
