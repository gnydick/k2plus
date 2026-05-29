# RE PhD · Chapter 3 — Reading the Dependent Variable Out of a Noisy Log

> **Objective.** After this chapter you can extract a *clean, comparable* dependent-variable
> series from a multi-GB, interleaved, multi-subsystem device log — and tell the **signal**
> (the probed grid + its compensation) apart from the surrounding **firehose** (RFID/485
> box chatter, heater telemetry, STEP_DATA waveforms). You will learn the mechanical
> discipline: name the exact marker lines that *are* the dependent variable, pull only those
> into an ordered per-run series, and normalize two runs so they diff elementwise — while
> excluding the confounders (nudged abnormal-retry re-probes) that fake "order differs"
> artifacts.

---

## 1. Concept — a log is not experiment output; it is a firehose with a thread in it

Chapter 1 taught you to *rank* sources by authority, and to recognize the moment the
binary stops being the top rung — the moment a question becomes "which path *executes*,"
which only a runtime observation can answer. Chapter 2 (designing the one-variable A/B)
gave you the experiment. This chapter is the unglamorous middle that decides whether your
beautifully-designed experiment produces anything you can actually read: **getting the
dependent variable out of the log.**

Here is the trap that bites every first-timer. You imagine the runtime rung hands you a
tidy table — one row per probe, columns `(x, y, z, compensation)`. It does not. A real
device log is a **continuous firehose**: every subsystem on the machine writes to the same
`klippy.log` at once — the load-cell probe, the 485 bus polling the filament box, the RFID
spool reader, the heater PID loop, the gcode echo, raw ADC waveforms. Your experiment's
signal — the probed grid and its per-point compensation — is a *thin thread* woven through
megabytes of unrelated traffic. The dependent variable is *in there*, but it does not
announce itself; it is one line in fifty.

So the PhD-grade skill is **mechanical extraction**, and it has four moves:

1. **Identify the exact marker lines** that constitute the dependent variable. Not "probe
   stuff" — the specific, greppable string shape that *is* the measurement.
2. **Pull only those lines** into an ordered series, one series per run.
3. **Normalize** so two runs are diffable — convert an ordered list into a keyed map
   `(x,y) → z_compensation`, because order is fragile and position is stable.
4. **Exclude confounders** — the nudged abnormal-retry re-probes that probe *off-grid*
   coordinates and, by inserting an extra list element, shift every downstream index and
   manufacture a phantom "the runs probed in a different order!" finding.

Move 4 is the one that separates a defensible result from an embarrassing retraction. We
will see the *exact* artifact it prevents — a real "order differs at #37" that turned out
to be nothing — later in this chapter.

> **Why this is a PhD chapter and not a shell-scripting tip.** The mechanics are simple
> (`grep`, a dict). The *judgment* is not: deciding which line is the dependent variable,
> recognizing that a nudged re-probe is not a data point but an artifact, and refusing to
> compare two runs by list position when position is unstable. Get the judgment wrong and
> every statistic downstream is computed on garbage — confidently.

---

## 2. What you are actually staring at — the interleaving, verbatim

A one-line description can't convey the problem, so here is the firehose exactly as it
lands in the log. This is `klippy_tail_E.txt` — the locally-pulled tail of the running
K2 Plus during a calibration. I show the **signal lines and the noise lines in the order
the log wrote them**, so you feel the interleaving instead of being told about it.

First, the *signal* — the dependent variable being produced, one probe of the grid.

Source: `scratch/_logs/klippy_tail_E.txt:4-15`

```text
[INFO] 2026-05-28 19:14:06,379 [root] [probe:_handle_homing_move_end:84] [PROBE_PRES_INFO] pres_bst_indx=58 pres_bst_time=-0.004
[INFO] 2026-05-28 19:14:06,382 [root] [gcode:respond_info:453] [PROBE_PRES_INFO]pres_bst_indx=58 pres_bst_time=-0.004
[INFO] 2026-05-28 19:14:06,384 [root] [probe:_handle_homing_move_end:84] [PROBE_STEP_INFO] step_bst_indx=52 step_bst_time=-0.004 tri_pose=0.258 bst_pose=0.278 bst_zoft=0.020 POS=[90.00,132.50,0.2575]
[INFO] 2026-05-28 19:14:06,386 [root] [gcode:respond_info:453] [PROBE_STEP_INFO]step_bst_indx=52 step_bst_time=-0.004 tri_pose=0.258 bst_pose=0.278 bst_zoft=0.020 POS=[90.00,132.50,0.2575]
[INFO] 2026-05-28 19:14:06,388 [root] [gcode:respond_info:453] probe at 90.000,132.500 is z=0.257500 z_compensation=0.020000
[INFO] 2026-05-28 19:14:06,391 [root] [gcode:respond_info:453] probe at 90.000,132.500 is z=0.277500
[INFO] 2026-05-28 19:14:06,393 [root] [gcode:<lambda>:186] probe_z is 0.277500, can_brk is True
[INFO] 2026-05-28 19:14:06,394 [root] [gcode:<lambda>:186] [PRTOUCH_MOVE] Start Move, gcmd=G1 X90.00 Y132.50 Z5.00 F6000.00
[INFO] 2026-05-28 19:14:06,395 [root] [gcode:respond_info:453] [PRTOUCH_MOVE]Start Move, gcmd=G1 X90.00 Y132.50 Z5.00 F6000.00
[INFO] 2026-05-28 19:14:06,397 [root] [gcode:<lambda>:186] [GCODE] G1 X90.00 Y132.50 Z5.00 F6000.00
[INFO] 2026-05-28 19:14:06,399 [root] [gcode:respond_info:453] [GCODE]G1 X90.00 Y132.50 Z5.00 F6000.00
```

