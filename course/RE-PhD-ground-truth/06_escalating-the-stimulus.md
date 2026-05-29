# RE PhD · Chapter 6 — Escalating the Stimulus: Cold, Hot, and the Confound That Bites

> **Objective.** After this chapter you can (a) recognize that a null result never
> disproves a flag — it only disproves *the stimulus you used*; (b) escalate a stimulus
> **systematically** — cold standalone → hot standalone → real workload — naming, before
> each rung, the new gating condition that rung could expose; and (c) separate a real
> effect from a confound with the single most reliable tell available to a bench
> experimenter: **does the difference CLUSTER spatially, or is it UNIFORM?** A real
> region/feature effect clusters; a confound like a 10 °C bed-temperature delta produces a
> uniform shift with no spatial pattern. You'll watch the heated A/B
> (`high_low_temp_leveling`, Runs C and D) walk straight into that confound and get read
> correctly anyway.

---

## 1. Concept — a null result indicts your stimulus, not the flag

Chapter 5 bounded `high_low_temp_leveling` to a single-pass region-mode flag and named the
one experiment that would close the residual; Chapter 2 then *ran* the cold half of that
experiment — a standalone A/B that showed the flag made **no observable difference** to the
mesh (the decompiler having already *settled* that a branch keyed on the flag exists, Claim S,
Ch. 1). The naive reading of that cold null is "the flag does nothing." That reading is a
category error, and it is the most common way a bench experimenter fools themselves.

> When a flag looks inert, you have not shown it does nothing. You have shown that *the
> stimulus you applied did not satisfy the gating condition the branch needs.*

A branch in `cmd_BED_MESH_CALIBRATE` fires only when its guard is true. A cold standalone
calibrate supplies *one particular set of runtime inputs* — bed cold, chamber at ambient,
no sliced model, sibling region flags in whatever state the standalone path leaves them.
If the branch's guard depends on **any** input your stimulus didn't move — a hot bed, a
heated chamber, a model bounding box, a sibling switch — then a null result is exactly what
you'd expect *whether the flag is dead or merely dormant.* The null cannot distinguish the
two. You haven't measured the flag; you've measured your stimulus's reach.

The discipline that follows is a **stimulus ladder**. You don't conclude "inert" from one
rung; you climb, and at each rung you state *in advance* the new gating condition that rung
unlocks:

- **Cold standalone** — the cheapest, most controlled stimulus. Tests the branch under
  ambient temperature and no workload. If null, the guard may need *heat* or a *workload*.
- **Hot standalone** — bed (and ideally chamber) at print temperature. Unlocks any guard of
  the form "if temperature exceeds X." If still null, the guard may need a *workload*.
- **Real workload** — an actual print: supplies a sliced model's region, the print-time
  state machine, sibling flags in their print-time values. Unlocks workload-gated guards
  (a model region, a print-start temperature baseline).

Each rung up costs more and controls *less* — and that is the catch. **Escalation
introduces confounds.** A cold A/B changed exactly one variable (the flag). A hot A/B
changes the flag *and* whatever bed temperature you happened to reach on each run. A print
A/B changes the flag *and* the whole print-time apparatus. The higher you climb, the more
you must work to attribute an observed difference to the flag rather than to the thing you
disturbed to climb.

So the second discipline of this chapter is the **tell that separates signal from
confound**, and it is geometric:

> A real *region* or *feature* effect CLUSTERS spatially. A *temperature* confound
> produces a UNIFORM shift with no spatial pattern.

If `high_low_temp_leveling` truly selected a Y-band or scaled a region (the decomp branch
manipulates `start_y`/`end_y` and a modulo — Chapter 1, §3), the True−False difference
would be *localized*: large inside the affected band, near-zero outside it, with a visible
boundary. If instead the difference is a few microns spread evenly across all 81 points
with no boundary and a roughly balanced up/down split, that's the signature of a global
scalar nuisance — here, a 10 °C bed delta plus probe noise — not a region selection. The
**shape of the difference in space** is the discriminator. This chapter is that tell,
applied to a real heated A/B.

---

## 2. The escalation rationale, written down before the runs

