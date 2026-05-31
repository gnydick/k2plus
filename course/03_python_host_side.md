> **ARCHIVED SOURCE NOTES (original flat draft).** Kept because the leveled volumes
> (RE-101 -> RE-PhD; see `CURRICULUM.qmd`) quote these and cite line numbers for provenance.
> This is a snapshot of the *initial* understanding -- some conclusions here were later
> refuted or corrected; the current belief lives in the leveled volumes,
> `deliverables/prtouch_v3.md`, and the `understanding/` ledger. Do not treat conclusions
> here as current.

# Chapter 3 — Always read the host side first (Python)

The cardinal mistake of a new reverse engineer is to open the disassembler first.
Don't. The compiled binary is the *hardest* source and the *last* you should need.
Start with whatever is already human-readable, and use it to write yourself a map of
what to look for in the hard stuff.

For a Klipper-based printer, the readable layer is the **host Python** in
`klippy/extras/`. Even when the juicy logic is compiled (our `.so`), the *loaders*,
the *config schema*, and often older versions of the same module are plain text.

## What the host side hands you for free

1. **The public surface** — every gcode command and config option, via Klipper's
   registration idioms:
   ```python
   gcode.register_command("BED_MESH_CALIBRATE", self.cmd_BED_MESH_CALIBRATE)
   config.getfloat("speed", 5.0)
   ```
2. **The host↔MCU vocabulary** — the exact command names the firmware on the chip
   responds to. Grep for these four idioms and you have the protocol:
   ```python
   mcu.lookup_command("query_cs1237 oid=%c rest_ticks=%u cfg=%c")
   mcu.add_config_cmd("config_cs1237 oid=%d sclk_pin=%s sdo_pin=%s")
   self.mcu.register_response(self._handle_data, "cs1237_data", self.oid)
   mcu.lookup_query_command(...)
   ```
   Every string in there is a name you will later grep for in the MCU firmware. The
   host side literally tells you what to search for on the chip.

   > The names above (`query_cs1237`, …) are from *our mainline re-implementation*,
   > shown because it's clean readable host code. **Creality's actual** load-cell
   > commands turned out to be `config_prtouch_pres` / `start_prtouch_pres` /
   > `resault_prtouch_pres` — we confirm that from the MCU's own data dictionary in
   > Ch. 4, and Ch. 4 also tells the cautionary tale of mistaking the port's names
   > for the firmware's.
3. **State-machine and algorithm shape** — in readable form, before you have to
   reconstruct it from assembly.

## The "read the old version" trick

Creality shipped **three** generations side by side: `prtouch.py` (v1),
`prtouch_v2.py`, and `prtouch_v3.py`. v1/v2 are **readable Python**. v3's logic is
compiled. The older readable versions are a Rosetta Stone — the command names,
config keys, and overall flow carry forward, so v1's plain Python tells you what
v3's `.so` is probably doing. Always check for an older, less-protected sibling.

## Compare against upstream — the diff *is* the work

Creality's modules are forks of mainline Klipper. So for every Creality module, open
the upstream equivalent (`load_cell.py`, `load_cell_probe.py`,
[github.com/Klipper3d/klipper](https://github.com/Klipper3d/klipper/tree/master/klippy/extras))
and categorize every difference:

- **Kept identical** — ignore, it's upstream behavior.
- **Renamed but functionally identical** — note the rename, move on.
- **Actually changed** — *this is the RE target.*
- **Added with no mainline analog** — also the RE target (e.g. `fall_comp`,
  `AUTO_APAX`, the thermal compensation).

That triage is what turns "30,000 lines of proprietary firmware" into "six specific
behaviors I need to understand." We literally structured the port (`mainline_klipper/`)
as one module per *added/changed* behavior:
`bed_mesh_fall_comp.py`, `load_cell_thermal_comp.py`, `load_cell_outlier_check.py`,
`load_cell_pa_tune.py`, `load_cell_g28_precise.py`, `load_cell_nozzle_clean.py`, …

## Practice: do it, don't just read it

Save your notes as you go to `scratch/<subsystem>_python_notes.md` and the diff to
`scratch/<subsystem>_diff_vs_mainline.md`. Do **not** polish them into the deliverable
yet — at this stage you're collecting search terms and hypotheses, most of which the
binary will later confirm or kill.

Next: [Chapter 4 — The MCU side: the Klipper dictionary and the CS1237 protocol](04_mcu_and_cs1237.md)