Two things to internalize already. (a) **The dependent variable is one line:** `probe at
90.000,132.500 is z=0.257500 z_compensation=0.020000` (L8). Everything around it —
`PROBE_PRES_INFO`, the `STEP_DATA` waveform two lines above the excerpt, the `PRTOUCH_MOVE`
and `GCODE` echoes — is *supporting telemetry*, not the measurement. (b) **Almost every
line is double-logged:** once via `probe:_handle_homing_move_end:84` and again via
`gcode:respond_info:453`. If you grep naively you get each fact *twice*. (We'll deal with
that in §4 — your marker has to be specific enough to dodge the duplicate.)

Now watch what happens *between* probes. The instant that one probe finishes, the firehose
opens. Here is the very next stretch of the same file — and **not one line of it is your
dependent variable**:

Source: `scratch/_logs/klippy_tail_E.txt:16-30` (485/RFID box chatter, ASCII-truncated to
160 cols for the page; the `#msg` byte strings run wider)

```text
[INFO] 2026-05-28 19:14:06,553 [root] [reactor:_check_timers:168] retries = 0, cmd = 0x1 0x3 0x0 0xa2
[ERROR] 2026-05-28 19:14:06,557 [root] [__init__:logging_callback:312] b'buf_len = 0x0'
[WARNING] 2026-05-28 19:14:06,559 [root] [threading:run:910] Serial_485: got {'#msgid': 17, '#msg': b'\xf7\x01\x11\x00\xa2\x01\x00i\x060\x02\x18S3\x11R582D', '#name': '#unknown'}
[INFO] 2026-05-28 19:14:06,561 [root] [reactor:_check_timers:168] cmd[0x1 0x3 0x0 0xa2] get response or timeout
[INFO] 2026-05-28 19:14:06,563 [root] [auto_addr_wrapper:send_package:434] cmd_485_send_data_with_response params: 0xf7 0x1 0x11 0x0 0xa2 0x1 0x0 0x69 0x6 0x30 0x2 0x18 0x53 0x33 0x11 0x52 0x35 0x38 ...
[INFO] 2026-05-28 19:14:06,573 [root] [reactor:_check_timers:168] retries = 0, cmd = 0x2 0x3 0x0 0xa2
[ERROR] 2026-05-28 19:14:06,576 [root] [__init__:logging_callback:312] b'buf_len = 0x0'
[WARNING] 2026-05-28 19:14:06,578 [root] [threading:run:910] Serial_485: got {'#msgid': 17, '#msg': b'\xf7\x02\x11\x00\xa2\x01\x00\xa4U0\x02\x18S3\x10R582\x82', '#name': '#unknown'}
[INFO] 2026-05-28 19:14:06,580 [root] [reactor:_check_timers:168] cmd[0x2 0x3 0x0 0xa2] get response or timeout
[INFO] 2026-05-28 19:14:06,582 [root] [auto_addr_wrapper:send_package:434] cmd_485_send_data_with_response params: 0xf7 0x2 0x11 0x0 0xa2 0x1 0x0 0xa4 0x55 0x30 0x2 0x18 0x53 0x33 0x10 0x52 0x35 0x38 ...
[INFO] 2026-05-28 19:14:06,593 [root] [reactor:_check_timers:168] retries = 0, cmd = 0x3 0x3 0x0 0xa2
[ERROR] 2026-05-28 19:14:06,596 [root] [__init__:logging_callback:312] b'buf_len = 0x0'
[WARNING] 2026-05-28 19:14:06,598 [root] [threading:run:910] Serial_485: got {'#msgid': 17, '#msg': b'\xf7\x03\x11\x00\xa2\x01\x00\x0bt0\x02\x18S3\x10R582\xdd', '#name': '#unknown'}
[INFO] 2026-05-28 19:14:06,600 [root] [reactor:_check_timers:168] cmd[0x3 0x3 0x0 0xa2] get response or timeout
[INFO] 2026-05-28 19:14:06,602 [root] [auto_addr_wrapper:send_package:434] cmd_485_send_data_with_response params: 0xf7 0x3 0x11 0x0 0xa2 0x1 0x0 0xb 0x74 0x30 0x2 0x18 0x53 0x33 0x10 0x52 0x35 0x38 ...
```

That is the **485 bus** polling four addresses (`0x1`–`0x4`) on the filament box, each poll
costing a `retries`, a `buf_len`, a `Serial_485: got {...}`, a `cmd[...] get response`, and
a `cmd_485_send_data_with_response params:` line — *five lines per address per poll*, and it
polls continuously. It does not stop while the probe runs; it is a different thread on a
different bus. And it gets worse — the box also dumps its **entire RFID inventory as a JSON
blob** on one line. Here is that single line (one log line; it is enormous):

