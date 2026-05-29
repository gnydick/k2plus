# RE Masters · Chapter 7 — Mirror Upstream: Re-implementation as Hook Discovery

> **Objective.** After this chapter you can re-implement a proprietary subsystem as a
> *clean-host extension* — code that runs on the unmodified upstream project — by finding
> the right **upstream hook points** and attaching to them, instead of forking the
> upstream source. The discipline that makes this safe is one rule: for every upstream
> symbol you call, wrap, or subscribe to, you **cite the exact upstream `file:line` you
> verified it at**, and treat that citation as a *verification receipt* that survives an
> upstream version-bump check. You'll watch four real K2 Plus ports do this literally —
> `bed_mesh_fall_comp` wrapping `set_mesh` (verified at `bed_mesh.py:137`),
> `load_cell_outlier_check` wrapping `probe_finalize` (`bed_mesh.py:654`),
> `load_cell_thermal_comp` subscribing to `probe:update_results` (`probe.py:366`), and
> `load_cell_pa_tune` reusing `load_cell.get_collector()` (`load_cell.py:512`) — then
> generalize the move to any host that exposes hooks.

---

## 1. Concept

By the end of Volume 401 you can read a 27,874-line decompiled function to a spec.
Chapters 1–6 of this volume taught you to *grade* what you read (the triangulation rule),
to scale the reading with adversarial multi-agent verification, and — last chapter — to
turn a graded spec into a port and a divergence table. This chapter is about the *shape*
of that port, and it inverts the instinct a newcomer brings to "re-implement the
firmware."

The instinct is: *the proprietary subsystem replaced a chunk of the host program, so my
re-implementation should replace that chunk too — fork the host, splice in my logic.* That
instinct is wrong, and it is wrong for a reason that has nothing to do with this target
specifically:

> **A faithful port doesn't fork upstream; it *attaches* to it.** The proprietary
> subsystem is not a monolith — it is a set of behaviours bolted onto a small number of
> *seams* in the host. Find the seams (the hook points), attach one self-contained module
> per behaviour, and the upstream code stays byte-for-byte stock.

Why this matters for a *reverse-engineering* course and not just a software-design one:
the seams are the part of the proprietary system that is **observable from the host
side**, and finding them is itself an RE act. Creality didn't rewrite Klipper's bed-mesh
engine; they ran their probe grid, then called *the same mesh-install entry point* stock
Klipper calls. The decompiled `cmd_BED_MESH_CALIBRATE` ends in a mesh install you can name
(`deliverables/prtouch_v3.md:703-707`). Your job is to identify *which* upstream entry
point that is, attach there, and verify it.

And "verify it" has a precise meaning here, which is the spine of the chapter:

> For every upstream symbol your port depends on, the comment that names it carries the
> **exact `file:line`** where you opened the upstream source and confirmed it. That cite
> is not decoration — it is a **receipt**. When upstream bumps a version, you re-open each
> cited line and check the symbol is still there, still has the same shape. The receipt
> turns "does my port still work against new upstream?" from a guessing game into a
> checklist.

The transferable principle: **a re-implementation's dependencies on the host are a finite,
enumerable set of named symbols, and each one is a claim you must verify against the host's
own source — not assume.** Assuming `set_mesh` takes one argument because "it probably
does" is the same sin as the "this probably does X" rule banned back in `CLAUDE.md`. You
read the line. You cite the line.

---

## 2. The four hook *kinds* (what a seam can look like)

Before the worked examples, name the vocabulary, because the four K2 Plus ports happen to
cover the four hook kinds a host program typically offers — and recognizing the kind tells
you how to attach and what can break it.

| Hook kind | How you attach | The K2 Plus example | Verified at |
|---|---|---|---|
| **Method wrap (monkeypatch)** | save the bound method, install a wrapper that calls the original | `bed_mesh_fall_comp` wraps `BedMesh.set_mesh` | `bed_mesh.py:137` |
| **Method wrap on a sub-object** | same, but the target lives on a child object you must reach | `load_cell_outlier_check` wraps `bmc.probe_finalize` | `bed_mesh.py:654` |
| **Event subscription** | register a handler on a named, documented event | `load_cell_thermal_comp` subscribes `probe:update_results` | `probe.py:366` |
| **Public-API reuse** | just *call* an existing public method; add nothing | `load_cell_pa_tune` calls `load_cell.get_collector()` | `load_cell.py:512` |

The kinds form a *preference order*, best to worst:

1. **Public-API reuse** is best — you depend on a documented method's signature, nothing
   else. `pa_tune` adds *no MCU driver and no patch*; it just consumes the existing sample
   stream.
2. **Event subscription** is next — the host *advertises* the event as an extension point;
   other upstream code already rides it (here, `axis_twist_compensation` rides the *same*
   `probe:update_results` event). Riding a hook the upstream authors built for extensions
   is far safer than one you discovered by reading internals.