The honest way to escalate is to record *why* you're escalating and *what the next rung
could reveal* — before you run it, so the conclusion can't drift to fit the data. The
project did exactly this. After the cold A/B came back null, the findings doc named the
two candidate gating conditions the cold stimulus could not satisfy:

Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:383-389`

```text
Conclusion: the decomp branch (start_y/end_y + modulo, py 1857) is **gated on a
condition not met by a cold standalone cal** — most likely bed/chamber at *print* temp
and/or `regional_prtouch_switch` enabled (commented out in this config). For normal cold
meshing the flag does nothing. **Port consequence:** `high_low_temp_leveling.py` (already
refuted as two-temp) can be dropped/left-disabled with zero behavioral loss in the common
case. Remaining open (low priority): a *heated* A/B (bed ~60 °C) and/or `regional`-enabled
A/B to find the condition under which the branch actually diverges.
```

Read what this paragraph *is*: a stimulus-ladder plan. "Gated on a condition not met by a
cold standalone cal" is the refusal to over-read the null. The two named candidates —
**(a)** bed/chamber at print temperature, **(b)** `regional_prtouch_switch` enabled — are
the next two rungs, each annotated with the guard it would unlock. The cold rung disproved
*the cold stimulus*, not the flag. The next rung is heat.

Note also the bench-plan's parallel reasoning for a *different* feature, fall-comp, which
foreshadows the confound discipline (we return to it in §6). The plan spells out that
fall-comp, too, needs the right stimulus — a heated chamber, not just a hot bed — and that
the standalone path structurally re-captures its own temperature baseline:

Source: `deliverables/bench_validation_plan.md:56-65`

```text
- **fall-comp is gated on CHAMBER temperature, not bed temp** (corrects the earlier
  guess). At cal end the firmware logged
  `chamber_temp_now is [26.66, 26.59], self.start_print_temp is 26.62` — chamber ≈
  start_print_temp (ambient), so the "use comp mesh" branch was **skipped**: zero
  `[BED_MESH_FALL_COMP]` lines even with a hot bed. fall-comp only applies when the
  **chamber is heated above the print-start temp** — i.e. during a real enclosed
  print, not a standalone cal. → To validate the fall-comp transform we need a
  cal run with the chamber actively heated (or a print). → Port implication: my
  `bed_mesh_fall_comp` applies unconditionally when configured; Creality gates it on
  chamber>start_print_temp (documented; mainline-port can keep it always-on/opt-in).