Source: `scratch/_logs/klippy_tail_E.txt:56` (one line; abridged with `…` where noted —
the real line carries all four trays `T1`–`T4`)

```text
[INFO] 2026-05-28 19:14:06,738 [root] [reactor:invoke:53] part: base_data, enable: None, tnn_map: None, last_cmd: None, data: {'remain_material': {'color': '072a530', 'type': '000001'}, 'base_data': {'T1': {'vender': ['-1', '-1', '-1', 'unknown'], 'remain_len': ['100', '100', '100', '100'], 'color_value': ['000a3ff', '026eeee', '026eeee', '0ffffff'], 'material_type': ['0P1003', '0P1003', '0P1003', '0P1001'], …}, 'T2': { … }, 'T3': { … }, 'T4': { … }}, 'enable': 1}
```

**This is the reality.** Between two `probe at … z_compensation=…` lines — which are ~3
seconds apart in wall time — the log writes dozens of 485 polls, a `buf_len` error per
poll, two full RFID JSON dumps, and (just above the §`klippy_tail_E.txt:4` excerpt) a
**64-element `STEP_DATA` ADC waveform** logged *twice*. The dependent variable is roughly
**one line in fifty.** Reading it by eye is hopeless; you must extract mechanically.

The landmarks that matter — the ones you will grep for, and the ones you will *avoid* —
are:

1. **`probe at X,Y is z=… z_compensation=…`** — *this is the dependent variable.* The
   per-probe marker. Note the **two-form** trap: the line repeats *without*
   `z_compensation=` one entry later (`klippy_tail_E.txt:9`, `probe at 90.000,132.500 is
   z=0.277500`). The first form (with `z_compensation`) is the refined point; the second
   (raw) is the un-compensated `bst_pose`. Your grep must demand `z_compensation=` or you'll
   capture both and double your series.
2. **`[PROBE_STEP_INFO] … tri_pose=… bst_pose=… bst_zoft=… POS=[…]`** — the *raw material*
   behind the dependent variable, all on one line (`klippy_tail_E.txt:6`). This is where the
   `zcomp` thread lives in full: `tri_pose=0.258 bst_pose=0.278 bst_zoft=0.020`. The arithmetic
   `bst_zoft = bst_pose − tri_pose = 0.278 − 0.258 = 0.020` is *right there*, and it equals
   the `z_compensation=0.020000` reported on L8 — the per-probe identity the bench confirmed
   169/169 (established in full in Ch. 10). Keep this marker when you want to *audit* the
   compensation; drop it when you only want the series.
3. **`[GCODE_FILE] … [MINX..MAXY] … [START_X,START_Y,END_X,END_Y] … RE_CNT … PB_CNT`** —
   the *regional summary* marker, the **second** dependent-variable family. It appears once
   per regional (print-time) cal and reports the model bounding box and the grid indices the
   firmware snapped to. We meet it in §5.
4. **`Serial_485:`, `cmd_485_send_data_with_response`, `GET_BOX_STATE`, `GET_REMAIN_LEN`,
   `remain_material`, `[STEP_DATA]`** — the firehose. These are the lines you must *not* let
   into your series. Naming them explicitly is half the discipline: an exclude-list is as
   important as an include-pattern.

---

## 3. The extraction discipline, step zero — get the log onto your workstation first

Before you can grep the thread out, you have to *have* the log — and the way you get it is
itself a methodological constraint, not a footnote. The captures in this chapter
(`highlow_runA_true.txt`, `klippy_tail_E.txt`, …) exist because of one rule, stated in
the bench-validation source note:

Source: `course/12_bench_validation.md:57-64`

```text
The printer's logs are large (multi-GB rotated `klippy.log*`) and the T113 is a
modest dual-A7. Running `grep` server-side over 2 GB **timed out the SSH channel**.
The reliable pattern is: **transfer the file locally, then grep on the workstation.**
(`catfetch.py` accepts an optional 3rd arg to bound the transfer server-side with a
`tail`/`grep` when you only need the tail — use that when the whole file is too big,
but for analysis, pull and grep locally.) This became a saved rule for the project.
```

The directory listing makes the *why* concrete — these are the files behind every excerpt
above:

```text
$ ls -la scratch/_logs/
-rw-r--r-- … 163612 May 28 18:42 highlow_runA_true.txt
-rw-r--r-- …  10507 May 28 18:59 highlow_runB_false.txt
-rw-r--r-- …  10258 May 28 19:18 highlow_runC_false_hot.txt
-rw-r--r-- …  10389 May 28 19:32 highlow_runD_true_hot.txt
-rw-r--r-- … 911033 May 28 20:39 highlow_runF_false_print.txt
-rw-r--r-- … 247186377 May 28 15:39 klippy.log
-rw-r--r-- … 371054759 May 28 13:56 klippy.log.2026-05-23
-rw-r--r-- … 378313724 May 28 13:58 klippy.log.2026-05-24
-rw-r--r-- …  20000000 May 28 20:17 klippy_tail_E.txt
```

The active `klippy.log` is **247 MB**; the rotated dailies are **~370 MB each**. That is
the firehose at rest. The `klippy_tail_*.txt` files are exactly **20 MB** — a bounded tail.
The `highlow_run*.txt` files are *already* a thin slice (10–900 KB) because they were pulled
with a server-side filter. The puller that does this is `scratch/catfetch.py`, and the
reason it streams `cat` over a plain exec channel rather than `scp`/SFTP is the dropbear
gotcha from the bench-validation source note — here is its core:

