> **ARCHIVED SOURCE NOTES (original flat draft).** Kept because the leveled volumes
> (RE-101 -> RE-PhD; see `CURRICULUM.qmd`) quote these and cite line numbers for provenance.
> This is a snapshot of the *initial* understanding -- some conclusions here were later
> refuted or corrected; the current belief lives in the leveled volumes,
> `deliverables/prtouch_v3.md`, and the `understanding/` ledger. Do not treat conclusions
> here as current.

# Chapter 12 — Validating against live hardware (read-only)

Static RE tells you what the code *should* do. The live printer tells you what it
*actually* does. The runtime device is the highest-authority second source in the
golden rule — and using it caught the CS1237 config-byte bug (Ch. 4) that no amount
of code-reading would have. This chapter is how to extract ground truth from a
running printer **safely**: read-only, no command execution, no flashing.

## The safety contract (write this down before you connect)

The standing authorization for this project was explicit and narrow:

> **Read-only SSH only.** Connect, run `cat`/`grep`/`tail`/`ls`. **No** gcode
> execution, **no** firmware flashing, no mutating commands — each of those needs
> separate, per-step approval.

Encode the contract in your tools, not just your intentions: the helpers below run
*one* command passed as an argument and never write to the printer, and you simply
don't pass mutating commands. (When a calibration *did* need running, the **user**
ran it on the printer themselves and we only read the resulting logs.)

## Credentials: never hard-code them

The printer's login is the documented default for the machine type. It does **not**
go in any checked-in file. The helpers read it from the environment:

```python
host = os.environ.get("K2_HOST", "k2plus")
user = os.environ.get("K2_USER", "root")
pw   = os.environ.get("SSHPASS")          # set in the shell, never in the repo
```

## The dropbear/SFTP gotcha

The K2 Plus runs **dropbear** as its SSH server, and this build has **no SFTP
subsystem**. So `paramiko`'s `SFTPClient` fails with an EOF during negotiation, and
`scp` likewise. The workaround is to pull files by streaming `cat` over a plain exec
channel — `scratch/catfetch.py`:

```python
chan = cli.get_transport().open_session()
chan.exec_command("cat " + remote)        # or a bounded `tail|grep`
while True:
    data = chan.recv(1 << 20)
    if not data: break
    f.write(data)
```

Three read-only helpers, one job each:

| Helper | Job |
|---|---|
| `scratch/ssh_ro.py` | run one read-only command, print stdout/stderr |
| `scratch/catfetch.py` | stream a remote file to local disk via `cat` (no SFTP) |
| `scratch/tailf.py` | live `tail -f`, stop on a marker or timeout |

## Pull-then-grep (don't grep huge logs server-side)

The printer's logs are large (multi-GB rotated `klippy.log*`) and the T113 is a
modest dual-A7. Running `grep` server-side over 2 GB **timed out the SSH channel**.
The reliable pattern is: **transfer the file locally, then grep on the workstation.**
(`catfetch.py` accepts an optional 3rd arg to bound the transfer server-side with a
`tail`/`grep` when you only need the tail — use that when the whole file is too big,
but for analysis, pull and grep locally.) This became a saved rule for the project.

## What we actually confirmed against the hardware

Reading real logs and config off the running printer validated (or corrected) the RE:

- **CS1237 config bytes** `pres_cfg_regs` = 60 / 44 / 56 → **corrected** the
  `_encode_cfg` bit layout (Ch. 4). *The single most valuable bench finding.*
- **`z_compensation` field == `bst_zoft`** (per-probe Z refinement = `bst_pose −
  tri_pose`) — matched 100% of logged probes, closing that unknown.
- **`tri_time == 0`** in the captured runs — confirming a branch the static read
  predicted.
- **MCU mapping** — which UART node owns the load cell (main vs nozzle board).
- **Probe σ (repeatability)** — sanity-checked against expected load-cell noise.
- **fall_comp is print-path only** — the logs showed it gated on chamber temp and
  `start_print_temp` re-capture, *not* firing on a standalone `BED_MESH_CALIBRATE`.
  This confirmed the divergence NOTE in the port (Ch. 11) rather than a bug.