3. **Method wrap (monkeypatch)** is a last resort — you are reaching into another object
   and replacing a bound method at runtime. It works, it is sometimes the only seam
   available, but it is the most fragile: a signature change upstream silently breaks it.
   This is exactly why the wrap ports carry the heaviest guards (§4) and the most precise
   cites.

The discipline is to attach at the *highest* kind available, and when you must drop to a
monkeypatch, to wrap it in defenses proportional to its fragility. The four ports below
are ordered worst-to-best so you see the defenses first, where they matter most.

---

## 3. Worked example A — `bed_mesh_fall_comp` wraps `set_mesh` (a monkeypatch, verified)

The sag-compensation port has to mutate the probed mesh *just before it is committed*, so
that every downstream consumer (GET_MESH, the print path) sees the corrected surface, not
the raw probed one. There is no event for "mesh about to be committed." The only seam is
the method that does the committing: `BedMesh.set_mesh`. So this port monkeypatches it —
the most fragile kind — and that is why it is the most instructive.

### 3a. The hook-point declaration (the receipt, written in the header)

Before any code, the module's header *states the hook and cites it*. Verbatim,
`mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:39-42`:

```python
# Hook point: `BedMesh.set_mesh(z_mesh)` (verified at bed_mesh.py:137).
# We wrap it so the corrections are applied just before the mesh is
# committed; that means GET_MESH / print-path consumers see the
# corrected interpolated surface, not the raw probed one.
```

That parenthetical — `(verified at bed_mesh.py:137)` — is the receipt. It is a claim with
a locator, exactly like every citation in this course. And it checks out. Here is the
upstream method it points at, verbatim from the pinned reference tree
`reference/klipper/klippy/extras/bed_mesh.py:134-149` (lead-in included so you can see it
sits right after `handle_connect`, where a `BedMesh` method belongs):

```python
    def handle_connect(self):
        self.toolhead = self.printer.lookup_object('toolhead')
        self.bmc.print_generated_points(logging.info, truncate=True)
    def set_mesh(self, mesh):
        if mesh is not None and self.fade_end != self.FADE_DISABLE:
            self.log_fade_complete = True
            if self.base_fade_target is None:
                self.fade_target = mesh.get_z_average()
            else:
                self.fade_target = self.base_fade_target
                min_z, max_z = mesh.get_z_range()
                if (not min_z <= self.fade_target <= max_z and
                        self.fade_target != 0.):
                    # fade target is non-zero, out of mesh range
                    err_target = self.fade_target
                    self.z_mesh = None
```

Line 137 is `def set_mesh(self, mesh):`. Three facts the wrap *depends on* are right here,
each independently checkable against this excerpt — this is the verification, not a guess:

1. **It exists, on `BedMesh`, with that name.** (The port does `bed_mesh.set_mesh`.)
2. **It takes exactly one positional argument** besides `self`: `mesh`. (The wrap's
   `def wrapped_set_mesh(mesh):` matches this arity; a mismatch would `TypeError` on the
   first probe.)
3. **`mesh` can be `None`** — line 138 guards `if mesh is not None`, and line 149 sets
   `self.z_mesh = None`. So the wrap *must* tolerate a `None` argument (it does: `if mesh
   is not None:` before applying). That `None`-tolerance is not a defensive habit; it is a
   *read of the upstream contract* on this exact line.

### 3b. The wrap itself (the monkeypatch pattern, with isolation)

Here is the installation, verbatim from
`mainline_klipper/klippy/extras/bed_mesh_fall_comp.py:100-124` — the *whole* `_connect`
handler, so you see the four-part pattern end to end:

```python
    # ------------------------------------------------------------------ wiring
    def _connect(self):
        bed_mesh = self.printer.lookup_object("bed_mesh", None)
        if bed_mesh is None:
            logging.warning(
                "bed_mesh_fall_comp: no [bed_mesh] section — disabled")
            return
        if not hasattr(bed_mesh, "set_mesh") or self._installed:
            return
        orig_set_mesh = bed_mesh.set_mesh
        fc = self

        def wrapped_set_mesh(mesh):
            if mesh is not None:
                try:
                    fc._apply_to(mesh)
                except Exception:
                    logging.exception(
                        "bed_mesh_fall_comp: failed to apply compensation")
            return orig_set_mesh(mesh)

        bed_mesh.set_mesh = wrapped_set_mesh
        self._installed = True
        logging.info("bed_mesh_fall_comp: installed set_mesh wrapper")
```

This is the canonical **monkeypatch-wrap pattern**, and every line of it is a defense.
Walk the landmarks:

1. **Late binding via an event, not at import.** The wrap runs inside `_connect`, which was
   registered on `"klippy:connect"` (constructor, line 97-98). You cannot wrap `set_mesh`
   at module-load time — the `[bed_mesh]` object may not exist yet, or your module may load
   first. Attaching on the `klippy:connect` event means *the host is fully assembled* when
   you reach in. (This ordering question — who exists when — is the single most common cause
   of "my hook silently did nothing.")
