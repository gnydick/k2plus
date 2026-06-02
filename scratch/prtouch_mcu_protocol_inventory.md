# prtouch MCU protocol inventory (host ↔ nozzle GD32)

**Purpose:** the spec for replacing the host blob (`prtouch_v3_wrapper.cpython-39.so`)
with open Python *while keeping Creality's stock MCU firmware*. This is the wire
contract between the host (currently the blob) and the stock nozzle firmware. A
Python sensing module that speaks these commands + consumes these responses, and
presents a mainline-`load_cell`-shaped object, retires the blob's sensing core.

**Authority:** extracted from the nozzle MCU's own embedded Klipper command
dictionary — `evidence/2026-05-27_noz0_F008_klipper_dict.json`
(mcu fw `1.1.0.48-…-20241220`; 75 commands / 32 responses / 2 output total). The
command/response **format strings are FACT** (the MCU's self-description); the
behavioral notes are interpretation (graded inline, triangulated where possible
against `deliverables/prtouch_v3.md` + the 2026-05-28 bench captures).

---

## The prtouch subsystem = three command families

`pres` (load-cell pressure / probing), `apax` (pressure-advance acquisition),
`step` (step/swap trigger wiring + counts). Each has config / start / read / stop.

### Commands — host → nozzle MCU

| Command (format string) | Role (interpretation) |
|---|---|
| `config_prtouch_pres oid=%c idx=%c swp_pin=%u clk_pin=%u sdo_pin=%u` | Bind the CS1237 wiring: swap (trigger-loopback) pin, clock, sdo. |
| `start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c ned_lftr=%u min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u` | **Arm acquisition.** `cfg_regs`=CS1237 rate/gain reg; `acq_tick`=sample period; `ned_*ftr`=filter taps; `min/max/add_hold`+`lmt_dead`=trigger-hold thresholds. MCU then samples+filters+watches the trigger autonomously. |
| `read_prtouch_pres oid=%c is_src=%c ch=%c idx=%c len=%c` | **Read back the sample buffer:** `is_src`=raw(SRC) vs filtered(FTR); `ch`=channel; `idx/len`=window. |
| `stop_prtouch_pres oid=%c sta_swap=%c` | Stop pressure acquisition (`sta_swap`=leave swap asserted?). |
| `config_prtouch_apax oid=%c oid_estp=%c` | Configure the apax (PA) path, bound to an endstop oid. |
| `start_prtouch_apax oid=%c cfg_regs=%c acq_tick=%u` | Arm PA acquisition (CS1237 cfg + sample period). |
| `read_prtouch_apax` (see resault) / `stop_prtouch_apax oid=%c` | Read / stop PA acquisition. |
| `config_prtouch_step oid=%c oid_xstp=%u oid_ystp=%u oid_zstp=%u swp_pin=%u` | Bind X/Y/Z stepper oids + the swap pin (trigger→endstop loopback). |
| `start_prtouch_step oid=%c aqc_tick=%u` / `cont_prtouch_step oid=%c` / `stop_prtouch_step oid=%c` | Step-count acquisition start / continue / stop. |
| `read_prtouch_step oid=%c idx=%c len=%c` | Read step buffer. |

### Responses — nozzle MCU → host

| Response (format string) | Payload |
|---|---|
| `ack_prtouch oid=%c err=%c expar0=%u expar1=%u` | Generic ack + error code + 2 extra params. |
| `resault_prtouch_pres oid=%c tri_chxs=%c buf_len=%c ch=%c idx=%c len=%c ticks=%.*s datas=%.*s` | **Pressure waveform:** trigger-channel flags + `ticks[]` + `datas[]` sample arrays (raw or filtered per the `is_src` read). |
| `resault_prtouch_apax oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s` | **PA waveform:** `ticks[]` + `datas[]`(pressure) + `espds[]`(extruder speeds) — exactly the PA-tune dataset. |
| `resault_prtouch_step oid=%c buf_len=%c idx=%c len=%c ticks=%.*s datas=%.*s` | Step waveform. |
| `resault_prtouch_step_cnt oid=%c cnt_x=%i cnt_y=%i cnt_z=%i` | X/Y/Z step counts. |

(Standard mainline commands also in play, already open: `endstop_home` (the
swap-pin trigger → trsync endstop), `query_analog_in`, `query_counter`.)

---

## The host/MCU line — i.e. exactly what can become Python vs. the floor

**Stays on the MCU (the floor — Creality's stock C, timing-critical):**
- CS1237 register I/O + real-time sample acquisition (the `start_prtouch_pres`/`apax` loop).
- The digital filter (`ned_tftr/hftr/lftr` → the FTR waveform).
- The trigger-hold comparator (`min/max/add_hold`,`lmt_dead`) that asserts the swap pin.
- Sample buffering.

**Moves to Python (everything above the wire — the blob's host core + features):**
- Issuing config/start/read/stop; consuming `resault_prtouch_pres/apax` `ticks[]`/`datas[]`.
- `get_bst_time` tap-time refinement (de-rotation/baseline/argmin) — the bench logged the
  SRC/FTR waveforms arriving at the host and the host computing `best_indx`, so this is
  host-side (HYPOTHESIS-leaning-FACT; triangulate vs `deliverables/prtouch_v3.md` §get_bst_time).
- The probe session / tare / multi-sample orchestration.
- All feature algorithms (fall_comp, outlier, precise-G28, PA-tune, thermal-comp,
  high_low, nozzle-clean) — **already re-implemented in Python** in `mainline_klipper/`.

---

## Feasibility gate — ANSWERED (favorably)

The open question was "does the stock firmware expose the primitives a Python sensing
layer needs, or only triggered-tap dumps?" The dict settles it:

- **Raw sample readback exists** — `read_prtouch_pres is_src=…` + `resault_prtouch_pres
  ticks/datas` return the raw (SRC) or filtered (FTR) buffers on demand. ✓
- **PA/continuous acquisition has a dedicated path** — `start_prtouch_apax` →
  `resault_prtouch_apax datas+espds` is purpose-built for the PA sweep (pressure vs speed),
  so `pa_tune` doesn't need a generic free-running collector. ✓
- **The trigger/endstop path is standard** — the swap pin + `endstop_home` (mainline already
  speaks this). ✓

→ The Python host replacement is **viable with stock firmware**, and the protocol surface is
small (~15 cmds / 5 resps, 3 families).

---

## Mapping to the open Python stack

| Open Python piece | Drives | Backs |
|---|---|---|
| **new** `prtouch_load_cell.py` (sensing core) | `config/start/read/stop_prtouch_pres` | a mainline-`load_cell`-shaped sensor object |
| mainline `load_cell_probe.py` (already open) | the swap pin + `endstop_home` | the `probe` object (replaces the blob's `PRTouchEndstopWrapper`) |
| `load_cell_pa_tune.py` (retarget) | `*_prtouch_apax` | AUTO_APAX |
| the 12 feature modules (already Python) | the `load_cell`/`probe`/`bed_mesh` interfaces | unchanged |

---

## Triangulation resolved (2026-06-01) — ready to code against

- **`cfg_regs`** — 1 byte `[6]=REFO,[5:4]=SPEED(00/01/10/11=10/40/640/1280),[3:2]=PGA
  (00/01/10/11=1/2/64/128),[1:0]=CH`; stock `0x3C`=1280/128. (`deliverables/prtouch_v3.md`
  §4 + `mainline_klipper/docs/cs1237_protocol.md`, verified vs 3 live values.)
- **`tri_hold`/trigger** — `pres_tri_hold=min,max,add` (4000,10000,500); `lmt_dead`=arming
  dead-zone. `min==max` ⇒ raw streaming (no trigger). K2 path = staged monotonic-rise test
  (`chk[2]≤chk[3]≤chk[4]` + `min / min+add / min+2·add`), sets `tri_chxs|=1<<ch`. On trigger the
  MCU sets `acq_tick=0` and asserts `swp_pin` in HW. (§5/§6, `pres_tri_check@00010be0`.)
- **`get_bst_time`** — HOST-side (`PrtouchApax._handle_resault`/`get_bst_time`), so
  Python-replaceable. (§6b, deliverable residual list.)
- **`ticks`/`datas` zip format** — DECODED from `prtouch_write_zip@0001006c` /
  `prtouch_read_zip@00010108`: `[count][ceil(N/4) tile bytes, 2-bit codes 0..3=1..4B,
  REVERSED order][LE signed deltas, lst_data resets to 0 per blob]`. Ported as `unzip()` in
  `mainline_klipper/klippy/extras/prtouch_load_cell.py` (smoke-tested). Caveats to validate vs a
  captured blob: reversed tile order + a possible +1 pad when `N%4==0`.

**Scaffold created:** `mainline_klipper/klippy/extras/prtouch_load_cell.py` — same host
interface as `cs1237.py`, prtouch backend; config + MCU bindings + `unzip()` are real, the
measurement/dispatch + probe-trigger paths are stubbed (see its DESIGN DECISION block: HW
swap-trigger (A) vs host-side detection (B)).

## Implementation status (2026-06-01)

Open-Python host stack on stock MCU firmware — what exists now (all compiles):

- **Sensor — `mainline_klipper/klippy/extras/prtouch_load_cell.py`:** complete. Same host
  interface as `cs1237.py`; streams force via `config/start/stop_prtouch_pres` (streaming mode
  `min==max`) → `resault_prtouch_pres` → `unzip()` → `BatchBulkHelper` `add_client`. Also exposes
  `arm_trigger()`/`disarm()`/`read_waveform()` for the probe. `unzip()` passes a 7-case
  self-consistency test (`scratch/test_prtouch_unzip.py`).
- **Probe — `mainline_klipper/klippy/extras/prtouch_probe.py`:** complete (path A). Subclasses
  mainline `probe.ProbeEndstopWrapper` (swap-pin `config_endstop`), brackets each descend with
  `arm_trigger()`/`disarm()`. Registers as the printer `probe`.
- **Feature modules (12) + `load_cell_pa_tune`:** NO changes needed — verified none reference
  `cs1237`; all ride the `load_cell` object interface (`pa_tune` via `get_collector()`).
- **Registration:** add `prtouch` to mainline `load_cell.py`'s sensor dict (sibling to the
  `cs1237_load_cell.patch` line).

NOT done / needs a deploy to validate:
- `unzip()` vs a **real captured blob** (the two CAVEATS above) — no raw blob in the read-only logs.
- `get_bst_time` sub-sample trigger-Z refinement (precision upgrade; bare trigger Z works without it).
- Streaming↔trigger mode coordination at runtime (single-mode acquisition) and tick clock-alignment
  ordering — both reasoned, neither runtime-verified.
- Optional: Creality's MCU-synced `apax` path for higher-precision PA (current `pa_tune` uses the
  host `get_collector` approximation, which works as-is).

## Open items (for the implementation phase)
- Triangulate the behavioral notes (esp. `get_bst_time` host-side; `cfg_regs` bit layout —
  the dict's `config`/`enumerations` blocks + the deliverable's CS1237 §) before coding.
- Exact units/encoding of `ticks`/`datas` (`%.*s` = length-prefixed byte blobs → decode width).
- `tri_chxs`, `expar0/1`, `sta_swap` semantics.
- Confirm the apax path gives enough continuous coverage for `pa_tune` (vs. windowed).
- `step` family is the trigger/loopback bookkeeping — confirm whether the Python probe needs
  it directly or only via mainline `endstop_home`/trsync.