```

Two features, same lesson: *a hot bed is not the same stimulus as a hot chamber*, and a
standalone cal may never satisfy the real guard. Naming the candidate guard *before* the
run is what keeps the next section honest.

---

## 3. Climbing one rung — the heated A/B (Runs C and D)

The escalation: repeat the cold A/B with the bed hot. Run C = ~100 °C + `False`; Run D =
110 °C + `True`. Hold everything else as fixed as the apparatus allows — same printer, same
profile, same 81-point grid request, runs minutes apart. The dependent variable is the
per-probe `z_compensation` field captured from `klippy.log`. Here is the start of Run C
(the `False`, ~100 °C run), verbatim, so you can see the exact log shape we're differencing
— the center point first, then the center-out spiral:

Source: `scratch/_logs/highlow_runC_false_hot.txt:1-10`

```text
[INFO] 2026-05-28 19:13:06,544 [root] [gcode:respond_info:453] probe at 175.000,175.000 is z=0.320000 z_compensation=0.017000
[INFO] 2026-05-28 19:13:09,396 [root] [gcode:respond_info:453] probe at 175.000,217.500 is z=0.222500 z_compensation=0.018000
[INFO] 2026-05-28 19:13:12,245 [root] [gcode:respond_info:453] probe at 217.500,217.500 is z=0.160000 z_compensation=0.015000
[INFO] 2026-05-28 19:13:15,089 [root] [gcode:respond_info:453] probe at 217.500,175.000 is z=0.230000 z_compensation=0.027000
[INFO] 2026-05-28 19:13:17,934 [root] [gcode:respond_info:453] probe at 217.500,132.500 is z=0.142500 z_compensation=0.020000
[INFO] 2026-05-28 19:13:20,803 [root] [gcode:respond_info:453] probe at 175.000,132.500 is z=0.252500 z_compensation=0.020000
[INFO] 2026-05-28 19:13:23,649 [root] [gcode:respond_info:453] probe at 132.500,132.500 is z=0.207500 z_compensation=0.020000
[INFO] 2026-05-28 19:13:26,483 [root] [gcode:respond_info:453] probe at 132.500,175.000 is z=0.280000 z_compensation=0.020000
[INFO] 2026-05-28 19:13:29,294 [root] [gcode:respond_info:453] probe at 132.500,217.500 is z=0.197500 z_compensation=0.015000
[INFO] 2026-05-28 19:13:32,108 [root] [gcode:respond_info:453] probe at 132.500,260.000 is z=0.205000 z_compensation=0.018000
```

And the start of Run D (the `True`, 110 °C run):

Source: `scratch/_logs/highlow_runD_true_hot.txt:1-10`

```text
[INFO] 2026-05-28 19:26:41,458 [root] [gcode:respond_info:453] probe at 175.000,175.000 is z=0.189500 z_compensation=0.020000
[INFO] 2026-05-28 19:26:44,280 [root] [gcode:respond_info:453] probe at 175.000,217.500 is z=0.164500 z_compensation=0.022000
[INFO] 2026-05-28 19:26:47,153 [root] [gcode:respond_info:453] probe at 217.500,217.500 is z=0.122000 z_compensation=0.020000
[INFO] 2026-05-28 19:26:50,001 [root] [gcode:respond_info:453] probe at 217.500,175.000 is z=0.164500 z_compensation=0.020000
[INFO] 2026-05-28 19:26:52,888 [root] [gcode:respond_info:453] probe at 217.500,132.500 is z=0.124500 z_compensation=0.017000
[INFO] 2026-05-28 19:26:55,759 [root] [gcode:respond_info:453] probe at 175.000,132.500 is z=0.179500 z_compensation=0.020000
[INFO] 2026-05-28 19:26:58,600 [root] [gcode:respond_info:453] probe at 132.500,132.500 is z=0.162000 z_compensation=0.020000
[INFO] 2026-05-28 19:27:01,463 [root] [gcode:respond_info:453] probe at 132.500,175.000 is z=0.194500 z_compensation=0.015000
[INFO] 2026-05-28 19:27:04,310 [root] [gcode:respond_info:453] probe at 132.500,217.500 is z=0.144500 z_compensation=0.017000
[INFO] 2026-05-28 19:27:07,230 [root] [gcode:respond_info:453] probe at 132.500,260.000 is z=0.129500 z_compensation=0.020000
```

Set the two side by side and read the **first column** — the probe coordinates — line for
line: `175,175` → `175,217.5` → `217.5,217.5` → `217.5,175` → `217.5,132.5` → `175,132.5` →
`132.5,132.5` → `132.5,175` → `132.5,217.5` → `132.5,260`. **Identical, in identical
order.** That is the first thing the hot rung had to show, and it does: the flag did not
change *which* points get probed or *in what order*. The `z` and `z_compensation` *values*
differ run to run — of course they do, the bed is at two different temperatures — but the
**geometry of the experiment is unchanged.** If `high_low_temp_leveling:True` selected a
Y-band, the grid or order would have changed here. It didn't, hot any more than cold.

Two caveats live in these files, and a PhD-grade read accounts for both:

1. **The `z` values are not the dependent variable; `z_compensation` is.** The raw `z` is
   dominated by the bed's thermal expansion (a 110 °C bed sits lower relative to the cold
   reference than a 100 °C bed), which is exactly the confound we're guarding against. We
   difference the *compensation* field — the per-probe refinement (`bst_zoft`, the
   `z_compensation` thread from Chapter 1's runtime rung) — because that is what the
   region/feature branch would alter if it altered anything.
2. **Both runs contain a few nudged re-probes.** Look at Run C line 81 and Run D lines 37
   and 83 — coordinates like `4.750,302.750` and `302.250,90.250`, off the 42.5 mm probe
   grid (5, 47.5, 90, 132.5, …) by a quarter-millimetre.
   Those are `probe_abnormal_retry` rechecks (the outlier-policy nudge), and they
   **shift list indices**, which is what created the spurious "order differs at #37" the
   findings doc flags. The fix is to compare the *pure grid* — drop the nudges — before
   asserting "order identical." We do that next, mechanically.

---

## 4. The analysis — grid identity, order identity, and the difference's *shape*

Reading two 80-line logs by eye proves identity for the first ten points; for all 81 you
script it. Here is the exact differencer, run against the two captures. It (a) parses every
`probe at X,Y … z_compensation=C` line, (b) keeps only the **pure grid** points via a coarse
2.5 mm sieve (`round(x*10)%25==0`) that admits every node of the real 42.5 mm probe grid (all
multiples of 42.5 are multiples of 2.5) while rejecting the `.25`/`.75` nudged re-probes from
§3, (c) checks the
coordinate set and the order, and (d) computes the True−False compensation delta and its
**direction split** — the spatial-shape tell.

```python
import re, statistics as st
def load(p):
    rows=[]
    for ln in open(p):
        m=re.search(r'probe at ([\d.]+),([\d.]+) is z=(-?[\d.]+) z_compensation=([\d.]+)', ln)
        if m: rows.append(tuple(float(g) for g in m.groups()))
    return rows
def isgrid(x,y):                          # on the 2.5 mm lattice?  (drop nudged re-probes)
    return (round(x*10)%25==0) and (round(y*10)%25==0)