2. **`lookup_object("bed_mesh", None)` with the `None` default → graceful disable.** If the
   user didn't configure `[bed_mesh]`, the second argument makes the lookup return `None`
   instead of raising, and the port logs a warning and *disables itself*. A port is opt-in
   infrastructure; it must never take down the printer because a sibling section is absent.
3. **`hasattr(bed_mesh, "set_mesh")` — the version guard.** This is the line that defends
   against an upstream rename. If a future Klipper renames or removes `set_mesh`, `hasattr`
   is `False`, and the port quietly declines to install rather than crashing on
   `bed_mesh.set_mesh` (an `AttributeError`). The cite at `bed_mesh.py:137` told you the
   symbol *currently* exists; the `hasattr` guard is what happens *when that cite goes
   stale*. **The cite and the guard are two halves of the same safety mechanism** — the
   cite is the verification you did at port time, the guard is the runtime fallback for when
   the verification expires.
4. **`self._installed` — the idempotence guard.** `klippy:connect` can fire more than once
   across a restart-in-place; without this flag a second `_connect` would wrap the
   *already-wrapped* method, double-applying the correction (and stacking wrappers
   unboundedly). The flag (initialized `False` in the constructor, line 95) makes
   installation exactly-once.
5. **`orig_set_mesh = bed_mesh.set_mesh` — capture before replace.** You must save the
   *bound* original before overwriting the attribute, then call it from inside the wrapper.
   This is what makes it a *wrap* and not a *replacement*: upstream's full `set_mesh` body
   (the fade logic in the §3a excerpt) still runs, every time, unmodified.
6. **The `try/except` isolation — the load-bearing line.** Inside `wrapped_set_mesh`, the
   call to `fc._apply_to(mesh)` is wrapped so that *if your compensation math throws, the
   original `set_mesh` still runs*. Read the control flow: the `except` only `logging`s, then
   falls through to `return orig_set_mesh(mesh)`. **A bug in your port degrades to "no
   compensation applied," never to "the mesh never gets installed and homing hangs."** This
   is the difference between an opt-in enhancement and a footgun. The wrap's job is to be
   *invisible on failure*.

Note the asymmetry: `_apply_to(mesh)` is inside the `try`; `orig_set_mesh(mesh)` is
outside it. That is deliberate and it is the whole point of the pattern — *your* code is
allowed to fail; the *host's* code is not allowed to be skipped.

> **Why the cite is worth a line of comment.** Without `(verified at bed_mesh.py:137)`, a
> maintainer six months from now reading `orig_set_mesh = bed_mesh.set_mesh` has to go
> *find* `set_mesh` in 1,766 lines of `bed_mesh.py`, re-derive its arity, and re-confirm the
> `None` contract — every time they touch the port. With the cite, they open one line and
> confirm in ten seconds. The cite amortizes the verification across every future reader.

---

## 4. Worked example B — `load_cell_outlier_check` wraps `probe_finalize` (a sub-object hook)

The outlier-rejection port must run *after* the probe grid is built but *before* the mesh
is finalized into a surface, so it can re-probe bad cells and rebuild. The seam is
`probe_finalize` — but unlike `set_mesh`, it does not live on the `BedMesh` object you look
up. It lives on the *calibrator sub-object*, `bmc`. This is the **method-wrap-on-a-sub-object**
kind, and reaching the target is half the work.

The header states it, verbatim from
`mainline_klipper/klippy/extras/load_cell_outlier_check.py:20-24`:

```python
# Hook point: wraps `BedMeshCalibrate.probe_finalize` (verified at
# bed_mesh.py:654). The wrap fires AFTER the matrix is built and the
# initial mesh is set, then re-runs `mesh.build_mesh(corrected)` if any
# cells were replaced.
```

The receipt is `bed_mesh.py:654`. Confirm it against the pinned tree,
`reference/klipper/klippy/extras/bed_mesh.py:653-657` (lead-in shows it directly follows
`start_probe`, on the *calibrator*, not on `BedMesh`):

```python
        self.probe_mgr.start_probe(gcmd)
    def probe_finalize(self, positions):
        z_offset = 0.
        positions = [[round(p.bed_x, 2), round(p.bed_y, 2), p.bed_z]
                     for p in positions]
```

Line 654 is `def probe_finalize(self, positions):`. The cite verifies (a) the method
exists, (b) it is a one-argument method (`positions`), and (c) — by reading on — that it is
the routine that turns raw probe points into the built matrix, which is exactly the seam
the port wants to land *after*.

But to wrap it, the port first has to *reach* `bmc`. Here is the wiring, verbatim from
`mainline_klipper/klippy/extras/load_cell_outlier_check.py:99-126`:

