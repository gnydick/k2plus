# RE 101 · Chapter 7 — Mapping the Public Surface: gcode Commands and Config Keys

> **Objective.** After this chapter you can enumerate a module's *entire public
> interface* — every operator-facing command and every configuration parameter — purely
> from text: the command-registration idioms in the host code and the parameter names
> paired with their values in the shipped config. You will do it on `prtouch_v3`, cross-
> reading three independent text sources (a readable v1 sibling, the active board's
> `printer.cfg`, and a `strings` dump of the compiled `.so`), and you will come out with a
> single table of the contract the device exposes — including the *active* register byte
> that becomes a ground-truth oracle for the decompilation work in later volumes.

---

## 1. Concept — the public surface is the contract, and it is made of text

A subsystem talks to the outside world through two surfaces, and **both are text** even
when the *logic* behind them is compiled away:

1. **Commands** — the operator-facing verbs. In Klipper these are *gcode commands*
   (`BED_MESH_CALIBRATE`, `NOZZLE_CLEAR`). Each one is *registered* by name in the host
   code through a fixed idiom, and the registration line carries the name as a string
   literal whether or not the body that follows is readable.
2. **Configuration** — the named parameters the operator (or the factory) sets. In
   Klipper these live in `printer.cfg` under a section header (`[prtouch_v3]`), and the
   host reads them through *accessor* calls keyed by the parameter name.

This is the **first thing you can map with certainty**, and it is worth doing *before*
you touch a disassembler. The reason is leverage:

- The command list is the menu of everything the subsystem can be *asked* to do. It
  bounds the behavior — if a verb isn't registered, the operator can't invoke it.