C=[r for r in load('scratch/_logs/highlow_runC_false_hot.txt') if isgrid(r[0],r[1])]
D=[r for r in load('scratch/_logs/highlow_runD_true_hot.txt')  if isgrid(r[0],r[1])]
ordC=[(r[0],r[1]) for r in C]; ordD=[(r[0],r[1]) for r in D]
print("grid points: C=%d D=%d" % (len(C),len(D)))
print("order identical:", ordC==ordD)
print("coord set identical:", set(ordC)==set(ordD))
print("comp mean: C=%.5f D=%.5f  delta=%+.2f um" %
      (st.mean(r[3] for r in C), st.mean(r[3] for r in D),
       (st.mean(r[3] for r in D)-st.mean(r[3] for r in C))*1000))
up=down=eq=0
for c,d in zip(C,D):                      # paired by identical position+order
    dd=d[3]-c[3]
    up += dd>1e-9; down += dd<-1e-9; eq += abs(dd)<=1e-9
print("per-point D-C:  up=%d  down=%d  equal=%d" % (up,down,eq))
```

Exact output (this run, `py -3`):

```text
grid points: C=81 D=81
order identical: True
coord set identical: True
comp mean: C=0.01898 D=0.02067  delta=+1.69 um
per-point D-C:  up=39  down=27  equal=15
```

Now read every line as evidence, because each kills a different alternative hypothesis:

- **`grid points: C=81 D=81` + `coord set identical: True`.** Both runs probed the *same*
  81 grid points. The flag did not add, drop, or relocate a single point. A region selector
  (the decomp's `start_y`/`end_y` band) would have changed the point *set*. It didn't —
  hot, just as cold.
- **`order identical: True`** (after dropping the nudges). Same center-out spiral, same
  sequence. The flag did not reorder probing. The earlier "order differs at #37" was the
  nudge-index artifact, now excluded.
- **`delta=+1.69 um`.** True's compensations average 1.7 µm higher than False's. *This is
  the only difference there is.* And it is exactly the number to be suspicious of — D's bed
  was 10 °C hotter than C's. (Don't conflate this *hot* A/B's +1.7 µm / 39:27 split with the
  *cold* A/B's 0.46 µm / 29:32 from Ch. 2 — different runs, different stimulus, both null.)
- **`up=39 down=27 equal=15`.** This is the spatial-shape tell, in its cheapest form. The
  +1.7 µm is **not** the residue of a localized band that's all-up inside and zero outside —
  it's 39 points nudged up, 27 nudged down, 15 unchanged, *scattered across the whole bed*.
  A region effect would be lopsided and contiguous; this is a small, near-balanced, diffuse
  jitter sitting on top of a tiny global offset. That is the fingerprint of **thermal
  expansion (the 10 °C delta) + probe noise**, not a region selection.

The findings doc records exactly this read, and its numbers match the script to the digit
(39 up / 27 down; +1.7 µm):

Source: `scratch/transcriptions/workflow_findings_2026-05-28.md:399-409`

```text
- `z_compensation`: C mean 0.01895, D mean 0.02077 (+1.7 µm) — BUT confounded by the
  10 °C bed delta (D=110 vs C≈100) and, critically, the True−False delta shows **no
  spatial/region clustering** (per-Y-row deltas scattered, 39 pts up / 27 down). That's a
  uniform thermal shift + noise, not a region-selection signal.