```python
    def _connect(self):
        bed_mesh = self.printer.lookup_object("bed_mesh", None)
        if bed_mesh is None or not hasattr(bed_mesh, "bmc"):
            logging.warning(
                "load_cell_outlier_check: [bed_mesh] missing — disabled")
            return
        bmc = bed_mesh.bmc
        if not hasattr(bmc, "probe_finalize") or self._installed:
            return
        self.bed_mesh = bed_mesh
        self.bmc = bmc
        orig = bmc.probe_finalize
        outlier = self

        def wrapped_probe_finalize(positions):
            orig(positions)
            try:
                outlier._check_and_reprobe()
            except Exception:
                logging.exception(
                    "load_cell_outlier_check: failed during reprobe")

        bmc.probe_finalize = wrapped_probe_finalize
        self._installed = True
        logging.info(
            "load_cell_outlier_check: wrapped probe_finalize "
            "(threshold=%.4f, max_retries=%d)",
            self.threshold, self.max_retries)
```

The same four-part pattern as §3 (late binding, graceful disable, version + idempotence
guards, capture-before-replace, try/except isolation), with two differences worth marking:

1. **There are now *two* version guards, one per hop.** `hasattr(bed_mesh, "bmc")` guards
   the *navigation* (is there still a `bmc` sub-object on `BedMesh`?), and
   `hasattr(bmc, "probe_finalize")` guards the *target* (does that sub-object still have the
   method?). The `bmc` attribute is itself an upstream internal — `reference/klipper/.../bed_mesh.py:93`
   sets `self.bmc = BedMeshCalibrate(config, self)`. Because the port reaches *through* an
   internal to get to its hook, it has to verify each link of the chain it traverses, not
   just the endpoint. **Every upstream symbol you touch on the way to your hook is itself a
   dependency that needs a guard.**
2. **The order is flipped: `orig(positions)` runs *first*, then the port's code.** In
   §3 the port ran *before* `orig` (it had to mutate the mesh before commit). Here the port
   must run *after* `probe_finalize` because it needs the *built* matrix to inspect — so the
   wrapper calls `orig(positions)` first, then `_check_and_reprobe()`. Whether you pre-wrap
   or post-wrap is dictated by *what state your code needs*, and reading the upstream method
   (via the cite) is how you know which state exists when.

This pre/post choice across the two wrap ports is not arbitrary — it reconstructs Creality's
own orchestration order. The deliverable confirms it
(`deliverables/prtouch_v3.md:703-707`): Creality's `cmd_BED_MESH_CALIBRATE` runs *probe-grid
→ `probe_outlier_check` → `bed_mesh_fall_comp_*` → final mesh install*, and the port's two
wraps (outlier on `probe_finalize`, fall-comp on `set_mesh`) "preserve outlier→fall-comp …
ordering." The hooks were *chosen* to land the ports in the right relative order — outlier
post-`probe_finalize` happens before fall-comp pre-`set_mesh`, because in Klipper's pipeline
`probe_finalize` runs before `set_mesh`. **Hook discovery is not just "find a seam"; it's
"find the seam whose timing reproduces the proprietary control flow."**

---

## 5. Worked example C — `load_cell_thermal_comp` subscribes `probe:update_results` (an event)

Thermal Z-compensation must adjust *every* probe result — both `G28 Z` and
`BED_MESH_CALIBRATE` — by a temperature-dependent offset. A monkeypatch would mean wrapping
multiple methods on multiple objects. But Klipper *advertises* a hook designed for exactly
this, and crucially, **stock upstream code already rides it**. This is the
**event-subscription** kind — the second-best (after pure API reuse) and the one to reach
for whenever the host offers it.

The header, verbatim from `mainline_klipper/klippy/extras/load_cell_thermal_comp.py:30-37`:

```python
# Integration with load_cell_probe:
#   Subscribes to the mainline `probe:update_results` event (verified at
#   probe.py:366; this is the same hook `axis_twist_compensation` uses
#   to apply its own per-probe corrections) and rewrites each
#   ProbeResult to add the current thermal offset to `bed_z`. Both G28 Z
#   and BED_MESH_CALIBRATE go through this hook, so both get the
#   correction with one subscription.
```

The receipt is `probe.py:366`, and the comment makes a *second* verifiable claim: that
`axis_twist_compensation` rides the same hook. Both check out. First the hook itself,
verbatim from `reference/klipper/klippy/extras/probe.py:363-368` (lead-in shows it fires
right after the probe result is pulled):

```python
            raise self.printer.command_error(reason)
        # Allow axis_twist_compensation to update results
        results = [epos]
        self.printer.send_event("probe:update_results", results)
        epos = results[0]
```

Line 366 is the `send_event`. Read what it tells you — this is the contract the
subscription depends on, and it is unusually rich:

- **The event is named `"probe:update_results"`**, fired by `probe.py` itself.
- **The upstream comment on line 364 — `# Allow axis_twist_compensation to update results`
  — literally documents the extension intent.** This event exists *so that* extras can
  mutate probe results. You are not abusing an internal; you are using a published seam.
- **The payload is a one-element *mutable list* `results = [epos]`, and upstream reads it
  back: `epos = results[0]` on line 367.** This is the key contract: subscribers mutate the
  list **in place**, and the host picks up the change. A subscriber that *returns* a new
  value, or replaces the local instead of `poslist[i] = ...`, would have no effect — the
  host re-reads `results[0]`, not your return value.