- The config keys are the knobs that *change* that behavior, and the shipped config pins
  the **active values** — not the defaults, the values this specific machine actually
  runs with. Those active values are gold: a config byte you can *read straight out of a
  text file* later becomes a **ground-truth oracle** to triangulate a decompiled encoder
  against (Chapter 1's feeder class ② — strings — meeting class ⑤ — the shipped config).
  This is exactly the move that caught a wrong CS1237 register layout in receipt 1 of
  Chapter 1: a single config byte, `pres_cfg_regs:60`, refuted a decompiled bit-encoder.

The transferable principle: **a program's public surface is discoverable from its
registration idioms and its configuration accessors, both of which survive compilation as
string literals.** Find the registration idiom, enumerate every call; find the config
section, enumerate every key and its shipped value. You now hold the contract.

This chapter is the payoff of "read the readable layer first" (the RE-101 spine). We are
*not* decompiling yet — we are reading Python you can `cat`, a config you can `cat`, and a
`strings` dump. The compiled `.so` shows up only as a flat list of literals, and even that
is enough to enumerate the surface when the logic is hidden.

---

## 2. The registration idiom — enumerate every command from one grep

Klipper host modules expose gcode commands through one call, repeated once per command:

```
self.<gcode>.register_command('NAME', self.cmd_NAME, desc=self.cmd_NAME_help)
```

Three things are nailed down by that idiom, and all three are *string-stable* — they
survive into the binary because the runtime needs them:

- the **public command name** (`'NAME'`, the gcode verb the operator types),
- the **handler method** (`self.cmd_NAME` — note the `cmd_` prefix convention), and
- the **help string** (`desc=self.cmd_NAME_help` — what `HELP` prints).

So to enumerate every command a module offers, you do not read the logic at all — you grep
for `register_command`. The K2 Plus ships a *readable* v1 sibling of the load-cell probe,
`prtouch.py` (plain Python, not compiled), and its constructor is the cleanest possible
illustration. Here is the whole registration block, verbatim, with its surrounding
constructor for bearings (`rootfs/usr/share/klipper/klippy/extras/prtouch.py:106-118`):

```python
class PRTouchEndstopWrapper:
    def __init__(self, config):
        self.cfg = PRTouchCFG(config)
        self.val = PRTouchVAL(config)
        self.obj = PRTouchOBJ(config)

        self.obj.printer.register_event_handler('klippy:mcu_identify', self._handle_mcu_identify)
        self.obj.gcode.register_command('PRTOUCH_TEST', self.cmd_PRTOUCH_TEST, desc=self.cmd_PRTOUCH_TEST_help)
        self.obj.gcode.register_command('PRTOUCH_READY', self.cmd_PRTOUCH_READY, desc=self.cmd_PRTOUCH_READY_help)
        self.obj.gcode.register_command('NOZZLE_CLEAR', self.cmd_NOZZLE_CLEAR, desc=self.cmd_NOZZLE_CLEAR_help)
        self.obj.gcode.register_command('CHECK_BED_MESH', self.cmd_CHECK_BED_MESH, desc=self.cmd_CHECK_BED_MESH_help)
        self.obj.gcode.register_command('MEASURE_GAP_TEST', self.cmd_MEASURE_GAP_TEST, desc=self.cmd_MEASURE_GAP_TEST_help)
        pass
```

Read it as a list, not as code. The five `register_command` lines *are* the v1 command
list, complete:

| gcode command | handler | help anchor |
|---|---|---|
| `PRTOUCH_TEST` | `cmd_PRTOUCH_TEST` | `cmd_PRTOUCH_TEST_help` |
| `PRTOUCH_READY` | `cmd_PRTOUCH_READY` | `cmd_PRTOUCH_READY_help` |
| `NOZZLE_CLEAR` | `cmd_NOZZLE_CLEAR` | `cmd_NOZZLE_CLEAR_help` |
| `CHECK_BED_MESH` | `cmd_CHECK_BED_MESH` | `cmd_CHECK_BED_MESH_help` |
| `MEASURE_GAP_TEST` | `cmd_MEASURE_GAP_TEST` | `cmd_MEASURE_GAP_TEST_help` |

The line *above* the registrations — `register_event_handler('klippy:mcu_identify', …)` —
is the same idiom for a *different* surface: internal lifecycle hooks, not operator
commands. Distinguishing the two is part of the skill: `register_command` is the public
surface; `register_event_handler` is plumbing the operator never types. Don't put event
handlers in your command table.

### The handler and the help string are *also* free findings

The idiom hands you two more things. First, the `cmd_NAME_help` anchor resolves to a
literal elsewhere in the same file, and grepping for it gives you the one-line description
the device itself shows. From `prtouch.py:759`, `:772`, `:777`, `:782`, `:793`:

```python
    cmd_PRTOUCH_TEST_help = "Test the PR-Touch."
    cmd_PRTOUCH_READY_help = "Test the ready point."
    cmd_CHECK_BED_MESH_help = "Check the bed mesh."
    cmd_MEASURE_GAP_TEST_help = "Measure z gap."
    cmd_NOZZLE_CLEAR_help = "Clear the nozzle on bed."
```

Second, the handler body tells you the command's *arguments* — and again it's plain to
read. `cmd_PRTOUCH_TEST` (`prtouch.py:760-770`) parses its gcode parameters right at the
top, one `gcmd.get_*` per argument:

```python
    cmd_PRTOUCH_TEST_help = "Test the PR-Touch."
    def cmd_PRTOUCH_TEST(self, gcmd):   # PRTOUCH_TEST X=20 Y=20 Z=-4 S=0.0125
        pos = self.obj.toolhead.get_position()
        rdy_x = gcmd.get_float('X', pos[0])
        rdy_y = gcmd.get_float('Y', pos[1])
        rdy_z = gcmd.get_float('Z', pos[2])
        speed = gcmd.get_float('SPEED', 1.0)
        min_hold = gcmd.get_int('MIN_HOLD', self.cfg.min_hold)
        max_hold = gcmd.get_int('MAX_HOLD', self.cfg.max_hold)
        self._move([rdy_x, rdy_y, rdy_z], self.cfg.g29_xy_speed)
        self.probe_by_step([rdy_x, rdy_y, rdy_z], speed, 50, min_hold, max_hold, True)
        pass
```

The `gcmd.get_float('X', …)` / `gcmd.get_int('MIN_HOLD', …)` calls enumerate the
command's parameters (`X`, `Y`, `Z`, `SPEED`, `MIN_HOLD`, `MAX_HOLD`) and their defaults —
and the author even left the invocation shape as a comment (`# PRTOUCH_TEST X=20 Y=20
Z=-4 S=0.0125`). That `gcmd.get_*('PARAM', default)` line is the *argument-enumeration*
idiom, the sibling of `register_command`. You will see this exact shape again in Volume
201/301 — except there it's an arg-count branch in stripped decomp instead of a readable
`gcmd.get_float`. The readable version here is the Rosetta stone for the compiled one.

> **Why teach v1 first when our target is v3?** Because v1 is the *readable* form of the
> *same idiom*. The v3 module (`prtouch_v3_wrapper.cpython-39.so`) is compiled Cython —
> its `register_command` calls are buried in machine code. But the idiom is identical, so
> once you can read it in v1 you can recognize its *fingerprints* (the `cmd_*` names, the
> `*_help` anchors) in the v3 `strings` dump (§4). v1 teaches the pattern; v3 is where you
> apply it through the compilation.

---

## 3. The config surface — the shipped `[prtouch_v3]` section pins the ACTIVE values

The second half of the public surface is configuration. In Klipper, a module's parameters
live under a bracketed section header in `printer.cfg`, and the host reads each one with a
`config.get*('key', …)` accessor. Two facts make the shipped config a *primary* source:

1. The section header names the module (`[prtouch_v3]` ⇔ the `prtouch_v3` extra).
2. The values in the *shipped* file are the **active** ones — what this machine runs —
   not the library defaults. (Chapter 1's Evidence-key discipline calls this `[CFG]`.)

We established in the deliverable (`deliverables/prtouch_v3.md:44-59`) that the active
profile for *this* board (`F008` = K2 Plus, board `CR0CN240110C10`) is
`config/F008_CR0CN240319C13/printer.cfg`, not the plain `F008/` fallback. Here is the live
`[prtouch_v3]` section from that file, verbatim, with the `[bed_mesh]` header that follows
it for bearings (`rootfs/usr/share/klipper/config/F008_CR0CN240319C13/printer.cfg:324-357`):

```ini
[prtouch_v3]
z_offset: 0
speed: 5
quick_lift_speed:100
samples: 1
samples_result: average
samples_tolerance_retries: 5
samples_tolerance: 0.5
prth_clr_probe_pos:150,355
step_swap_pin: !PC7
pres_swap_pin: nozzle_mcu:PA15

prth_msg_show: True
#prth_dbg_ippt: 172.21.20.205

pres_cs0_pin: nozzle_mcu:PB13, nozzle_mcu:PB14
pres_tri_hold:4000, 10000, 500
# prth_tmp_comp: 26,300,0,0.135 #默认使用非线性温度补偿功能，26,300,0,0.11 使用2.5mm不削薄应变片+提高应变片激励电压方案 #26,300,0,0.135削薄应变片 
enable_not_linear_comp:True #是否使能温度非线性补偿功能，True使能 False不使能(使用线性补偿)
pres_cfg_regs:60 #60（1280/128）44（640/128）56（1280/64）
# prth_gas_calr:0.001 # 高斯滤波标准差的开方，0.001 ~ 10，值越小，网床平滑滤波程序越弱,注释为关闭
prth_max_chps:8
prth_tri_zacc:1000
prth_min_fans:0.6
# regional_prtouch_switch: False # 区域调平开关，默认True开启
# regional_prtouch_percentage:0.8
high_low_temp_leveling:True
bed_mesh_fall_comp_diagonal: -0.045, -0.045, -0.025, -0.025, -0.02
bed_mesh_fall_comp_axis:-0.055, -0.055, -0.035, 0, 0, 0, -0.025, -0.025, -0.035
# bed_mesh_add_comp: 0.035, 0.020, 0
# horizontal_move_z_quick: 1 # mm 探测时的抬升高度 
need_steady_regional:0.8 # 需要热床稳定区域

[bed_mesh]
```

Read this as a key/value list. Every uncommented `key: value` line is an **active** config
parameter. Group them by function — that grouping *is* your understanding of what knobs
exist:

- **Standard probe params** (mainline-Klipper-shared): `z_offset`, `speed`, `samples`,
  `samples_result`, `samples_tolerance`, `samples_tolerance_retries`.
- **Pins** (which GPIO on which MCU): `step_swap_pin: !PC7` (main MCU, no prefix),
  `pres_swap_pin: nozzle_mcu:PA15`, `pres_cs0_pin: nozzle_mcu:PB13, nozzle_mcu:PB14`
  (the CS1237 clock + data lines on the nozzle board).
- **CS1237 ADC register**: `pres_cfg_regs:60` (the rate/gain byte — §5).
- **Fall-comp / region-leveling**: `bed_mesh_fall_comp_diagonal`,
  `bed_mesh_fall_comp_axis`, `high_low_temp_leveling`, `need_steady_regional`.
- **Thermal / misc**: `enable_not_linear_comp`, `prth_tmp_comp` (commented),
  `prth_min_fans`, `prth_max_chps`, `prth_tri_zacc`, `prth_msg_show`, `quick_lift_speed`,
  `prth_clr_probe_pos`, `pres_tri_hold`.

### Commented lines tell you the *possible* surface, not the active one

Three lines are commented out (`# prth_tmp_comp`, `# regional_prtouch_switch`,
`# regional_prtouch_percentage`, `# prth_gas_calr`, `# bed_mesh_add_comp`,
`# horizontal_move_z_quick`). They are **not active** — the operator has disabled them —
but they reveal *that the key exists and is accepted*. Treat them as "surface exists,
value not active." This distinction matters for the oracle use: an active value is a fact
you can triangulate against; a commented value tells you only the key's *name* and a
sample. The deliverable records exactly this nuance for `regional_prtouch_switch`
(commented out here) when bounding the `high_low_temp_leveling` feature.

### The operator's own comments are free decode

Notice the inline comments are doing your work for you. `enable_not_linear_comp` carries a
Chinese gloss explaining True = enable non-linear temp compensation. `need_steady_regional`
glosses as "需要热床稳定区域" (bed region that must be thermally stable). And the headline
case — `pres_cfg_regs:60 #60（1280/128）44（640/128）56（1280/64）` — is a **complete decode of
the register's meaning written by the firmware author** (§5). When the vendor leaves a
comment next to a config value, that comment is an independent source (it's the author
telling you the semantics), and you should harvest it verbatim.

---

## 4. The compiled module — `strings` surfaces the v3 surface even though the logic is gone

v1 was readable Python. The *real* K2 Plus probe is `prtouch_v3_wrapper.cpython-39.so` —
compiled Cython, a stripped ARM ELF. You cannot read its `register_command` calls as
Python. But the *names* the registration idiom requires (`cmd_*`, `cmd_*_help`, the config
keys) are interned string literals, and `strings` pulls them straight out. Here is a span
of the dump (`evidence/2026-05-27_prtouch_v3_wrapper_strings.txt:209-216`) — the qualified
method names that anchor the v3 command surface:

```text
PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE
PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.<locals>.get_regional_cal_data
PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.<locals>.probe_abnormal_retry
PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.<locals>.cal_bst_probe_z
PRTouchEndstopWrapper.bed_mesh_fall_comp_diagonal
PRTouchEndstopWrapper._handle_home_rails_end
PRTouchEndstopWrapper._handle_home_rails_begin
PRTouchEndstopWrapper._handle_homing_move_end
```

The leading qualifier (`PRTouchEndstopWrapper.`, `PrtouchPres.`, `PrtouchApax.`) is the
**owning class** — Cython emits fully-qualified names, so the dump tells you not just
*which* commands exist but *which class owns each*. That ownership grouping is what the §6
diagram's left column is built from. Further down, the three classes' command handlers
appear together (`strings.txt:285-294`, `:416-422`):

```text
PRTouchEndstopWrapper.cmd_TEST_SWAP
PRTouchEndstopWrapper.cmd_TEST_REPROBE
PRTouchEndstopWrapper.cmd_TEST_PRTOUCH
PRTouchEndstopWrapper.cmd_TEST_BED_MESH_CAL
PRTouchEndstopWrapper.cmd_SET_TEMP_NOT_LINEAR
PRTouchEndstopWrapper.cmd_SET_CUMULATIVE_HEATING_TIME
PRTouchEndstopWrapper.cmd_SAFE_MOVE_Z.<locals>.syn_probe
PRTouchEndstopWrapper.cmd_PRTOUCH_PLATFORM_DET
PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR
PRTouchEndstopWrapper.cmd_NEXT_HOMEZ_NACCU
```

```text
PrtouchPres.cmd_TEST_PRES
PrtouchPres.cmd_READ_PRES
PrtouchPres._build_config
PrtouchApax.cmd_WAVE_APAX
PrtouchApax.cmd_TEST_APAX
PrtouchApax.cmd_AUTO_APAX
PrtouchApax._build_config
```

And the `cmd_*_help` anchors — the same help-string idiom from §2 — appear as their own
cluster (`strings.txt:552-558`), confirming each command has a registered description even
though we can't read the description's text from this view:

```text
cmd_WAVE_APAX_help
cmd_TEST_SWAP_help
cmd_TEST_PRES_help
cmd_TEST_APAX_help
cmd_READ_PRES_help
cmd_PROBE_ACCURACY
cmd_AUTO_APAX_help
```

> **What you can and cannot conclude from `strings` alone.** Seeing
> `PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR` proves the *name* exists and names its owning
> class — that's enough to enumerate the surface. It does **not** prove the gcode verb is
> registered as `NOZZLE_CLEAR` (the registration string could differ from the method
> name) and it tells you nothing about the arguments. By the Chapter-1 rule this is *one*
> source (class ②, strings). The deliverable upgrades each v3 command to CONFIRMED by
> pairing the strings dump with a second source — the Cython traceback/qualname anchors
> in the *decompiled* `.so` (class ①) — noted at `deliverables/prtouch_v3.md:65-66`:
> *"All names verified via Cython traceback anchors in the decompiled `.so`."* Enumerating
> from strings is the RE-101 move; confirming the registration is the RE-301 move.

### The config keys surface here too

The same dump carries the config-key literals — the *names* of every parameter the module
will accept, active or not. Scattered through `strings.txt` (e.g. `:386`, `:390`, `:449`,
`:450`, `:459`, `:481`, `:484`):

```text
regional_prtouch_percentage
bed_mesh_fall_comp_diagonal
regional_prtouch_switch
horizontal_move_z_quick
bed_mesh_fall_comp_axis
high_low_temp_leveling
enable_not_linear_comp
```

and `pres_cfg_regs` itself is a recovered name literal in the same module — RE-301 ch3's
name-recovery table (`RE-301-compiled-protections/03_name-recovery.md:305`) emits the row
`0x0015cc80  0x0014cc80  0x0012fd4d  14  pres_cfg_regs`, i.e. the 14-char key interned in
the `.so`. The lesson: **the strings dump is the
union of all config keys the module knows about**, while `printer.cfg` is the subset that
is *active on this machine*. Cross-reading the two tells you which keys have a known active
value (from `[CFG]`) and which are name-only (defaults unknown until you decompile). The
deliverable states this split explicitly (`deliverables/prtouch_v3.md:101-104`):
*"Additional keys seen in `[STR]` but not in the active F008 file (host-side, defaults
unknown): `pres_use_hx711`, `pres_adc%d_pin`, `regional_prtouch_percentage`, … Full
enumeration requires the `.so` decomp (Unknowns)."*

---

## 5. Landmark — `pres_cfg_regs:60`, a free register decode the operator wrote down

Of everything on the surface, one line is special, and it is the reason this chapter
insists you harvest the *shipped* values and the inline comments. From
`printer.cfg:343`:

```ini
pres_cfg_regs:60 #60（1280/128）44（640/128）56（1280/64）
```

`pres_cfg_regs` is the byte written to the CS1237 ADC's config register — it selects the
**sample rate** and the **PGA gain**. The decimal value here is `60`. And the operator's
inline comment is a three-row lookup table that decodes the register *for you*, using only
the firmware author's own annotation:

| `pres_cfg_regs` value | comment decode | meaning |
|---|---|---|
| `60` (active) | `60（1280/128）` | rate **1280 Hz**, gain **128×** |
| `44` | `44（640/128）` | rate **640 Hz**, gain **128×** |
| `56` | `56（1280/64）` | rate **1280 Hz**, gain **64×** |

You do not need the CS1237 datasheet, and you do not need to read a single line of
decompiled bit-shifting, to state: **the active K2 Plus load-cell ADC is sampling at
1280 Hz with 128× gain.** The operator wrote the decode next to the value. That is a class
②/⑤ fact (a string the author embedded), obtained from a text file, before any RE.

This is the ground-truth oracle the chapter promised. In a later volume you will
decompile the encoder that *produces* this byte (`pres_csx_w_cfg`), and you will need an
independent way to check whether your reconstruction of its bit layout is right. The check
is this line: feed your reconstructed encoder the inputs "1280 Hz, 128× gain" and it must
emit `60`; feed it "640 Hz, 128×" and it must emit `44`. The deliverable's CS1237 section
uses exactly this triangulation (`deliverables/prtouch_v3.md:158`): *"`[CFG] pres_cfg_regs:
60` with the inline note `60(1280/128) 44(640/128)` = CS1237 config register selecting
sample-rate / PGA gain."* And Chapter 1's receipt 1 is the cautionary tale — a decompiled
encoder that *disagreed* with this byte was wrong, and the byte caught it. **The active
config value you can read today is the oracle that validates the decompiled encoder you
read next year.** That is why mapping the surface comes first.

---

## 6. The two-column map (diagram)

Here is the public surface as a two-column map: on the left, every gcode command grouped
by its owning class (recovered from the qualified names in §4); on the right, the config
keys grouped by function (from §3). Edges connect a command to the config keys it consumes
— the dependency that turns "a list of names" into "an interface."

```{mermaid}
flowchart LR
  subgraph CMDS["gcode commands — by owning class"]
    direction TB
    subgraph WRAP["PRTouchEndstopWrapper"]
      direction TB
      C_PD["PRTOUCH_PLATFORM_DET"]
      C_NC["cmd_NOZZLE_CLEAR"]
      C_BMC["cmd_BED_MESH_CALIBRATE"]
      C_SMZ["SAFE_MOVE_Z"]
      C_SNL["SET_TEMP_NOT_LINEAR"]
      C_TS["cmd_TEST_SWAP"]
    end
    subgraph PRES["PrtouchPres"]
      direction TB
      C_TP["cmd_TEST_PRES"]
      C_RP["cmd_READ_PRES"]
      C_PC["PRES_CHECK"]
    end
    subgraph APAX["PrtouchApax"]
      direction TB
      C_WA["cmd_WAVE_APAX"]
      C_AA["cmd_AUTO_APAX"]
      C_TA["cmd_TEST_APAX"]
    end
  end

  subgraph KEYS["config keys — by function"]
    direction TB
    subgraph PINS["pins"]
      K_SSP["step_swap_pin = !PC7"]
      K_PSP["pres_swap_pin = nozzle_mcu:PA15"]
      K_CS0["pres_cs0_pin = nozzle_mcu:PB13,PB14"]
    end
    subgraph ADC["CS1237 reg"]
      K_CFG["pres_cfg_regs = 60 (1280Hz/128x)"]
      K_TRI["pres_tri_hold = 4000,10000,500"]
    end
    subgraph FALL["fall-comp / region"]
      K_FCD["bed_mesh_fall_comp_diagonal"]
      K_FCA["bed_mesh_fall_comp_axis"]
      K_HLT["high_low_temp_leveling = True"]
    end
    subgraph THERM["thermal"]
      K_NLC["enable_not_linear_comp = True"]
      K_TMP["prth_tmp_comp (commented)"]
    end
  end

  C_TS  --> K_SSP
  C_TS  --> K_PSP
  C_TP  --> K_CS0
  C_TP  --> K_CFG
  C_TP  --> K_TRI
  C_RP  --> K_CS0
  C_BMC --> K_FCD
  C_BMC --> K_FCA
  C_BMC --> K_HLT
  C_SNL --> K_NLC
  C_SNL --> K_TMP
  C_AA  --> K_CFG
```

The map encodes three findings at once: the *commands* (left, what you can ask), the
*config* (right, what you can tune), and the *coupling* (edges, which command reads which
key). `cmd_TEST_SWAP` exercises the two swap pins; `cmd_TEST_PRES`/`cmd_READ_PRES` drive
the CS1237 (so they consume `pres_cs0_pin`, `pres_cfg_regs`, `pres_tri_hold`);
`cmd_BED_MESH_CALIBRATE` reads the fall-comp + `high_low_temp_leveling` keys (the latter
edge is the very read at decomp L13010 that Chapter 1 used to refute the two-temperature
model). The edges are *hypotheses-by-naming* at this stage — confirmed where the
deliverable's protocol/algorithm sections cite the consuming line; treat an unconfirmed
edge as a lead, not a fact.

> **UPDATE (2026-05-29):** the `cmd_BED_MESH_CALIBRATE → high_low_temp_leveling` consume-edge
> is now confirmed at its consuming line, and the *behavior* behind it is **RESOLVED** — a
> reminder that an edge stays a hypothesis-by-naming only until you read the consumer. The
> read lives inside `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`): the flag picks the probe
> traversal *order* — false → a Y-major serpentine (`LAB_000e29a8`); true → it reads
> `heater_bed.target_temp` and, only when `target_temp < 80` (`DAT_0015dbe0 =
> PyLong_FromLong(0x50)`, i.e. `80`, `Py_LT`), runs the transposed X-major serpentine, else
> jumps back into the identical false-arm code. It does **not** gate leveling and does **not**
> change which points are probed — Chapter 1's two-temperature refutation still stands; the
> flag's real job is narrower than the surface name suggests. The full mechanism and the
> "an honest endpoint is provisional with respect to method" lesson (its role sat
> `UNDETERMINED` for months, until a line-by-line read of both arms — a channel we had not
> exhausted — settled it) live in PhD Ch. 12 §7a; the transcription is deliverable
> `prtouch_v3.md` §10 item 7. Note the discipline this chapter teaches in §4/§7 still binds:
> a config *key on the surface* tells you only the key exists; what it *does* is a claim you
> close at the consuming line, not at the name.

---

## 7. Recreate-anywhere recipe

The target was a Klipper extra; the move generalizes to any module with a registration
idiom and an external config.

1. **Find the registration idiom.** Every framework has one: Klipper
   `gcode.register_command('NAME', handler, desc=…)`; a CLI tool's `argparse`
   `add_argument`/`add_parser`; an HTTP service's route decorators (`@app.route("/x")`);
   a plugin host's `register(...)` / `EXPORT_SYMBOL`. Grep for it and list every call —
   each call is one public entry point with its name as a string literal.
2. **Harvest the name, the handler, and the help/metadata** from each registration line.
   The help string and the handler's argument-parsing prologue (`gcmd.get_*`,
   `args.add_argument`, request-param reads) enumerate the *parameters* of each command.
3. **Find the config surface.** Locate the section header (`[module]`, a JSON/YAML/TOML
   block, env-var prefix) and list every key. Then find the accessor idiom
   (`config.getfloat('key', default)`, `os.environ['KEY']`, `cfg["key"]`) to confirm which
   keys the code actually reads.
4. **Distinguish ACTIVE from POSSIBLE.** The *shipped* config pins active values; commented
   or absent keys are surface-that-exists-without-an-active-value. Record both, labeled.
   The active values are your oracles.
5. **When the logic is compiled, fall back to `strings`.** The registration names, help
   anchors, and config keys are string literals that survive compilation. `strings the.so`
   (or the language's metadata table — see RE-301 ch3 for the principled version) gives you
   the *union* of names; cross-read against the shipped config to split active from
   name-only.
6. **Build the two-column map** (commands × config) and draw the consume-edges you can
   justify from a second source. Leave name-only edges as leads.

**What changes off-target.** A non-Python target swaps the idiom (decorators, macros,
descriptor tables) but not the principle — names that the runtime *resolves* survive as
strings. A binary with **no** readable sibling (we were lucky to have v1 `prtouch.py`)
forces you to learn the idiom from the framework's open-source headers instead. A config
format other than INI (registry hive, protobuf, a baked-in default blob) changes *where*
you read the active values, but "shipped value = active = oracle" still holds. And where
the strings dump gives only one source, remember Chapter 1: it's a HYPOTHESIS until a
second class (the decompiled registration, the caller, the device) agrees.

---

## 8. Pitfalls

- **Mistaking event handlers / internal callbacks for public commands.**
  `register_event_handler('klippy:mcu_identify', …)` sits right beside the
  `register_command` lines (`prtouch.py:112`) but is *not* an operator command. Symptom:
  your command table has entries the operator can't type. Fix: only count the
  `register_command` idiom; everything else (`register_event_handler`,
  `register_config_callback`, `register_response`) is plumbing.
- **Treating a method name in `strings` as a confirmed registered command.**
  `PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR` proves the *method* exists; it does not prove
  the gcode verb is `NOZZLE_CLEAR`, nor what it takes. Symptom: a command table that's
  really a method list. Fix: it's one source (class ②). Confirm the registration via a
  second source (the decompiled `register_command` call, or — for shared commands — the
  config/protocol that uses it), as the deliverable does at `:65-66`.
- **Reading the wrong config profile.** The K2 Plus ships several `F008*` profiles; only
  `F008_CR0CN240319C13/printer.cfg` is active for this board (`deliverables/prtouch_v3.md:54`).
  Symptom: "active" values that don't match the running machine. Fix: chase the selection
  logic (`/etc/init.d/klipper:copy_config()` keyed on model/board/struct-ver) to the *one*
  profile that's live, and cite *that* path.
- **Counting a commented-out key as active.** `# regional_prtouch_switch: False` is
  disabled — its value is not in force, and the comment's `默认True开启` ("default True,
  enabled") says the *default* differs from the shown sample. Symptom: an "active value"
  that the running config never applies. Fix: split active (uncommented) from
  surface-only (commented/absent); only the uncommented value is an oracle.
- **Ignoring the operator's inline comments.** The `pres_cfg_regs:60 #60（1280/128）…`
  decode is *the* fastest path to the ADC's rate/gain, and it's free. Symptom: you reach
  for the datasheet or the decompiler for a fact the author already wrote down. Fix:
  harvest inline comments verbatim; they are an independent (author-stated) source. (Watch
  the encoding — these are UTF-8 CJK comments; don't mangle them.)
- **Assuming the v1 surface equals the v3 surface.** v1 `prtouch.py` registers five
  commands; v3 registers far more (`PRTOUCH_PLATFORM_DET`, `AUTO_APAX`, `WAVE_APAX`,
  `BED_MESH_CALIBRATE`, …). Symptom: an undercount because you read only the readable
  sibling. Fix: use v1 to *learn the idiom*, then enumerate v3 from its own strings +
  config.

---

## 9. Exercise

Use only files already in this repo; do not flash or command the device.

1. **Build the full prtouch_v3 public-surface table.** Produce a single table with two
   parts:
   - **Commands**: every gcode command, with its **owning class**, recovered from the
     qualified `cmd_*` names in `evidence/2026-05-27_prtouch_v3_wrapper_strings.txt`
     (start from the deliverable's enumeration at `deliverables/prtouch_v3.md:69-79`:
     `PRTouchEndstopWrapper`, `PrtouchPres`, `PrtouchApax`). For each, note whether a
     `cmd_*_help` anchor also appears in the dump.
   - **Config keys**: every `[prtouch_v3]` key, with its **active value** from
     `rootfs/usr/share/klipper/config/F008_CR0CN240319C13/printer.cfg:324-356`. Mark each
     key `ACTIVE` (uncommented in printer.cfg, value known), `COMMENTED` (present but
     disabled, value shown but not in force), or `STRINGS-ONLY` (a key seen in the `.so`
     dump but absent from this profile — e.g. `pres_use_hx711`, `pres_adc%d_pin`,
     `regional_prtouch_percentage`; defaults *unknown*).
2. **Decode the register from the comment alone.** Using *only* the inline comment on
   `printer.cfg:343` (`#60（1280/128）44（640/128）56（1280/64）`), state the sample rate and PGA
   gain selected by the active `pres_cfg_regs:60`. Then write the one-sentence experiment
   (or second source) that would *confirm* your decode — and name which Chapter-1 feeder
   class it belongs to. (Hint: receipt 1.)
3. **Find a command that exists in v3 but not v1, and one config key that is strings-only.**
   For the command, cite the line in the strings dump that proves it. For the key, cite
   both that it's in the dump and that it's *absent* from the active printer.cfg — and say
   what you'd need to recover its default (Answer shape: the `.so` decomp's
   `config.get*` accessor; that's a Volume 301/401 task).

> **Checkpoint.** You can now enumerate a module's entire public surface from text alone —
> commands from the `register_command` idiom (readable in v1, recovered from `strings` in
> the compiled v3), config keys and their *active* values from the shipped `printer.cfg`,
> and the union of *possible* keys from the `.so` dump. You can split active values
> (oracles) from name-only keys (unknown defaults), and you've turned one operator comment
> into a complete CS1237 rate/gain decode. Next chapter: the host↔MCU vocabulary — grepping
> the registration idioms to recover the wire commands the firmware speaks (Ch. 8).