Verdict: **high_low_temp_leveling has NO detectable effect on standalone
BED_MESH_CALIBRATE, cold OR hot (≤110 °C)** — never changes probed points, order, or
region. Its decomp branch (start_y/end_y + modulo) does not manifest in standalone
calibration; the only untested gate is `regional_prtouch_switch:True` (commented out).
```

(The doc's means — `0.01895`/`0.02077` — are computed over a slightly different probe set
than our pure-grid filter, which is why our `0.01898`/`0.02067` differ in the last digits;
both yield **+1.7 µm**, both yield the same 39/27 direction split, and both yield the same
verdict. Two independent reductions agreeing on the load-bearing numbers is the golden rule
doing its job — Chapter 1, Rung 3.)

So the hot rung's verdict is the honest one: **the +1.7 µm is DISQUALIFIED as a flag
effect.** It is uniform (no clustering), balanced (39/27, not 81/0), and fully explained by
the confound we introduced to climb (the 10 °C bed delta). The flag is **still inert, hot
or cold.**

---

## 5. Landmark walkthrough — the five signposts of a clean escalation

Strip the run down to the structural moves a reader should be able to reproduce on any
target. Five landmarks carry the whole chapter.

1. **The escalation trigger: a null with a named unsatisfied guard.** The cold rung didn't
   produce "inert — done"; it produced "gated on a condition not met by a cold cal — most
   likely print-temp and/or `regional_prtouch_switch`"
   (`workflow_findings_2026-05-28.md:383-389`). The *signpost* is that the null is paired
   with a hypothesis about *which input was missing*. No named missing guard → you have no
   business escalating, because you don't know what the next rung adds.

2. **Identical grid AND identical order at the new temperature.** Run C vs Run D probe the
   same 81 points in the same center-out order (`highlow_runC/D…:1-10` by eye; the script's
   `coord set identical: True` / `order identical: True` for all 81). This is the
   *geometry-unchanged* signpost: it rules out the region hypothesis directly, because a
   region selector's whole job is to change geometry. Held geometry across a temperature
   change is strong evidence the temperature is the *only* thing that moved.

3. **The lone numeric difference, and its disqualification.** `delta=+1.69 um` is the one
   non-null result. The signpost is *not* the number — it's the immediate question "what
   else changed when I made this number appear?" The answer (a 10 °C bed delta) makes the
   number a **confound candidate**, and the burden flips: now you must *prove it's the
   flag*, and the spatial-shape test (next landmark) is how you fail to.

4. **The clustering test: `up=39 / down=27`, no contiguous band.** This is the chapter's
   marquee signpost. A real region/feature effect is **spatially contiguous and lopsided**
   (one band moves, the rest doesn't). A temperature confound is **diffuse and balanced** (a
   tiny global offset plus noise nudges roughly half the points each way). 39 up / 27 down /
   15 equal, scattered, is unambiguously the latter. *The shape of the difference in space
   is the discriminator* — memorize this one.

5. **The lone untested gate, named not pretended.** The verdict closes by naming the one
   rung *not* climbed: `regional_prtouch_switch:True` (commented out in this profile, so it
   sits at its default). A clean escalation report says "cold ✓, hot ✓, this gate ✗ —
   here's why" rather than implying the matrix is complete. (The *workload* rung — a real
   print's True/False toggle, Ch. 1's Rung 4 and the full subject of Ch. 7 — later showed
   `regional_prtouch_switch`, not `high_low`, is the driver; that the residual is honestly
   *flagged* here is the PhD-grade move.)

---

## 6. The confound that bit elsewhere — and was resolved the same way

The clustering tell is one face of a single discipline: **before attributing a difference
to your variable, eliminate the thing you disturbed to observe it.** The project hit the
sharpest version of this confound on a *different* feature, fall-comp, and resolved it by an
analogous structural argument. It is worth seeing, because it's the case where the confound
is so total that *no escalation on the obvious axis can ever work*.

fall-comp's guard is `chamber_temp_now > start_print_temp`. The naive escalation is "heat
the chamber and the gate fires." It can't — because `start_print_temp` is **re-captured at
the start of every standalone cal**, so it always equals the current chamber temperature at
that instant. The runtime confirmed this across four chamber states:

Source: `deliverables/bench_validation_plan.md:88-94`

```text
- **fall-comp gate proven unreachable standalone.** `start_print_temp` re-captures the
  current chamber temp at every cal start — confirmed across 4 chamber states:
  26.6/26.6, 26.6/26.6, 32.83/32.83, **39.58/39.58** (chamber_temp_now / start_print_temp
  always equal). So `chamber_temp_now > start_print_temp` is structurally never true for
  a standalone `BED_MESH_CALIBRATE`. fall-comp is exclusively a print-time feature
  (start_print_temp set cold at print start, chamber rises over a long enclosed print,
  later re-mesh sees the delta). No standalone cal can trigger it regardless of heating.