Now confirm the "same hook" claim — `reference/klipper/klippy/extras/axis_twist_compensation.py:48-54`:

```python
        # setup calibrater
        self.calibrater = Calibrater(self, config)
        # register events
        self.printer.register_event_handler("probe:update_results",
                                            self._update_z_compensation_value)

    def _update_z_compensation_value(self, poslist):
```

Upstream `axis_twist_compensation` subscribes the *same* event with a handler named
`_update_z_compensation_value`. Look back at the port: its handler is registered at
`load_cell_thermal_comp.py:127-128` and is *also* named `_update_z_compensation_value`. The
port deliberately mirrors the upstream prior-art module method-for-method — which is both a
correctness argument (if it's good enough for stock Klipper's twist comp, the mechanism is
sound) and a maintenance argument (a reader who knows `axis_twist_compensation` recognizes
this instantly).

Here is the port's handler, verbatim from `load_cell_thermal_comp.py:132-141`:

```python
    # ------------------------------------------------------------------ probe hook
    def _update_z_compensation_value(self, poslist):
        comp = self.get_z_now_comp()
        if comp == 0.0 or not poslist:
            return
        for i in range(len(poslist)):
            pos = poslist[i]
            poslist[i] = manual_probe.ProbeResult(
                pos.bed_x, pos.bed_y, pos.bed_z + comp,
                pos.test_x, pos.test_y, pos.test_z)
```

Landmarks, each tied to the verified contract from `probe.py:366`:

1. **Mutates `poslist` *in place* (`poslist[i] = ...`).** This is the whole reason the
   hook works — it honors the "host re-reads `results[0]`" contract you read on
   `probe.py:367`. The port does not `return` a value; it edits the list the host handed it.
2. **Early-out on `comp == 0.0 or not poslist`.** A zero offset or empty list means no work
   — the handler is a no-op when there's nothing to do, so subscribing it costs essentially
   nothing on every probe when thermal comp is idle.
3. **Builds a fresh `ProbeResult` rather than mutating the namedtuple.** `ProbeResult` is a
   `namedtuple` (imported from `manual_probe`, line 40) and namedtuples are immutable, so the
   only way to "change `bed_z`" is to construct a new one with `bed_z + comp` and slot it
   back. That this is the *upstream* result type, reused unchanged, is itself a kind of hook
   fidelity.

The payoff of choosing an event over a wrap: **one subscription covers two code paths.** The
header's claim "Both G28 Z and BED_MESH_CALIBRATE go through this hook" is true precisely
because `probe.py`'s `send_event` sits on the common probe path both commands funnel through.
A monkeypatch would have needed two (or more) wraps; the event needed one register call.

---

## 6. Worked example D — `load_cell_pa_tune` reuses `get_collector()` (pure API, no patch)

The best hook is the one that isn't a hook at all — you just *call a public method the host
already exposes*, and add nothing to the host. The pressure-advance tuner needs a
time-bounded stream of load-cell samples during an extrusion move. Upstream `load_cell`
already provides exactly that, via `get_collector()`. So `pa_tune` adds **no MCU driver, no
patch, no wrap** — it consumes the existing stream.

The header is blunt about it (`mainline_klipper/klippy/extras/load_cell_pa_tune.py:9-12`):

```python
# one that minimises the residual pressure overshoot at acceleration
# boundaries. The Creality firmware uses a similar regression but with
# MCU-side step-interval co-capture; this port performs the correlation
# entirely on the host using the standard `load_cell.get_collector()`
# sample stream — no extra MCU driver required.
```

And the cite is placed right where the dependency is taken,
`load_cell_pa_tune.py:128-138` (the `_connect` body, so you see the lookup it rides):

```python
    def _connect(self):
        try:
            self.extruder = self.printer.lookup_object("extruder")
        except Exception as e:
            raise self.printer.config_error(
                "load_cell_pa_tune: [extruder] section required") from e
        # The load_cell object exposes `get_collector()` for time-bounded
        # sample collection (verified at load_cell.py:512). We use that
        # instead of subscribing directly to the sensor.
        self.load_cell = self.printer.lookup_object(
            "load_cell " + self.load_cell_name, None) \
            or self.printer.lookup_object("load_cell", None)
```

The receipt is `load_cell.py:512`. Confirm it,
`reference/klipper/klippy/extras/load_cell.py:508-512` (lead-in shows it among the other
public getters on `LoadCell`):

```python
    def get_counts_per_gram(self):
        return self.counts_per_gram

    def get_collector(self):
        return LoadCellSampleCollector(self.printer, self)
```