Source: `scratch/catfetch.py:18-40`

```python
cli = paramiko.SSHClient()
cli.set_missing_host_key_policy(paramiko.AutoAddPolicy())
cli.connect(host, username=user, password=pw, timeout=15,
            look_for_keys=False, allow_agent=False)
chan = cli.get_transport().open_session()
chan.settimeout(120)          # per-recv; cat streams steadily so this is safe
chan.exec_command(remote_cmd)

n = 0; t0 = time.time(); last = 0
with open(local, "wb") as f:
    while True:
        try:
            data = chan.recv(1 << 20)
        except Exception as e:
            print("recv stopped:", e, flush=True); break
        if not data:
            break
        f.write(data); n += len(data)
        if n - last >= 25_000_000:
            last = n
            print("  %d MB (%.0f KB/s)" % (n // 1_000_000,
                  n / 1024.0 / max(0.001, time.time() - t0)), flush=True)
```

The header documents the third-argument escape hatch that lets you bound the transfer
*server-side* when the whole file is too big — but only with a `tail`, never a `grep`:

Source: `scratch/catfetch.py:6-8`

```python
#   usage: catfetch.py <remote_path> <local_path> [remote_filter_cmd]
# If a 3rd arg is given it is used as the remote command (e.g. a tail|grep)
# instead of a bare `cat`, so the transfer can be bounded server-side.
```

**The discipline in one sentence:** bound the *transfer* server-side with a `tail` (cheap —
the A7 just copies bytes), then do the *analysis* grep locally (where you can run it a
hundred times without timing out the channel). Never run your selection grep against the
247 MB file over the wire. The `_E` suffix on `klippy_tail_E.txt` exists because this is the
*fifth* tail pulled the same way — patience and re-pulls are part of the method.

---

## 4. Worked example — pull the per-probe series into a clean, ordered list

Now the extraction. The dependent variable is the marker named in §2.1. Pull *only* it,
locally, with a pattern specific enough to dodge the duplicate-without-`z_compensation`
line. The exact local grep:

```text
$ grep -nE "probe at [0-9].* z=.* z_compensation=" scratch/_logs/highlow_runA_true.txt | head -9
```

and its verbatim output — this is a **clean per-probe `z_compensation` series**, the dependent
variable with the entire firehose stripped away:

Source: `scratch/_logs/highlow_runA_true.txt:2-10` (the matching lines; line 1 of the file
is the *tail* of a huge `_handle_query` config dump — the first real probe is line 2)

```text
2:[INFO] 2026-05-28 18:31:21,480 [root] [gcode:respond_info:453] probe at 175.000,175.000 is z=0.172000 z_compensation=0.020000
3:[INFO] 2026-05-28 18:31:24,437 [root] [gcode:respond_info:453] probe at 175.000,217.500 is z=0.169500 z_compensation=0.020000
4:[INFO] 2026-05-28 18:31:27,413 [root] [gcode:respond_info:453] probe at 217.500,217.500 is z=0.132000 z_compensation=0.015000
5:[INFO] 2026-05-28 18:31:30,353 [root] [gcode:respond_info:453] probe at 217.500,175.000 is z=0.149500 z_compensation=0.020000
6:[INFO] 2026-05-28 18:31:33,360 [root] [gcode:respond_info:453] probe at 217.500,132.500 is z=0.102000 z_compensation=0.018000
7:[INFO] 2026-05-28 18:31:36,336 [root] [gcode:respond_info:453] probe at 175.000,132.500 is z=0.162000 z_compensation=0.015000
8:[INFO] 2026-05-28 18:31:39,219 [root] [gcode:respond_info:453] probe at 132.500,132.500 is z=0.162000 z_compensation=0.018000
9:[INFO] 2026-05-28 18:31:42,136 [root] [gcode:respond_info:453] probe at 132.500,175.000 is z=0.184500 z_compensation=0.020000
10:[INFO] 2026-05-28 18:31:44,990 [root] [gcode:respond_info:453] probe at 132.500,217.500 is z=0.159500 z_compensation=0.017000
```

Walk the landmarks of the *pattern itself*, because each clause is doing real work:

- **`probe at [0-9]`** — anchors to a probe line that *starts with a coordinate*. This is
  what excludes the regional `[GCODE_FILE]` marker (which also contains the word "probe"
  nearby in some firmware) and any prose.
- **`z=.* z_compensation=`** — demands *both* fields on the line. This is the clause that
  kills the duplicate. Recall `klippy_tail_E.txt:9`: `probe at 90.000,132.500 is z=0.277500`
  — same coordinate, but **no `z_compensation=`** (it's the raw `bst_pose`). Without the
  trailing clause your series would contain every point *twice*, once refined and once raw,
  and your "169 probes" would balloon to ~338. The clause is not cosmetic; it is the
  difference between the right N and double it.
- **The coordinates are the spiral.** Read the X,Y column: `175,175 → 175,217.5 →
  217.5,217.5 → 217.5,175 → 217.5,132.5 → 175,132.5 → 132.5,132.5 → …`. That is a
  **center-out spiral** — the firmware's probe order. The order *is* data (we compare it
  between runs in §6), but it is also *fragile* data, which §5 exploits as the confound.