- **Regional meshing — confirmed the feature AND caught a port bug, in one print.**
  A small off-center model was sliced and printed; the log showed the firmware read
  the model box from the gcode (`[MINX,MINY,MAXX,MAXY]=[222.88,135.03,240.38,152.53]`)
  and restricted the mesh to it. But the decisive detail was the *next* logged field:
  `[START_X,START_Y,END_X,END_Y]=[5,3,6,4]` — **grid indices**, not coordinates. That
  revealed Creality doesn't build a fresh grid over the box (which is what my port and
  mainline's `ADAPTIVE=1` do); it **snaps to the enclosing cells of the existing grid**
  and probes that subset. My port was wrong; I corrected it to grid-snap and a self-test
  now reproduces `[5,3,6,4]` and the exact probed coordinates (217.5/260 × 132.5/175).
  *A single observed log field — the index quadruple — overturned an algorithm choice
  that looked reasonable and tested.* (One forced divergence remains: mainline requires
  `PROBE_COUNT ≥ 3`, so the port expands Creality's 2×2 snap to 3×3.)

## Validating a *behavior*, not just a value, needs the right stimulus

The earlier bench items read existing logs. Some behaviors only appear under the right
conditions, and finding that condition is half the work:

- `high_low_temp_leveling` looked inert in standalone calibration (cold *and* hot).
  Only a **real print** — the stimulus that supplies a model region — revealed that
  *regional meshing happens* at all. The discipline: when a flag seems to do nothing,
  you haven't disproven it does *anything* — you've shown the stimulus was wrong.
  Escalate the test (cold → hot → real print) before concluding.
- **But mind the confound — one observation rarely isolates one cause.** That print
  restricted the mesh with `high_low_temp_leveling:True` *and* `regional_prtouch_switch`
  at its default (also True). It's tempting to write "high_low gates regional — proven."
  It isn't: *either* flag could be the driver. To call something a gate you must toggle
  *it specifically* with everything else held fixed — a second print with
  `high_low_temp_leveling:False`, switch still True. **We ran it, and the result
  reversed the conclusion:** the mesh *still* regional-restricted, byte-identically
  (`[5,3,6,4]` again). So `high_low_temp_leveling` is **not** the gate —
  `regional_prtouch_switch` is. The flag I'd twice tentatively called "the enable gate"
  turned out to do *nothing observable* to the mesh in any condition. Observing a
  feature *while* a flag is on is correlation; flipping the flag is the experiment —
  and here the experiment overturned a plausible inference that had survived the
  decomp *and* a careful reading. **Toggle the variable, or you don't know.**
- A caveat that bit here: **your port is not what the printer runs.** The live K2 Plus
  runs Creality's firmware, so the bench validates the *reference behavior* your port
  targets, not the port itself. Validating the port directly needs a mainline flash
  (a separate, approval-gated tier).

## Working with a slow, single-threaded operator (the printer)

Real-hardware validation is slow and serialized: the bed heater is slow, and the
printer accepts **one command at a time** — you can't start a calibration while the
heater is still busy. So the loop was: user kicks off the calibration → we
`tail -f` the log live (`tailf.py`, stopping on a completion marker) → pull the full
log → grep locally → compare to the RE prediction. Patience is part of the method;
don't poll aggressively, watch for the marker.

## Why read-only is enough (and where it stops)

Read-only logs + config validated the *observational* claims: register values,
recorded compensations, gating behavior, which MCU. What read-only **cannot** do is
prove the *re-implementation* runs correctly — that needs flashing the mainline build
and running it, which is a separate, explicitly-approved bench phase
(`deliverables/bench_validation_plan.md` lays out the tiers). Knowing that boundary —
what the safe channel can and can't prove — is itself part of being honest about the
work.

Next: [Chapter 13 — Deep transcription and the limits of static RE](13_deep_transcription_limits.md)