```

Read the four pairs — `26.6/26.6`, `26.6/26.6`, `32.83/32.83`, `39.58/39.58` — as the
loudest possible "no clustering" result, but in the *temperature* dimension instead of the
spatial one. We escalated chamber temperature from 26.6 °C to 39.58 °C — a 13 °C swing,
*more* than the 10 °C bed delta that produced the `high_low` confound — and the gate's two
operands moved **together, perfectly**, at every rung. The difference between them stayed
*uniformly zero*. That uniformity is the tell: it isn't that fall-comp is inert; it's that
the standalone stimulus **structurally cannot** create the input the guard reads, because
the baseline tracks the signal. Just as a uniform spatial shift disqualifies a region
effect, a uniformly-zero gate difference disqualifies "heat the chamber" as a stimulus.

The two cases are the same lesson wearing different clothes:

| | `high_low` heated A/B | fall-comp chamber sweep |
|---|---|---|
| Variable escalated | bed temp (~100→110 °C) | chamber temp (26.6→39.58 °C) |
| What you *hoped* moved | a region/Y-band selection | the `chamber>start_print_temp` gate |
| What the data showed | +1.7 µm, **uniform**, 39/27 split | gate operands **uniformly equal**, 4/4 states |
| Tell | no spatial clustering → thermal confound | no operand divergence → baseline re-capture |
| Honest verdict | flag inert under this stimulus | gate unreachable under this stimulus |

In both, the conclusion is the same shape as the chapter's thesis: the null/uniform result
indicts the *stimulus*, and the correct next move is to identify the *workload* rung where
the real guard can be satisfied (a real print supplies a model region for `high_low`'s
neighbor; a long enclosed print lets the chamber drift above a *cold-set* `start_print_temp`
for fall-comp). Neither feature is "dead"; both are *workload-gated*, and the cold/hot
standalone rungs were always going to be null.

---

## 7. Diagram — the stimulus ladder and the confound decision

```{mermaid}
flowchart TB
    subgraph LADDER["The stimulus ladder — escalate until a guard is satisfied"]
        direction TB
        R1["RUNG 1 · COLD standalone BED_MESH_CALIBRATE<br/>controls most, costs least; bed cold, no workload<br/>Runs A/B: grid+order identical, comp Δ0.46um → NULL<br/>unlocks: nothing temp/workload-gated"]
        R2["RUNG 2 · HOT standalone (bed 100→110 C)<br/>Runs C/D: grid+order identical, comp Δ+1.7um<br/>unlocks: 'if temperature &gt; X' guards<br/>INTRODUCES confound: a 10 C bed delta"]
        R3["RUNG 3 · REAL print (sliced model)<br/>supplies model region + print-time state machine<br/>unlocks: workload guards (model bbox; cold-set start_print_temp)<br/>INTRODUCES confound: the whole print apparatus"]
        R1 -->|"null + named unsatisfied guard:<br/>print-temp? regional switch?"| R2
        R2 -->|"still null (after confound test) + named guard"| R3
    end

    R2 --> DIFF{"Observed a difference?<br/>(+1.7 um at hot)"}
    DIFF -->|no| INERT["inert under THIS stimulus → climb"]
    DIFF -->|yes| CLUST{"Does the difference<br/>CLUSTER spatially?"}
    CLUST -->|"YES — contiguous band, lopsided<br/>(e.g. one Y-row all-up)"| REAL["REAL region/feature effect<br/>attribute to the flag"]
    CLUST -->|"NO — diffuse, balanced<br/>39 up / 27 down, no boundary"| CONF["CONFOUND (temperature)<br/>+1.7 um = 10 C bed delta + noise<br/>DISQUALIFY as flag effect"]
    CONF --> INERT

    R3 -.->|"workload rung (Ch.1 Rung 4): print True vs False<br/>mesh [5,3,6,4] byte-identical"| OUT["Net: no observable effect cold/hot/print<br/>role UNDETERMINED — branch real, behavior null"]
    INERT -.-> OUT