What you now have is the dependent variable as an ordered list of `((x,y), z_compensation)`
tuples, per run, with the firehose gone. For `highlow_runA_true.txt` that list is 81 long
(the full 9×9 grid) — the project records it: "Probe grid IDENTICAL (81 points, same
coords); probe ORDER identical (center-out spiral)" (`workflow_findings_2026-05-28.md:376`).

> **Why grep and not a parser?** Because the marker is a stable, unique string the firmware
> emits deliberately for human consumption (`gcode:respond_info`). A regex over the marker is
> *more* robust than parsing the log's structure, because the structure (which subsystems
> interleave, in what order) changes run to run while the marker does not. Match the thing
> the firmware *meant* to be read.

---

## 5. The confound — nudged abnormal-retry re-probes, and the second marker family

Here is where ground-truth extraction earns its PhD. The clean spiral above came from a
*cold standalone* cal, where every probe lands on a grid node. But the moment you run a
**print** (the stimulus that triggers regional meshing, Ch. 1 §5), two things appear in the
log that will wreck a naive comparison.

**First: the second dependent-variable marker family — the regional summary.** A print
restricts the mesh to the model's footprint, and the firmware logs *what region it chose* on
a single line:

Source: `scratch/_logs/highlow_runF_false_print.txt:16-17` (logged twice, as always — the
`<lambda>` form and the `respond_info` form)

```text
[INFO] 2026-05-28 20:35:41,435 [root] [gcode:<lambda>:186] [GCODE_FILE] [MINX, MINY, MAXX, MAXY] = [222.88, 135.03, 240.38, 152.53], [START_X, START_Y, END_X, END_Y] = [5, 3, 6, 4], RE_CNT=4, PB_CNT=3
[INFO] 2026-05-28 20:35:41,437 [root] [gcode:respond_info:453] [GCODE_FILE][MINX, MINY, MAXX, MAXY] = [222.88, 135.03, 240.38, 152.53], [START_X, START_Y, END_X, END_Y] = [5, 3, 6, 4], RE_CNT=4, PB_CNT=3
```

This one line is the *entire* dependent variable for the "does regional meshing fire"
question. `[MINX..MAXY]` is the model bounding box read from the sliced gcode; **`[START_X,
START_Y, END_X, END_Y] = [5, 3, 6, 4]` is grid indices, not coordinates** — the cells the
firmware snapped to. That index quadruple `[5,3,6,4]` is the single field that overturned a
port algorithm choice (Ch. 8: Creality grid-*snaps* rather than building a fresh adaptive
grid) and that came out *byte-identical* whether `high_low_temp_leveling` was True or False —
the refutation in Ch. 1 §6 / Ch. 7. **Extract this marker the same way:** `grep -nE
"\[GCODE_FILE\].*\[START_X"` — one line per cal, no firehose.

> **UPDATE (2026-05-29):** `high_low_temp_leveling`'s role was later **RESOLVED** by a
> line-by-line read of both arms of `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`) — and the
> answer reaches *straight back into this chapter's discipline*. The flag is a
> **probe-traversal-ORDER toggle**: it picks the serpentine raster orientation (false →
> Y-major; true *and* `heater_bed.target_temp < 80` → X-major, axes transposed; a hot bed
> falls back to the identical false-arm code at `LAB_000e29a8`). It does **not** gate
> leveling and does **not** change which points are probed. That is exactly why the
> `[5,3,6,4]` quadruple above is byte-identical across the flag, and why the §6 keyed-map
> diff found nothing: **a serpentine and its transpose enumerate the same (x,y) set**, so
> the grid, the regional snap, and the `(x,y) → z_compensation` map are all invariant to the
> flag — the only thing it moves is the *order* probes are visited. Note the irony this
> chapter must own: the normalization in §6 is *built* to throw order away (key by stable
> position, not list index — §1 move 3), which is precisely what makes it structurally blind
> to the one thing the flag changes. The honest `UNDETERMINED` we cite below was correct *for
> the channels exhausted at the time* (three bench tests + a partial static read); it was
> never "unknowable," only "not yet read this way" — an honest endpoint is **provisional with
> respect to method**, and the resolution matched *neither* refuted story (two-temp mesh nor
> regional gate), vindicating the refusal to guess. Full mechanism + the "endpoint reopens"
> lesson: PhD Ch. 12 §7a; also deliverable `prtouch_v3.md` §10 item 7.

**Second, and the real trap: the nudged re-probe.** When a probe reading looks abnormal,
the firmware re-probes at a *slightly offset* coordinate. Watch it happen in the same print
log, immediately after the grid probe at `217.500,132.500`:

Source: `scratch/_logs/highlow_runF_false_print.txt` — the matching `probe at … z_compensation=`
lines (local grep, abridged to the relevant window)