Line 512 is `return LoadCellSampleCollector(self.printer, self)`. The cite verifies the
method exists, is public (no leading underscore, sits among `get_*` getters), takes no
arguments, and returns a `LoadCellSampleCollector` — whose `start_collecting` /
`collect_until` / `stop_collecting` interface the port then uses
(`load_cell_pa_tune.py:162-176`, `291-299`). Because this is *pure reuse of a documented
return type*, there is **no monkeypatch and therefore no `_installed` guard and no
try/except-around-orig** — there is nothing to install and nothing of the host's to protect.
The only guard needed is the `or ... lookup_object("load_cell", None)` fallback and the
`None`-check that follows (lines 135-138), which downgrades the whole feature to a logged
no-op if no `[load_cell]` is configured.

This is the lightest possible attachment, and it is *also* where the port honestly admits
its largest divergence. The class-level `NOTE` (`load_cell_pa_tune.py:54-71`) records that
Creality's `AUTO_APAX` (`FUN_0011a248`, the 27,874-line function from Volume 401) is a
**bisection search** with an MCU-side waveform pipeline, while the port is a host-only
linear sweep — and tells you to bench-validate before adopting. **Reusing a clean public API
keeps the port simple and patch-free, at the cost of not reproducing the MCU-side
co-capture.** That trade is stated, not hidden — the same divergence-honesty discipline from
Chapter 1's INFERRED grading, carried into the port.

---

## 7. The cite-as-receipt, made literal: the pinned upstream tree

The chapter keeps calling the `file:line` cites "verification receipts that survive a
version bump." That phrase is concrete in this repo, not metaphorical. The cites verify
against a **pinned upstream Klipper checkout** at `reference/klipper/`, and that checkout
has an exact commit:

```text
$ git -C reference/klipper log -1 --format='%H %ci %s'
b7c0329f1dcc159bb20148afa65b113a34c51efa 2026-05-27 14:46:19 -0400 homing: Fix missing variable declaration in _do_home_rails()
```

So "verified at `bed_mesh.py:137`" means, precisely: *at upstream commit `b7c0329f`,
`klippy/extras/bed_mesh.py` line 137 is `def set_mesh(self, mesh):`* — and §3a–§6 just
confirmed all four cites against that tree. The receipts are exact and re-checkable.

This is what makes the version-bump check mechanical. When upstream advances past
`b7c0329f`, you don't re-audit the whole port; you re-open the four cited lines:

| Port | Cited symbol | Cited line | Still valid at `b7c0329f`? |
|---|---|---|---|
| `bed_mesh_fall_comp` | `def set_mesh(self, mesh):` | `bed_mesh.py:137` | yes (§3a) |
| `load_cell_outlier_check` | `def probe_finalize(self, positions):` | `bed_mesh.py:654` | yes (§4) |
| `load_cell_thermal_comp` | `send_event("probe:update_results", results)` | `probe.py:366` | yes (§5) |
| `load_cell_pa_tune` | `def get_collector(self):` | `load_cell.py:512` | yes (§6) |

If a future bump shifts `set_mesh` to a different line, the *cite* is now stale — but the
`hasattr(bed_mesh, "set_mesh")` guard (§3b) means the port still degrades safely while you
update the receipt. If a bump *renames* `set_mesh`, the `hasattr` returns `False`, the port
disables itself with a log line, and the stale cite is your map to *where* to go re-derive
the new seam. **The cite tells you where you verified; the guard tells you what happens when
that verification expires. A re-implementation needs both.**

---

## 8. Diagram — the port-to-upstream wiring map

Each port is a wrapper (or subscriber, or caller) around a *named* upstream hook; every
arrow is annotated with the verified upstream `file:line` and the hook *kind*. Read the
diagram as the version-bump checklist made visual: the four annotated arrows are the four
receipts you re-check on every upstream bump.

```{mermaid}
flowchart LR
  subgraph UP["Upstream Klipper — stock, unforked (pinned @ b7c0329f)"]
    direction TB
    SM["BedMesh.set_mesh(mesh)<br/>bed_mesh.py:137"]
    PF["BedMeshCalibrate.probe_finalize(positions)<br/>bed_mesh.py:654<br/>(reached via bed_mesh.bmc — bed_mesh.py:93)"]
    EV["probe.send_event('probe:update_results', results)<br/>probe.py:366<br/>(documented extension seam)"]
    GC["LoadCell.get_collector()<br/>load_cell.py:512"]
    ATC["axis_twist_compensation<br/>(stock; rides the SAME event)<br/>axis_twist_compensation.py:51"]
  end

  subgraph PORT["K2 Plus feature extras — clean-host, opt-in"]
    direction TB
    FC["bed_mesh_fall_comp"]
    OC["load_cell_outlier_check"]
    TC["load_cell_thermal_comp"]
    PA["load_cell_pa_tune"]
  end

  FC -- "WRAP (pre): apply sag, then orig<br/>verified bed_mesh.py:137" --> SM
  OC -- "WRAP (post): orig, then reprobe<br/>verified bed_mesh.py:654" --> PF
  TC -- "SUBSCRIBE: mutate poslist in place<br/>verified probe.py:366" --> EV
  ATC -. "same hook, prior art" .-> EV
  PA -- "CALL: reuse public API, no patch<br/>verified load_cell.py:512" --> GC

  EV -. "fires on BOTH G28 Z and BED_MESH_CALIBRATE<br/>⇒ one subscription covers both" .-> PF

  style UP fill:#0b1f2a,color:#fff
  style FC fill:#882255,color:#fff
  style OC fill:#882255,color:#fff
  style TC fill:#117733,color:#fff
  style PA fill:#0b6,color:#fff
```