```

The left column is the ladder: each rung names the guard it unlocks *and* the confound it
drags in. The right decision node is the chapter's load-bearing test — a difference is only
"the flag" if it **clusters**; a uniform shift is the temperature you disturbed to climb.
Both paths feed the same honest endpoint (carried over from Chapter 1): inert cold, inert
hot, inert in a print A/B → `UNDETERMINED`, because the branch is real (decomp) but its
behavior never surfaces in the mesh under any reachable stimulus.

> **UPDATE (2026-05-29): the stimulus ladder was the right move — but the answer came
> down a different channel.** `high_low_temp_leveling` is now `RESOLVED`. It is a
> **probe-traversal-ORDER toggle** in `cmd_BED_MESH_CALIBRATE` (`FUN_000ddc1c`): the false
> arm runs a Y-major serpentine (`LAB_000e29a8`); the true arm reads
> `self.heater_bed.target_temp` and, *only when* `target_temp < 80` (`PyObject_RichCompare`
> against `DAT_0015dbe0 = PyLong_FromLong(0x50) = 80`, op `Py_LT`; on a hot bed it jumps
> straight back to the identical false-arm code), runs the **X-major** serpentine — the
> same raster transposed. A serpentine and its transpose visit the **same (x, y) set**, so
> the 81-point grid, the order-as-a-set, and the regional snap are all invariant to the
> flag — *exactly* why the bench saw nothing, hot or cold. The full mechanism and its
> verified excerpt live in **PhD Ch. 12 §7a**; the writeup is **deliverable
> `prtouch_v3.md` §10 item 7**. Do not duplicate the excerpt here. What this update teaches,
> in this chapter's idiom: **escalating the bench stimulus was the correct discipline, but
> the channel that was not yet exhausted — an exhaustive *static* read of both arms — was
> not the channel we were escalating.** The stimulus ladder is for guards that fire under
> some reachable runtime input. This flag's branch changes only probe *visit order*, which
> `klippy.log` never reports under any stimulus: no rung of the bench ladder could ever
> have surfaced it. The bench verdict ("inert under every reachable stimulus") was **true
> and remains true** — it was the conclusion drawn *from* it ("therefore its role is out of
> reach") that was provisional with respect to method. And note the payoff of refusing to
> guess: the real role — probe *order* — matched **neither** rejected story (two-temp mesh,
> §1; regional gate, §5 landmark 5), so any confident answer the heated A/B tempted us to
> write would have been a third fabrication. An honest `UNDETERMINED` kept the slot open
> until the right answer could land in it.

---

## 8. Recreate-anywhere recipe — escalate a stimulus without fooling yourself

The flag and the printer are specific; the two disciplines are universal. For any
"feature looks inert" investigation on any target:

1. **Refuse the bare null.** When a toggle shows no effect, write the sentence "my stimulus
   was \_\_\_; the branch's guard may depend on \_\_\_, which my stimulus did not move."
   If you can't fill the second blank, you don't yet know what to escalate to. (Here: cold
   stimulus; guard may need print-temp or a sibling switch.)
2. **Read the guard from the static rung to *enumerate* candidate stimuli.** The decompiler
   is mute on whether a branch fires (Ch. 1), but it *does* tell you what the guard reads.
   A guard on a temperature → escalate temperature. A guard on a buffer length, a packet
   field, a sibling flag, a wall-clock, a model bbox → that's your escalation axis. Let the
   guard pick the ladder.
3. **Order the rungs cheapest-and-most-controlled first.** Climb cold → hot → workload (or,
   off-target: idle → load → adversarial input; default config → stress config → production
   traffic). Each rung up controls *less*; spend the controlled rungs first.
4. **Before each rung, name the new guard it unlocks AND the confound it introduces.** Every
   escalation that adds realism adds a nuisance variable. Hot adds a temperature delta;
   a real workload adds the whole runtime apparatus. Write the confound down *now* so you
   don't attribute it to your variable *later*.
5. **When a rung finally shows a difference, run the shape test before you celebrate.** Ask:
   *is the difference localized/clustered, or diffuse/uniform?* A real feature effect is
   structured — a contiguous region, a specific field, a particular code path's outputs. A
   confound (temperature, clock drift, load-dependent jitter) is global and roughly
   balanced. Quantify it: a direction split near 50/50 with no spatial contiguity is a
   confound; a lopsided, bounded cluster is signal.
6. **Disqualify the confound explicitly, or attribute the effect explicitly.** Don't leave
   it ambiguous. "+1.7 µm, uniform, 39/27 → the 10 °C bed delta, not the flag" is a
   disqualification you can defend. If instead the difference clustered in the Y-band the
   decomp branch manipulates, *that* would be attribution.
7. **Name the rung you didn't climb.** A finished escalation report lists the ladder with
   each rung's verdict, including the ones left unclimbed and why (here:
   `regional_prtouch_switch` enabled — commented out, not tested standalone). The matrix's
   *gaps* are part of the result.

**What changes off-target.** The *axes* change, the *moves* don't. A network service:
cold = idle/handshake; hot = sustained load; workload = real client mix — and the confound
at "hot" is connection-count or GC pauses, whose tell is *temporal* (correlates with load)
rather than spatial. A kernel driver: the stimulus axis might be IRQ rate or buffer
pressure; the clustering test becomes "does the latency spike correlate with a *specific*
device state, or is it a uniform shift under all load" (uniform → scheduler/thermal
throttle confound). A game's anti-cheat: cold = clean client; hot = injected memory edits;
workload = real match — and a "detection fired" must be tested for whether it clusters on
*your* edit or fires uniformly (a confound: a benign integrity sweep). The decision node is
invariant: **structured difference = signal; uniform/diffuse difference = the thing you
disturbed.**

---

## 9. Pitfalls

- **Concluding "inert" from one rung.** The headline error. A cold null disproves the cold
  stimulus, full stop. Symptom: a writeup that jumps from "no difference in standalone
  calibration" to "the flag does nothing." Fix: a null is only ever "inert *under stimulus
  S*"; either escalate or report the verdict scoped to S explicitly (the doc does:
  "cold OR hot (≤110 °C)" — note the bound).
- **Differencing the wrong field.** Here, raw `z` is dominated by bed thermal expansion and
  would scream "huge difference!" — all confound. The dependent variable is
  `z_compensation` (the feature's actual output). Symptom: an effect size that scales with
  your escalation axis itself. Fix: difference the field the *branch* would change, not the
  field your stimulus moves directly.
- **Letting nudged re-probes corrupt the order/index comparison.** Run C had 1 nudge, Run D
  had 2 (`probe_abnormal_retry`). They shift list positions and manufacture a fake "order
  differs at #37." Symptom: an apparent ordering difference that lands right after an
  off-grid coordinate. Fix: filter to the pure grid (`isgrid()`) before any positional
  comparison.
- **Reading a uniform shift as a feature effect.** +1.7 µm *looks* like the flag did
  something. It's the confound. Symptom: a small global offset with a near-50/50 direction
  split and no spatial boundary, appearing exactly when you raised temperature. Fix: the
  clustering test — uniform + balanced + temperature-coincident = confound, every time.
- **Escalating the obvious axis when the baseline tracks the signal.** fall-comp: heating
  the chamber never fires the gate because `start_print_temp` re-captures equal to
  `chamber_temp_now` each cal. Symptom: the guard's two operands move together at every rung
  (26.6/26.6 → 39.58/39.58). Fix: when escalation can't separate a guard's operands, the
  *standalone* stimulus is structurally wrong — you need the workload rung where the baseline
  is set at a *different time* than the signal is read.
- **Implying a complete matrix.** Saying "tested cold and hot, inert" without flagging the
  unclimbed `regional_prtouch_switch` rung overstates coverage. Fix: enumerate the ladder
  and mark each rung climbed/unclimbed; the gaps belong in the result, not the footnotes.
- **Forgetting the dependent variable is two captures, not one.** The whole inference rests
  on Runs C and D being comparable. If you can't show *grid + order identical* first, a
  `z_compensation` delta is uninterpretable (you might be differencing different points).
  Fix: prove geometry-identity (set + order) *before* you difference values.

---

## 10. Exercise

You have both heated captures (`scratch/_logs/highlow_runC_false_hot.txt`,
`highlow_runD_true_hot.txt`), the differencer from §4, and the findings doc.

1. **Reproduce the reduction.** Run the §4 script and confirm you get `grid points: C=81
   D=81`, `order identical: True`, `delta=+1.69 um`, `up=39 down=27 equal=15`. Then change
   the dependent variable from `z_compensation` (group 4) to raw `z` (group 3) and re-run.
   The raw-`z` delta is huge and lopsided — *explain why that is the confound, not the
   signal*, and why §4 was right to difference compensation instead.
2. **Build the clustering test you'd trust.** The 39/27 split is the cheap version. Make it
   rigorous: bin the per-point True−False compensation delta by Y-row (the rows are
   `5, 47.5, 90, …, 345`) and print the mean delta per row. Argue from the per-row table
   whether the +1.7 µm is contiguous (a band) or diffuse (every row ≈ the global mean). What
   *pattern* would have made you call it a real region effect instead?
3. **Find the nudged re-probes and prove they're the index artifact.** Without the
   `isgrid()` filter, locate the off-grid coordinates in each file (§3 names them). Show that
   removing the filter makes `order identical` go `False`, and that the first mismatch lands
   immediately after an off-grid point — i.e. the artifact, not a real reorder.
4. **Design the rung that wasn't climbed.** The verdict names `regional_prtouch_switch:True`
   (commented out) as the lone untested standalone gate. Write the A/B that would test it in
   isolation: what's held fixed, what's toggled, what's the dependent variable, and — the
   point of this chapter — *what confound does enabling that switch introduce*, and how would
   the clustering test distinguish a real region effect from it? Compare your design to the
   *workload* rung the volume ran (the print True/False A/B, mesh `[5,3,6,4]` byte-identical —
   Ch. 1 §6, full-depth in Ch. 7) and say why a print is a different rung than a
   standalone-with-regional.

> **Checkpoint:** you can now refuse a bare null result, build a stimulus ladder that names
> the guard each rung unlocks and the confound it drags in, and — when a difference finally
> appears — read its *shape in space* to tell a real region/feature effect (clustered,
> lopsided) from a temperature confound (uniform, balanced). Applied to `high_low`: still
> inert, hot or cold; the +1.7 µm was the bed delta, not the flag. Next: the workload rung —
> a print that *correlated* regional restriction with the flag, and the single-variable toggle
> that severed it, landing the arc at `UNDETERMINED`. *(2026-05-29: that `UNDETERMINED`
> later reopened and **resolved** — the flag is a probe-ORDER toggle, recovered by static
> transcription, not by any further bench rung. See the §7 UPDATE and PhD Ch. 12 §7a. The
> bench verdict stood; the endpoint drawn from it was provisional with respect to method.)*