```text
[INFO] 2026-05-28 20:35:44,669 … probe at 260.000,132.500 is z=-0.070250 z_compensation=0.017000
[INFO] 2026-05-28 20:35:47,596 … probe at 217.500,132.500 is z=-0.107750 z_compensation=0.037000
[INFO] 2026-05-28 20:35:48,855 … probe at 217.250,132.750 is z=-0.110250 z_compensation=0.027000
[INFO] 2026-05-28 20:35:51,788 … probe at 217.500,175.000 is z=-0.042750 z_compensation=0.010000
[INFO] 2026-05-28 20:35:54,656 … probe at 260.000,175.000 is z=-0.030250 z_compensation=0.035000
[INFO] 2026-05-28 20:35:55,915 … probe at 259.750,175.250 is z=-0.030250 z_compensation=0.015000
```

Look at the off-grid pairs. `217.500,132.500` (a grid node) is followed at the next
timestamp by `217.250,132.750` — **a quarter-millimetre nudge** in both axes. And
`260.000,175.000` is followed by `259.750,175.250`. These are not grid points; they are
`probe_abnormal_retry` rechecks — the firmware nudging off the suspect cell to confirm the
reading. The project documents the population precisely:

Source: `deliverables/bench_validation_plan.md:95-98`

```text
- **outlier/abnormal-retry behavior**: 169 probe events over 88 positions — 81 grid
  points double-tapped, +7 extra probes at nudged offsets (e.g. 217.25,302.75 vs
  217.5,302.5) = `probe_abnormal_retry` rechecks; none needed >2 retries. Consistent
  with the 5-row policy-matrix nudge in `load_cell_outlier_check`.
```

So **169 probe events** decompose as: 81 grid points each tapped twice (= 162) plus **7
nudged re-probes** at off-grid offsets. If you treat the raw 169-long list as your
dependent-variable series and compare it position-by-position to another run, the 7 nudges —
which occur at *different* grid points run to run, because which point looks "abnormal" is
noise-dependent — will **shift every downstream index** and make the two lists disagree from
the first nudge onward. You will report "the runs probed in a different order!" and it will
be false.

This is not hypothetical. It is exactly the artifact the project caught and discarded:

Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:396-398`

```text
- Probe **grid set IDENTICAL**; probe **ORDER IDENTICAL** (C vs D) — same as the cold
  pair. (An apparent "order differs at #37" was an artifact of nudged re-probes shifting
  list indices; pure-grid order is identical.)
```

"An apparent 'order differs at #37'" — a real, alarming-looking finding — **dissolved** the
moment the nudged re-probes were excluded. The fix is mechanical and is the heart of move 4:
**filter the series down to pure-grid coordinates before comparing.** Concretely, keep only
probes whose `(x,y)` lie on the known grid spacing (the K2 Plus uses 42.5 mm steps: 5, 47.5,
90, 132.5, 175, 217.5, 260, …); drop any coordinate with a fractional offset like `.25`/`.75`
that isn't a grid node. After that filter, run C and run D agree on order to the point.

---

## 6. Worked example — normalize two runs so they diff elementwise

You now have, per run, a clean ordered list of grid probes (firehose gone, nudges excluded).
The last move is **normalization**: convert each ordered list into a **keyed map** `(x,y) →
z_compensation`. Order is fragile (a single nudge re-orders it); position is stable (the
probe at `175.000,175.000` is the same physical cell in every run). Keying by `(x,y)` lets
you diff two runs *elementwise* on the only axis that's invariant.

In Python, over the grep output of §4:

```python
import re
PAT = re.compile(r"probe at ([\d.]+),([\d.]+) is z=[-\d.]+ z_compensation=([\d.]+)")
GRID = {5.0, 47.5, 90.0, 132.5, 175.0, 217.5, 260.0, 302.5, 345.0}  # 42.5 mm steps

def series(path):
    m = {}
    for line in open(path):
        g = PAT.search(line)
        if not g:
            continue
        x, y, zc = float(g[1]), float(g[2]), float(g[3])
        if x not in GRID or y not in GRID:   # MOVE 4: drop nudged re-probes
            continue
        m[(x, y)] = zc                        # last value wins (double-tap → final)
    return m

A, F = series("highlow_runA_true.txt"), series("highlow_runF_false_print.txt")
common = A.keys() & F.keys()
for k in sorted(common):
    print(k, A[k], F[k], round(F[k] - A[k], 4))
```

The `(x,y) → z_compensation` map *is* the comparable dependent variable. Diffing two maps on
their shared keys is the elementwise comparison the whole pipeline was built to enable, and
it is what produced the project's verdicts — for the cold A/B:

Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:376-378`

```text
- Probe grid IDENTICAL (81 points, same coords); probe ORDER identical (center-out spiral).
- `z_compensation` statistically identical: mean 0.01863 (True) vs 0.01817 (False) =
  Δ0.46 µm; per-point direction balanced (B>A at 29, A>B at 32 pts) → run-to-run noise.
```