Three things the map encodes that prose alone wouldn't:

1. **Every arrow carries its receipt.** No port depends on an upstream symbol without an
   annotated `file:line`. That is the auditable invariant: walk the arrows, re-open the
   lines, done.
2. **Hook *kind* is visible by color and verb.** The two magenta `WRAP` arrows are the
   fragile monkeypatches (heaviest guards); the green `SUBSCRIBE` and `CALL` are the
   safer kinds. The order-of-preference from §2 is literally the color gradient.
3. **Shared seams are drawn shared.** The dotted `axis_twist_compensation → EV` arrow shows
   stock Klipper riding the *same* event as `thermal_comp` — the evidence that this seam is
   a sanctioned extension point, not a discovered internal.

---

## 9. Recreate-anywhere recipe

The host is Klipper here; the *move* is host-agnostic. To re-implement a proprietary
subsystem as a clean-host extension:

1. **Decompose the subsystem into discrete behaviours** (Volume 401 work). One module per
   behaviour, not one mega-module. (K2 Plus: sag comp, outlier reject, thermal comp, PA tune
   — four modules, four hooks.)
2. **For each behaviour, find the *seam* — the point in the host's pipeline where the
   proprietary code attached.** Read the decompiled proprietary entry point to its tail and
   ask *what host entry point does it ultimately call into?* (Creality's
   `cmd_BED_MESH_CALIBRATE` ends in a mesh install ⇒ the seam is `set_mesh`.) The seam is the
   observable boundary between "their code" and "the host."
3. **Pick the *highest hook kind* the host offers at that seam** (§2 order): public-API
   reuse > documented event > method wrap. Drop down only when forced. Prefer seams the host
   *advertises* for extension (a `send_event`, a documented callback) over internals you
   discovered.
4. **Open the host's *own source* and verify the symbol** — name, arity, mutability
   contract, nullability, return type. Record the exact `file:line` (and, if you can, the
   pinned commit) as a comment *at the dependency site*. This is the receipt. Do not assume
   the signature; read it (§3a's three facts off one excerpt).
5. **Attach with guards proportional to the kind:**
   - *Late-bind* on the host's "fully assembled" event, never at import (§3b landmark 1).
   - *Graceful-disable* if the host object/section is absent (`lookup_object(..., None)`).
   - For wraps: `hasattr` **version guard** + `_installed` **idempotence guard** +
     **capture-before-replace** + **try/except isolation that still calls the original**
     (§3b landmarks 3–6). For sub-object hops, guard *every link* of the navigation (§4).
   - Decide *pre*- vs *post*-wrap by what host state your code needs (§4); reproduce the
     proprietary orchestration *order* with the relative timing of your hooks.
6. **State the divergence honestly** where the port doesn't reproduce the original exactly
   (§6's `NOTE`), and carry the Chapter-1 grade with it.
7. **Make the version-bump check a checklist** (§7 table): one row per receipt; on every
   upstream update, re-open each cited line and confirm the symbol's shape.

**What changes off-target.** A different host gives different hook *mechanics* but the same
*kinds*. A C/C++ host: the safest hook is a registered *callback / plugin vtable* the host
exports; the wrap-equivalent is overwriting a function pointer in a dispatch table (and the
"capture-before-replace" rule becomes "save the old pointer, chain to it"). A browser
extension: the documented `chrome.*` event APIs are the `send_event` analog; DOM monkeypatching
is the fragile wrap. A game mod: the engine's modding event bus is the high hook; detour/inline
hooks on internal functions are the low one. The *cite-the-source* discipline is invariant: a
callback you register against an exported header is a `file:line` you verified; a detour onto
an internal you found by RE is a *much* weaker receipt and needs a far heavier version guard —
because the host never promised that internal would stay put.

---

## 10. Pitfalls

- **Forking the host instead of attaching to it.** *Symptom:* your "port" is a patched
  `bed_mesh.py` you have to re-merge on every upstream release. *Fix:* find the seam and
  attach a separate module; the K2 Plus core touches `load_cell.py`'s sensor registry
  *without source patches* (`deliverables/prtouch_v3.md:344-345`), and the four feature
  extras add zero upstream lines. If you're editing an upstream file, you missed a hook.
- **Citing a symbol you assumed instead of one you read.** *Symptom:* a comment says
  "verified at `foo.py:200`" but line 200 is a blank line, or `set_mesh` actually takes two
  args. *Fix:* the cite is only a receipt if you *opened that line* — §3a's three facts all
  came off the verbatim excerpt, not from memory. An unchecked cite is worse than none; it
  invites false confidence.
- **Wrapping without try/except isolation around *your* code.** *Symptom:* a bug in your
  compensation math throws, the original `set_mesh` never runs, the mesh never installs, and
  homing hangs. *Fix:* the §3b pattern — your code inside the `try`, `orig(...)` outside it,
  so failure degrades to "no enhancement," never "host broken."
- **Wrapping without the `_installed` idempotence guard.** *Symptom:* after a
  restart-in-place, corrections double-apply, or wrappers stack so deep you blow the stack.
  *Fix:* the boolean flag; install exactly once.
- **Subscribing to a mutable-payload event but *returning* a value instead of mutating in
  place.** *Symptom:* `probe:update_results` handler runs (you see the log) but the offset
  never lands. *Fix:* read the host's read-back — `probe.py:367` does `epos = results[0]`, so
  you must do `poslist[i] = ...`, never `return`. The mutability contract is *on the cited
  line*; that's why you read it.
- **Late-binding failures: hooking at import time.** *Symptom:* the hook "silently does
  nothing" because the target object didn't exist yet, or your module loaded first. *Fix:*
  register on the host's assembled-state event (`klippy:connect`) and do the wrap there.
- **Reaching through an internal without guarding the path.** *Symptom:* an upstream refactor
  moves `probe_finalize` off `bmc`, and the port `AttributeError`s on `bed_mesh.bmc`. *Fix:*
  §4's two-hop guards — `hasattr(bed_mesh, "bmc")` *and* `hasattr(bmc, "probe_finalize")`;
  every link you traverse is a dependency.

---

## 11. Exercise

Use only files in this repo; cite line numbers as you go.

1. **Re-verify a receipt against the pinned tree.** Open
   `reference/klipper/klippy/extras/bed_mesh.py` at line 137 and confirm it still reads
   `def set_mesh(self, mesh):` — matching the `(verified at bed_mesh.py:137)` cite in
   `bed_mesh_fall_comp.py:39`. Then confirm the commit you verified against with
   `git -C reference/klipper log -1 --format='%H'` (expect `b7c0329f…`, §7). You have now
   re-issued the receipt.

2. **Design the smallest breaking change — and watch the guards catch it.** Describe the
   *smallest* upstream edit that would silently break the `set_mesh` wrap. (Answer sketch: a
   rename — `set_mesh` → `commit_mesh` — or an arity change — `set_mesh(self, mesh,
   profile_name)`.) Then trace, line by line in `bed_mesh_fall_comp.py:107-121`, what each
   change does to the port:
   - *Rename:* `hasattr(bed_mesh, "set_mesh")` (line 107) is now `False` ⇒ the port `return`s,
     never installs, logs nothing harmful. Safe-fail. The stale cite at `bed_mesh.py:137` is
     your map to go re-derive `commit_mesh`.
   - *Arity change:* `hasattr` is still `True` (the name exists), so the wrap installs — but
     now `wrapped_set_mesh(mesh)` has the *wrong* arity and the *upstream caller* passes two
     args ⇒ `TypeError` at probe time. **Which guard fails to catch this, and why?** (Answer:
     `hasattr` only checks *existence*, not *signature* — arity drift is the one class of
     change the guards *don't* catch, which is exactly why the `file:line` cite, re-checked on
     each bump, is the real defense. The guard handles rename/removal; the receipt handles
     signature drift.)

3. **Spot a hook the diagram doesn't draw.** `load_cell_thermal_comp` registers a *second*
   event handler besides `probe:update_results`. Find it in
   `load_cell_thermal_comp.py:129-130`, name the event, and explain in one sentence what
   state it captures and why the thermal math (`get_z_now_comp`, lines 154-174) needs it.
   (Hint: the offset is *relative to the temperature at last G28 Z*.) Then ask: is this a
   documented event seam or an internal — and what would you cite to verify it?

4. **Grade a divergence.** Re-read the `pa_tune` class `NOTE`
   (`load_cell_pa_tune.py:54-71`). Using Chapter 1's CONFIRMED/INFERRED/HYPOTHESIS grades,
   classify the claim "Creality's `AUTO_APAX` is a bisection, not a linear sweep." Which
   evidence classes support it (cite the workflow-findings section the NOTE points to)? Then
   argue: does choosing the *clean public-API* hook (`get_collector()`) over reproducing the
   MCU-side co-capture make the divergence *bigger* or just *more honest*? (There is a
   defensible answer each way — the point is to make the trade explicit, as §6 does.)

> **Checkpoint:** you can now re-implement a proprietary subsystem as a clean-host extension
> by decomposing it into behaviours, finding the highest-kind hook the host offers at each
> seam, verifying every upstream symbol against the host's own source with a `file:line`
> receipt, and guarding each attachment in proportion to its fragility — so the port stays
> patch-free, fails invisibly, and ships a version-bump checklist instead of a guess. Next
> chapter: turning these receipts and divergence grades into the bench-validation plan that
> settles what the binary alone could not.