That `Δ0.46 µm` mean and the balanced per-point direction (29 vs 32) are only computable
*after* the map is built — they are statistics over the values of two aligned maps. And the
verdict they support is the honest one: a sub-micron mean shift with no spatial structure is
**run-to-run noise, not a signal**. Note what made that callable: the series were the same 81
keys (so `common` is the full grid), and the nudges were excluded (so no phantom "order
differs" muddied the picture). The normalization is what let the experiment of Ch. 1/Ch. 2
*conclude*.

---

## 7. The funnel, drawn

```{mermaid}
flowchart TB
    RAW["RAW INTERLEAVED LOG (klippy.log, 247 MB live / ~370 MB/day rotated)<br/>probe-at lines · PROBE_STEP_INFO · STEP_DATA waveforms ·<br/>Serial_485 polls · GET_BOX_STATE · GET_REMAIN_LEN · RFID JSON (T1..T4)"]
    PULL["catfetch.py: bound TRANSFER server-side with tail (A7-cheap),<br/>then grep LOCALLY (never grep the 247 MB firehose over the wire)"]

    subgraph SELECT["MARKER SELECTION (grep the deliberate human-readable markers)"]
      direction TB
      M1["per-probe DV: 'probe at X,Y is z=.. z_compensation=..'<br/>(demand z_compensation= → dodge the raw-bst_pose duplicate)"]
      M2["regional DV: '[GCODE_FILE]..[MINX..MAXY]..[START_X,START_Y,END_X,END_Y]'<br/>e.g. [5,3,6,4] = grid INDICES, not coords"]
      AUDIT["audit material: PROBE_STEP_INFO tri_pose/bst_pose/bst_zoft<br/>(bst_zoft = bst_pose − tri_pose = z_compensation)"]
    end

    DROP["FIREHOSE — excluded by name:<br/>Serial_485 · cmd_485_send_data_with_response · GET_BOX_STATE ·<br/>GET_REMAIN_LEN · remain_material/RFID JSON · [STEP_DATA]"]

    CONF["CONFOUND — nudged abnormal-retry re-probes:<br/>off-grid coords (217.25,132.75 vs 217.5,132.5; 259.75,175.25 vs 260,175)<br/>7 of 169 events → shift list indices → fake 'order differs at #37'"]

    SERIES["per-run ORDERED series of ((x,y), z_compensation)<br/>(center-out spiral; 81 grid pts cold)"]
    NORM["NORMALIZE: drop non-grid coords (42.5 mm steps),<br/>key by (x,y) → z_compensation map (last-tap wins)"]
    DIFF["DIFF two maps elementwise on shared (x,y) keys<br/>⇒ Δmean 0.46 µm, dir balanced 29/32 ⇒ run-to-run noise"]

    RAW --> PULL --> SELECT
    SELECT --> M1
    SELECT --> M2
    SELECT --> AUDIT
    RAW -. "ignore" .-> DROP
    M1 --> SERIES
    SERIES -. "EXCLUDE before comparing" .-> CONF
    SERIES --> NORM --> DIFF
    M2 ==> DIFF
```

The trunk (RAW → PULL → SELECT → SERIES → NORM → DIFF) is the dependent variable being
distilled. The two dotted side-branches are the disciplines that keep it clean: the firehose
is *ignored by name* (an explicit exclude-list), and the nudged re-probes are *excluded
before comparing* — the side-branch that, if skipped, manufactures the phantom "order
differs at #37."

---

## 8. Recreate-anywhere recipe

The K2 Plus markers are specific; the extraction discipline is universal. For any
experiment whose output is buried in a device/service/application log:

1. **Get the log to where you can iterate.** If the device is resource-constrained or the
   channel is fragile, bound the *transfer* on the device (a `tail`/byte-range), then do all
   *analysis* on your workstation. Never run your selection pass over the full firehose on a
   constrained box (it times out; here, server-side `grep` over 2 GB killed the SSH channel).
2. **Name the dependent-variable marker exactly.** Find the *specific* line the
   target emits *deliberately* for the measurement — not "the probe stuff." Make the pattern
   demand every field that distinguishes it (here: require `z_compensation=` to dodge the
   raw-value duplicate). Prefer the human-readable marker over structural parsing: the marker
   is stable across runs; the interleaving is not.
3. **Enumerate the firehose by name and exclude it.** RFID/485 here; for you it might be
   heartbeat pings, GC logs, request traces, telemetry. Writing the exclude-list down is half
   the work — it forces you to confirm every retained line is the DV.
4. **Pull one ordered series per run.** Keep timestamps if order matters (it often does).
5. **Identify and exclude experiment-internal confounders.** The killer class is anything
   that *inserts or removes elements* run-to-run and thereby shifts indices: retries,
   re-probes, dropped/duplicated events, adaptive sampling. If your runs disagree "from
   element K onward," suspect an inserted element before you suspect a real reorder.
6. **Normalize to a key that is invariant across runs.** Convert the ordered list to a map
   keyed by the *stable* identity (here: physical `(x,y)` position), not by list index. Now
   two runs diff elementwise on shared keys.
7. **Only then compute statistics**, and judge magnitude against noise (sub-micron mean with
   no spatial structure = noise, not signal).

**What changes off-target.** The *marker* changes with the target (a syscall in an `strace`,
a request-id in an access log, a frame field in a packet capture, a metric name in a
Prometheus dump). The *firehose* changes (other tenants, other threads, other subsystems).
The *confounder class* changes (TCP retransmits, GC pauses, dropped frames, autoscaling
events) — but the failure mode is always the same: an inserted/removed element shifts
indices and fakes a "they differ" result. The invariant move is step 6: **key by something
stable, never by position.**

---

## 9. Pitfalls

- **Grepping the firehose server-side.** Symptom: the SSH channel times out, or your `grep`
  runs for minutes on the device and returns nothing. Fix: pull locally (the bench-validation
  source note's transfer rule); bound the *transfer* with `tail`, do the *selection* on the
  workstation.
- **Capturing the duplicate.** Symptom: your probe count is exactly double the grid you
  expect (~338 instead of ~169, or ~162 instead of 81). Cause: the firmware logs the
  compensated line *and* a raw line (`probe at … is z=…` with no `z_compensation=`), and your
  pattern matched both. Fix: demand the distinguishing field (`z_compensation=`) in the
  pattern.
- **Comparing by list index across runs.** Symptom: "order differs at #N" — the runs agree
  up to element N then diverge wholesale. This is the project's real "order differs at #37."
  Cause: a nudged re-probe (or any inserted event) at a noise-dependent position shifts every
  later index. Fix: exclude the confounder (drop non-grid coords), then key by stable
  identity, not position. Never conclude "different order" from index misalignment alone.
- **Treating a nudged re-probe as a data point.** Symptom: your grid has 88 "positions" where
  you expected 81, with seven oddities at `.25`/`.75` offsets. Cause: `probe_abnormal_retry`
  rechecks are *off-grid by design*. Fix: they are diagnostics, not measurements — exclude
  them from the dependent-variable series (keep them only if *retry behavior* is your DV).
- **Forgetting the second marker family.** Symptom: you extract a flawless per-probe series
  and still can't answer "did regional meshing fire?" Cause: that answer lives in a
  *different* marker — the one-line `[GCODE_FILE]…[START_X,START_Y,END_X,END_Y]` summary, not
  in the per-probe lines. Fix: enumerate *all* DV marker families up front; here there are
  two (per-probe and regional summary).
- **Mistaking a sub-micron mean shift for signal.** Symptom: "True vs False differ by 0.46
  µm — the flag does something!" Cause: that magnitude is below probe repeatability and shows
  no spatial structure (direction balanced 29/32). Fix: compare the effect to the noise floor
  *and* check for spatial clustering before calling it a signal — a uniform tiny shift with
  no structure is run-to-run noise (Ch. 1's UNDETERMINED, not a finding — and see the §5
  UPDATE: that endpoint was later RESOLVED to a probe-*order* toggle, which a keyed-map diff
  is structurally blind to, so the sub-micron-shift verdict here stands either way).

---

## 10. Exercise

You have the real captures: `scratch/_logs/highlow_runA_true.txt`,
`highlow_runC_false_hot.txt`, `highlow_runD_true_hot.txt`,
`highlow_runF_false_print.txt`, and `klippy_tail_E.txt`.

1. **Build the per-probe series.** Run `grep -nE "probe at [0-9].* z=.* z_compensation="` on
   `highlow_runA_true.txt`. Confirm the first nine probes trace the center-out spiral
   `175,175 → 175,217.5 → 217.5,217.5 → …` (matches `highlow_runA_true.txt:2-10`). Now drop
   the `z_compensation=` clause from the pattern, re-run, and count: how many *more* lines
   match, and which marker (`klippy_tail_E.txt:9`-style raw `bst_pose`) did they add? Explain
   why the clause is load-bearing.
2. **Reproduce the confound.** In `highlow_runF_false_print.txt`, find the two nudged
   re-probe pairs shown in §5 (`217.500,132.500`→`217.250,132.750` and
   `260.000,175.000`→`259.750,175.250`). Then take the C/D hot pair, compare their probe
   coordinate lists **by index without filtering**, and locate the first index where they
   disagree. Now exclude all non-grid coordinates (any `(x,y)` not on the 42.5 mm grid) and
   re-compare. Does the disagreement survive? Relate your answer to
   `workflow_findings_2026-05-28.md:396-398`.
3. **Extract the regional marker.** Grep the second DV family
   (`\[GCODE_FILE\].*\[START_X`) from `highlow_runF_false_print.txt`. Read off `[MINX..MAXY]`
   and `[START_X,START_Y,END_X,END_Y]`. Argue, from the values alone, why `[5,3,6,4]` must be
   grid *indices* and not millimetre coordinates (hint: compare the magnitudes to the
   `[MINX..MAXY]` box).
4. **Normalize and diff.** Build `(x,y) → z_compensation` maps for two runs of your choice,
   restricted to the 81-point grid, and compute the mean Δ and the per-point direction split
   (how many points each run is higher). Compare your numbers to the project's cold-pair
   result (mean 0.01863 vs 0.01817, dir 29/32; `workflow_findings_2026-05-28.md:377-378`).
   State whether your Δ is above or below the probe noise floor, and therefore whether it is a
   signal — connecting back to Ch. 1's `UNDETERMINED` endpoint. (That endpoint was later
   RESOLVED — the flag toggles probe *order*, not the grid — but the resolution does not
   change your numeric answer here: a keyed-map diff cannot see order, so the noise verdict
   holds. See the §5 UPDATE and PhD Ch. 12 §7a.)

> **Checkpoint:** you can take a multi-GB interleaved device log, pull *only* the
> dependent-variable markers into an ordered per-run series, recognize and exclude the
> inserted-element confounders that fake "order differs," and normalize to a stable-keyed map
> so two runs diff elementwise. That clean, comparable series is the raw input the next
> chapter feeds to a designed comparison — turning "we ran an A/B" into "here is the
> dependent variable, and here is what it does (and doesn't) show."
