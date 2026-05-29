# RE 101 · Chapter 12 — Two First-Contact Gotchas: Address Spaces and Text Encoding

> **Objective.** After this chapter you can avoid the two *silent* first-contact errors
> that quietly destroy real findings: (1) **address-space confusion** — treating a file
> offset, an ELF virtual address, a tool-rebased address, and a pre-link relocatable `.o`
> offset as if they were the same number; and (2) **text-encoding loss** — decoding
> extracted strings carelessly so that non-ASCII bytes either crash your tool or silently
> shift every length and count downstream. You will learn to always know *which space* a
> number is in (and to record both when a tool rebases), and to decode strings
> **deterministically** so addresses and counts stay exact.

---

## 1. Concept — two errors that never throw

Having mined the readable sibling in Ch. 11, we close the readable-layer pass by retiring
two errors that corrupt findings *silently*. Chapter 1 taught the discipline that catches
*wrong readings*: count your independent sources, label the claim, refute it loudly when a
higher-authority source disagrees. That machinery assumes the failure is **loud** — a
claim someone can challenge. This chapter is about a different, nastier class of failure:
the kind that produces no exception, no error message, no obviously-wrong output. Your script runs. The table looks fine. And it is
quietly, structurally **off** — by a fixed offset, or by one entry, or by a shifted length
— in a way that no amount of re-reading the *logic* will reveal, because the logic is
correct and the *number space* it operates in is wrong.

There are two of these, and they bite on first contact with almost every binary:

**(1) Address-space confusion.** The same physical byte of a file lives at *different
numbers* depending on what coordinate system you mean:

- its **file offset** — how far into the file-on-disk the byte is (what `xxd -s` wants);
- its **ELF virtual address** (vaddr) — where the loader maps that byte in the process's
  address space (what the section headers and relocations are stated in);
- a **tool-rebased address** — what your disassembler *displays*, after applying its own
  image base (Ghidra adds `+0x10000` by default for an object with base 0);
- a **pre-link relocatable `.o` offset** — for an unlinked object file, an address is an
  offset *inside that one object*, not the final flash/load address it will get after the
  linker places it.

These are not interchangeable. A number is meaningless until you say which space it's in.
Paste a vaddr where the tool wanted its rebased form and you land on unrelated code —
then "confirm" your claim against the wrong function. The fix is a discipline, not a tool:
**always know which space a number is in before you act on it, and when a tool rebases,
record both numbers.**

**(2) Text-encoding loss.** Extracted strings are *bytes*, not text. When some of those
bytes are ≥ `0x80` — here, Chinese error messages embedded in Creality's firmware — the
moment you decode them you make a choice, and the careless choices fail silently:

- **Strict UTF-8** *crashes* on a lone high byte or a sequence truncated at a section /
  zlib boundary (`UnicodeDecodeError`), aborting the whole extraction.
- **Strict UTF-8 that happens to succeed** *collapses* each multi-byte character into one
  Python character — so the decoded string's length no longer equals the byte count, and
  every offset/length you compute against it is now shifted.

Either way you've corrupted the very lengths and counts your analysis depends on. The fix
is to decode **deterministically**: map every byte ≥ `0x80` to a single placeholder so the
result is exactly **one character per byte**. Lengths and offsets stay exact; the table
stays clean; nothing crashes. In Python that one move is `b.decode("ascii", "replace")`.

Both gotchas share a root cause: a number or a length that *looks* right but is measured
in the wrong unit. The rest of this chapter shows both, on the real K2 Plus artifacts,
with the exact text the project uses to defend against them.

---

## 2. The four address spaces, named

Before any worked example, fix the vocabulary. For our spine there are **four** coordinate
systems a single byte can be quoted in. Three apply to the host `.so`; the fourth is the
one that trips people on the *MCU* object.

| # | Space | What it counts | Who states numbers in it |
|---|---|---|---|
| 1 | **File offset** | bytes from the start of the file on disk | `xxd -s OFF`, `dd skip=`, a hex editor's left gutter |
| 2 | **ELF vaddr** | address the loader maps the byte to in the process image | section headers, `.rel.dyn` `r_offset`, `readelf` |
| 3 | **Tool-rebased** | vaddr **+ the tool's image base** | what Ghidra *displays* (`DAT_`, `FUN_`); base `+0x10000` here |
| 4 | **`.o` relocatable offset** | offset *inside one unlinked object* (no final placement yet) | a `.o` before the linker runs; the GD32 MCU object |

Spaces 2 and 3 are the headline pair for the host `.so` and got a full pitfall section in
RE 301 (§7 of the name-recovery chapter): Ghidra rebases by `+0x10000`, so the entry whose
ELF vaddr is `0x0014df9c` is `DAT_0015df9c` *in Ghidra*. Space 1 (file offset) is what you
need the moment you stop trusting the tool and go read the raw bytes yourself with a hex
editor — and it differs from the vaddr by the section's `vaddr - fileoff` skew.

Space 4 is the subtle one, and the prtouch_v3 deliverable calls it out explicitly because
the **MCU firmware was reversed from a `.o`, not a final image.** That is the next section.

---

## 3. Worked example A — the MCU `.o` is pre-link: addresses are *not* flash

The single most important sentence in the prtouch_v3 deliverable's Evidence key, for this
chapter, is the caveat attached to the `[GH]` tag — the first-party Ghidra decomp of the
MCU object. Read it in full, with the whole `[GH]` entry around it for bearings, verbatim
from `deliverables/prtouch_v3.md:14-19`:

```text
**Evidence key** (files under `evidence/` unless noted):
- `[GH]` first-party Ghidra decomp of `binaries/prtouch_v3.o` →
  `evidence/2026-05-27_ghidra_prtouch_v3/<fn>@<addr>.c` (run log: `..._ghidra_prtouch_v3.log`).
  Addresses are **offsets inside the relocatable `.o`** (Ghidra image base 0x10000), **not**
  absolute MCU flash addresses (the `.o` is pre-link).
```

Two distinct claims are packed into that one caveat, and they are *both* address-space
facts:

1. **The numbers are `.o`-relative offsets** (space 4), *not* the absolute flash addresses
   the GD32 will execute from after the linker places the object. A `.o` is an unlinked
   translation unit; the linker has not yet assigned it a final load address, so every
   address Ghidra shows is "how far into *this object*," not "where in flash."
2. **Ghidra has additionally rebased by `+0x10000`** (space 3 layered on top of space 4).
   So a number you read off a decomp filename is a `.o` offset *plus* `0x10000`.

You can *see* both facts in the evidence on disk. The decomp files are named
`<function>@<address>.c`, and the addresses are tiny — they cluster in the `0x0001xxxx`
range, exactly what "`.o` offset + Ghidra's `0x10000` base" predicts, and nowhere near a
GD32F303 flash address (which lives at `0x08000000`). A directory listing of the `[GH]`
output (real, abbreviated):

```text
command_config_prtouch_pres@000107dc.c
command_config_prtouch_step@00011014.c
command_start_prtouch_apax@00011304.c
command_stop_prtouch_apax@000113b4.c
__aeabi_fdiv@00014034.c
```

Open one and the same low address heads the file. Here is the top of
`command_config_prtouch_pres@000107dc.c` verbatim, with its prologue for orientation
(`evidence/2026-05-27_ghidra_prtouch_v3/command_config_prtouch_pres@000107dc.c:1-19`):

```c
/* command_config_prtouch_pres @ 000107dc */

/* WARNING: Unknown calling convention */

void command_config_prtouch_pres(uint32_t *args)

{
  uint8_t uVar1;
  uint uVar2;
  uint32_t uVar3;
  undefined4 uVar4;
  uint32_t uVar5;
  
  pr_pres.oid = *args;
  pr_pres.sen_cont = args[1] + 1;
  pr_pres.swp_in_pin.pin = gpio_in_setup((char)args[2],0);
  pr_pres.swp_out_pin.pin = gpio_out_setup((char)args[2],1);
  uVar2 = args[3];
  pr_pres.use_adcx = (uint32_t)(uVar2 == args[4]);
```

The header comment says `@ 000107dc`. **What does that number mean?** By the `[GH]` caveat:
it is the offset of `command_config_prtouch_pres` *inside the relocatable `.o`*, already
carrying Ghidra's `+0x10000` base. It is **not** the address you would set a breakpoint at
on the running GD32, and it is **not** comparable to an address you read from a final ELF
or a `.map` file. If you want the true flash address you must add the linker's placement of
this object's `.text` — which the `.o` alone does not tell you.

### What you would compute *wrong* if you ignored the caveat

Suppose you ignore it and treat `0x000107dc` as a flash address. Three concrete errors,
each silent:

- **You SSH to the printer to set an MCU breakpoint / read flash at `0x000107dc`.** On a
  GD32F303 that address is in the bottom of the address map (bootloader/aliased region),
  not your function — you'd be reading garbage and "confirming" nothing.
- **You compare it to a symbol from a *linked* image** (say a `.map` or a second firmware
  build) and conclude the function "moved" or "doesn't match," when the only difference is
  one number is a `.o` offset and the other is a placed flash address.
- **You subtract two such addresses to get a "distance in flash."** Inside one `.o` the
  *relative* distance happens to survive (both carry the same `+0x10000` and the same
  unplaced base, so it cancels) — but the moment one operand comes from a different space
  the subtraction is meaningless. The danger is that the intra-`.o` case *works*, which
  trains you to trust the cross-space case that doesn't.

The discipline that prevents all three is the caveat itself: the deliverable refuses to
quote a `[GH]` address without, once, stating the space it lives in. **A citation that
doesn't say which address space is half a citation** (Chapter 1, §5).

---

## 4. Worked example B — the host `.so` rebase, previewed at 101 level

The MCU `.o` shows space 4 (pre-link offsets). The host `.so` shows spaces 2↔3 (vaddr vs.
Ghidra rebase) — the same gotcha RE 301 spends a whole section on. You don't need the full
name-recovery machinery to *understand* it; you need to see the two-line rule and the
two-column habit it forces. Verbatim from
`course/RE-301-compiled-protections/03_name-recovery.md:336-349` — the §7 pitfall, with the
non-ASCII rule that closes it (which is §5–7 of *this* chapter):

```text
## 7. Pitfall — the address-space gotcha that "loses" your findings

We work in **raw ELF vaddrs**, but **Ghidra rebases the image by `+0x10000`** for
display. So the entry whose ELF `target` is `0x0014df9c` is `DAT_0015df9c` *in Ghidra*.
Paste the wrong one and you'll "lose" a global that's right in front of you. The script
emits **both** columns (`slot_ghidra` and `slot_elf`) for exactly this reason. Rule:
always know which address space a number is in before you act on it.

Other real pitfalls:

- **Length convention.** Cython 0.29.x stores `n = strlen`; Cython 3.x stores
  `n = strlen + 1` (the `sizeof`). Accept *both* or you drop half your entries. (We
  saw `n=39` for a 38-char string above — the `+1` convention.)
- **Non-ASCII bytes.** A few strings are Chinese error messages. Decode as ASCII with
  bytes ≥ 0x80 mapped to `?` — keeps the addresses/lengths exact and the table clean.
```

The 101-level takeaways, before you ever reach RE 301's relocation arithmetic:

- **The transform is `vaddr + 0x10000 → Ghidra display`.** ELF vaddr `0x0014df9c` is shown
  as `DAT_0015df9c`. The `+0x10000` is Ghidra's default image base for an image whose own
  base is 0. (Same constant we just saw on the MCU `.o` — that is not a coincidence; it is
  Ghidra's default base, applied to *both* artifacts.)
- **"Paste the wrong one and you'll *lose* a global that's right in front of you."** This
  is the silent failure made concrete: no error, you just navigate to `0x0014df9c` in
  Ghidra (which shows it as `0x0014df9c` belonging to *something else*, or as nothing) and
  conclude the name isn't there. It is — you typed it in the wrong space.
- **The defense is to emit *both* columns.** RE 301's extractor writes `slot_ghidra` *and*
  `slot_elf` for every row, so whichever space you later paste into, the right number is
  on the page. This is the single most important habit in this chapter: **whenever a tool
  rebases, record the raw and the rebased number side by side.** (The `slot_ghidra` /
  `slot_elf` columns are exactly that habit; you'll wield them for real in RE 301.)

Note the last bullet of that excerpt — *"Decode as ASCII with bytes ≥ 0x80 mapped to `?`"*
— is the bridge to the second half of this chapter. RE 301 states the rule in one line;
here we prove *why* it's the only safe choice.

---

## 5. Worked example C — the table whose count must stay exact

The encoding gotcha matters because of what it would silently break: a **count**. The MCU
firmware dictionary contains a table the host relies on — `static_string_id`, the map from
shutdown/error message text to its integer id. Extract the dict and look at that table. It
is the first line of `evidence/2026-05-28_noz_mcu_F008.dict.json:1` (one giant JSON line);
here is the `static_string_id` object, lifted verbatim from inside it:

```json
"static_string_id":{"Already finalized":12,"Can not set soft pwm cycle ticks while updates pending":24,"Can't add signal that is already active":29,"Can't assign oid":10,"Can't reset time when stepper active":26,"Command parser error":6,"Command request":7,"Invalid buttons retransmit count":35,"Invalid command":4,"Invalid count parameter":27,"Invalid move request size":13,"Invalid oid type":11,"Invalid spi config":31,"Invalid thermocouple chip type":33,"Max of 8 buttons":37,"Message encode error":5,"Missed scheduling of next digital out event":25,"Move queue overflow":14,"Not a valid ADC pin":44,"Not an input pin":40,"Rescheduled timer in the past":43,"Scheduled digital out event will exceed max_duration":23,"Set button past maximum button count":36,"Shutdown cleared when not shutdown":2,"Stepper too far in past":28,"The fan number is more than USR_EXTRAS_FAN_MAX":21,"The stepper number is more than USR_EXTRAS_Z_ALIGN_STEPPER_NUM":19,"Thermocouple reader fault":32,"alloc_chunk failed":16,"alloc_chunks failed":15,"args[1] is invalid":20,"config_reset only available when shutdown":8,"data is too long":38,"gpio initialize fail":42,"not an output pin":41,"noz0 ADC out of range":30,"oids already allocated":9,"query_finetuning speed and distance are invalid":17,"query_z_align speed and distance are invalid":18,"sentinel timer called":3,"tmcuart data too large":34,"update_digital_out not valid with active queue":22,"watchdog initialize fail":39}
```

Count them — there are exactly **43** entries (verified below). Note `"noz0 ADC out of
range":30` — a prtouch-specific load-cell error, the kind that on *other* Creality boards
is shipped as a localized (Chinese) string. **This** dict's entries all happen to be ASCII,
which is precisely what makes it a clean teaching baseline: if your decode ever changed
this count from 43, you'd know your decode — not the data — was the problem.

How the count is produced (real, reproduced):

```text
$ py -3 -c "import json; d=json.load(open('evidence/2026-05-28_noz_mcu_F008.dict.json')); ss=d['enumerations']['static_string_id']; print('static_string_id entry count:', len(ss)); print('version:', d['version']); print('MCU:', d['config']['MCU'])"
static_string_id entry count: 43
version: 1.1.0.48-293-g493f9a0f-dirty-20241220_143931-ubuntu1804
MCU: gd32f303xb
```

That `43` is the number this chapter's encoding drill must *not* disturb. The whole point
of decoding deterministically is that the count you get from the dict is a property of the
**firmware**, never an artifact of how your script turned bytes into text.

---

## 6. Worked example D — the deterministic safe-decode you already ran

Where does the dict come from? You inflate it out of the MCU `.bin` with
`scripts/extract_klipper_dict.py` — the extractor from RE 101's artifact-getting work. The
load-bearing line for *this* chapter is how it turns the inflated bytes into text *before*
it sniffs for JSON. Verbatim from `scripts/extract_klipper_dict.py:37-42`, with the inflate
loop above it for orientation:

```python
    if len(out) > 200:
        txt = out.decode("ascii", "replace")
        if txt[:1] == "{" or "commands" in txt:
            print("FOUND zlib dict at offset 0x%X -> %d bytes inflated" % (i, len(out)))
            best = txt
            break
```

`out` is the raw inflated bytes — possibly containing high bytes from a localized error
string sitting next to the JSON in the firmware blob. The decode is
`out.decode("ascii", "replace")`. That is the safe-decode pattern in its natural habitat:

- **It never raises.** The `"replace"` error handler maps every undecodable byte to the
  replacement character instead of throwing, so a single high byte anywhere in a 7 KB blob
  can't abort the extraction. (Contrast strict UTF-8 in §7, which *does* abort.)
- **It is exactly one character per byte.** `ascii` decodes bytes `0x00`–`0x7F`
  one-to-one and `"replace"` maps each byte `≥ 0x80` to exactly one `U+FFFD`. So
  `len(txt) == len(out)` *always* — the JSON brace at byte offset *k* is at string index
  *k*. The subsequent `txt[:1] == "{"` test and the `"commands" in txt` sniff therefore
  reason about the right positions.
- **It is deterministic.** Same bytes in, same string out, every run — which is what lets
  the count in §5 be reproducible (the RE 301 chapter's "byte-for-byte identical" rerun
  rests on the same property).

This is the move RE 301 stated in one line (*"Decode as ASCII with bytes ≥ 0x80 mapped to
`?`"* — §7 of the name-recovery chapter) made operational in the extractor you already ran. (RE 301 uses `?` as the
placeholder; the stdlib `"replace"` handler uses `U+FFFD`. Either works — the only
requirement is **one placeholder char per byte**, so the 1:1 length is preserved.)

---

## 7. Landmark walkthrough — the failure modes, reproduced

Why is `ascii`/`replace` the *only* safe choice and not just *a* choice? Because the
obvious alternative — "it's text, decode it as UTF-8" — fails in two distinct silent ways.
Here both are reproduced with real output. The buffers mimic what you actually hit:
non-ASCII bytes from a localized (Chinese) firmware string, sometimes truncated at a
section/zlib boundary, sometimes a lone high byte in a raw `.bin` scan.

```text
$ py -3 demo.py
len(raw)   = 16
len(trunc) = 15
ascii/replace raw   -> len 16  (bytes>=0x80 -> U+FFFD, count preserved)
ascii/replace trunc -> len 15
utf-8 strict trunc -> UnicodeDecodeError: 'utf-8' codec can't decode bytes in position 11-12: invalid continuation byte
utf-8 strict lone -> UnicodeDecodeError: 'utf-8' codec can't decode byte 0xb6 in position 9: invalid start byte
ascii/replace lone -> len 24 == len(bytes) 24  (1:1, addresses stay exact)
```

where `raw = b'{"msg":"\xe6\xb8\xa9\xe5\xba\xa6"}'` is a well-formed UTF-8 string
(温度, "temperature"), `trunc` is the same blob cut one byte short of a codepoint (as
happens at a zlib/section boundary), and `lone = b'noz0 ADC \xb6\xc8 out of range'` is an
ASCII message with two stray high bytes (a GBK fragment).

**Landmark 1 — strict UTF-8 *crashes* (the loud-but-fatal failure).** Both `trunc` and
`lone` raise `UnicodeDecodeError`. In a real extractor that exception is uncaught at the
decode site and **aborts the entire run** — you get *zero* entries, not 43. Worse, if you
"fix" it by wrapping the decode in a `try/except` that *skips* the blob, you've now
silently dropped the one section that contained your target string.

**Landmark 2 — strict UTF-8 that *succeeds* still shifts every length (the truly silent
failure).** This is the one that survives a casual code review, because nothing crashes:

```text
$ py -3 demo2.py
bytes          = 16
utf-8 chars    = 12   (2 multibyte chars collapse 6 bytes -> 2)
ascii/replace  = 16   (1 char per byte; positions == byte offsets)
```

The well-formed 16-**byte** buffer decodes to a 12-**character** Python string under
strict UTF-8, because the two 3-byte Chinese characters each collapse to one `str` element.
Now `len(decoded) = 12 ≠ 16 = len(bytes)`. Every index into that string is off by however
many multi-byte characters preceded it. If you'd located the JSON `}` by *byte* offset and
then sliced the *decoded string* at that index, you'd cut in the wrong place — and you'd
never see an error, just a slightly-wrong result. **This is exactly how an encoding bug
miscounts a table:** a `static_string_id` entry whose text contains a multi-byte character
would shift the apparent position of every following `"key":id` pair, and a position-based
parse would mis-associate ids — turning the honest `43` into `42` or a garbled map, with no
exception to warn you.

**Landmark 3 — `ascii`/`replace` is 1:1, always.** In *both* runs, the `ascii`/`replace`
length equals the byte length (16==16, 24==24). The replacement character costs exactly one
`str` element per offending byte, so character index *k* is always byte offset *k*. That
invariant — **decoded length == byte length** — is the whole reason addresses and counts
survive the decode. It is the property strict UTF-8 lacks (it can shrink the string) and
the property the `extract_klipper_dict.py` line in §6 was chosen to guarantee.

So the rule isn't aesthetic. `ascii`/`replace` is the choice that makes
`len(text) == len(bytes)` an *invariant*, which is what keeps the §5 count at a firmware-
determined `43` instead of a decode-determined accident.

---

## 8. Diagram — one byte, four coordinates; one string, two decodes

The top half traces a *single physical byte* of the host `.so` (the `target` field of a
string-tab entry, RE 301 §4) through all four address spaces, with the transform on each
arrow. The bottom half shows the same non-ASCII string decoded two ways: the careless path
loses the count, the deterministic path preserves it.

```{mermaid}
flowchart TB
  subgraph ADDR["One physical byte — four coordinates"]
    direction LR
    FOFF["① file offset<br/>0x...&nbsp;(disk byte)<br/>xxd -s / hex editor"]
    VADDR["② ELF vaddr<br/>0x0014df9c<br/>section hdrs, .rel.dyn"]
    GH["③ Ghidra-rebased<br/>0x0015df9c<br/>(what Ghidra DISPLAYS)"]
    OOFF["④ .o relocatable offset<br/>0x000107dc<br/>(pre-link; NOT flash)"]
    FOFF -->|"+ (vaddr - fileoff) section skew"| VADDR
    VADDR -->|"+ 0x10000  (Ghidra image base)"| GH
    OOFF -. "same +0x10000 base, but inside one unlinked .o;<br/>true flash = + linker placement (unknown from .o alone)" .-> GH
  end

  NOTE["Rule: a number is meaningless until you name its space.<br/>When a tool rebases, RECORD BOTH (slot_elf + slot_ghidra)."]
  ADDR --> NOTE

  subgraph ENC["One non-ASCII string — two decodes"]
    direction TB
    BYTES["raw bytes: 16<br/>b'...\\xe6\\xb8\\xa9\\xe5\\xba\\xa6...'<br/>(embedded Chinese msg)"]
    BYTES -->|"decode('utf-8')  (strict)"| UTF["CRASH on lone/truncated byte<br/>UnicodeDecodeError<br/>— or — collapses to 12 chars<br/>⇒ len != bytes ⇒ offsets SHIFT"]
    BYTES -->|"decode('ascii','replace')"| ASC["16 chars (1 per byte)<br/>bytes >=0x80 -> U+FFFD<br/>len == bytes ⇒ count EXACT (43)"]
  end

  NOTE -. "same disease: a length/number measured in the wrong unit" .-> ENC
```

The dotted edge between the two halves is the lesson: both gotchas are *the same disease* —
a number (an address, or a length/count) that looks right but is measured in the wrong unit
or shifted by an invisible transform. The cure is the same shape too: **name the unit, and
preserve it across the transform** (record both addresses; keep length == byte count).

---

## 9. Recreate-anywhere recipe

The K2 Plus specifics (Ghidra's `+0x10000`, a GD32 `.o`, Chinese strings) are incidental.
The two disciplines transfer to any target.

**For address spaces:**

1. **Enumerate the spaces your toolchain uses.** Always at least: file offset, ELF/PE
   vaddr (or section RVA on PE), and the disassembler's *displayed* address (its image
   base). Add a 4th if you're looking at a **pre-link object** (`.o`/`.obj`) or a
   **relocatable/PIE** image where displayed addresses are not final load addresses.
2. **Find each transform.** vaddr→file offset is `(vaddr - section.vaddr) + section.fileoff`
   (`readelf -S` / `objdump -h`). vaddr→tool-displayed is `vaddr + image_base` (Ghidra's is
   `0x10000` by default; IDA, Binary Ninja, radare2 may pick the file's own base — *check*,
   don't assume). For a `.o`, there *is* no vaddr→flash transform until you have the
   linker's `.map`.
3. **State the space in every citation.** Like the `[GH]` caveat: "addresses are `.o`
   offsets (Ghidra base 0x10000), not flash." A bare hex number in a writeup is a bug.
4. **When a tool rebases, emit both numbers.** Two columns (`slot_elf` + `slot_ghidra`), or
   a parenthetical (`0x0014df9c` ELF = `0x0015df9c` Ghidra). Whichever you later paste,
   the right one is on the page.

**For text encoding:**

5. **Decode bytes as `ascii` + a 1:1 error handler** (`"replace"`, or map ≥`0x80`→`?`)
   *before* any position/length-based logic. The invariant you're buying is
   `len(text) == len(bytes)`.
6. **Only decode "properly" (UTF-8/GBK/…) for human display**, on a copy, after the
   structural parse is done — never on the buffer whose offsets you still need.

**What changes off-target.** PE/COFF: RVAs are relative to `ImageBase` in the optional
header; "file offset" goes through the section table's `PointerToRawData`/`VirtualAddress`,
and `.obj` files are the same "pre-link offsets ≠ final addresses" trap as a `.o`. A
position-independent executable (PIE) `.so` *is* effectively pre-link for absolute
addresses — its real addresses are filled at load (RE 301's whole relocation method exists
because of this). Mach-O has its own `__TEXT`/`__DATA` segment VM addresses + a slide.
Encoding: a target full of Shift-JIS, GBK, or Latin-1 resources hits the identical trap;
the fix is identical — decode 1:1 first, interpret later. Big-endian or 16-bit-char
(UTF-16, common in PE resources/.NET `#US`) changes the *byte→char* ratio, so reason in
**bytes** for offsets regardless of the apparent character count.

---

## 10. Pitfalls

- **Quoting an address with no space attached.** Symptom: a reader navigates to your hex
  number and lands on unrelated code, or you set an MCU breakpoint at a `.o` offset and
  read garbage. Fix: every address carries its space (Evidence-key caveat style); emit both
  raw and tool-rebased when they differ.
- **Assuming the disassembler's base is 0.** Ghidra adds `+0x10000`; other tools differ.
  Symptom: a consistent `0x10000`-sized "miss" between your script's numbers and Ghidra's.
  Fix: confirm the image base in the tool once, write it down, apply it everywhere.
- **Treating a `.o`/`.obj` address as a load address.** Symptom: cross-build comparisons
  show functions "moved," or a flash read at the address returns nothing. Fix: remember
  pre-link offsets need the linker's placement to become flash addresses; the `.o` alone
  cannot give you that (the `[GH]` caveat).
- **`bytes.decode("utf-8")` on extracted data.** Symptom A (loud): `UnicodeDecodeError`
  aborts the run on a lone/truncated high byte → zero output. Symptom B (silent): it
  succeeds but `len(decoded) < len(bytes)`, shifting every offset and miscounting a table.
  Fix: `decode("ascii", "replace")` (1:1) before any offset/length logic.
- **"Fixing" the crash by skipping the blob.** Wrapping a strict decode in
  `try/except: continue` makes the crash quiet by *dropping data* — often the exact section
  that held your target string. Fix: don't skip; decode 1:1 so nothing is dropped.
- **Counting characters where you meant bytes.** Symptom: an offset computed against a
  decoded string is off by the number of multi-byte chars before it. Fix: compute offsets
  in bytes; if you must work in the decoded string, guarantee 1:1 first.

---

## 11. Exercise

Use only files already in this repo; do not flash or command the device.

1. **Quote the address-space caveat and explain the error it prevents.** From
   `deliverables/prtouch_v3.md`, copy the exact sentence in the `[GH]` Evidence-key entry
   that tells you `prtouch_v3.o` addresses are `.o`-relative and **not** flash addresses
   (it is at `:16-18`). Then, in two or three sentences, state precisely what you would
   compute *wrong* if you ignored it — pick one of the §3 errors (breakpoint at the wrong
   physical address; a false "function moved" conclusion across a linked image; a
   meaningless cross-space subtraction) and trace why it produces no visible error.
2. **The encoding drill — keep the count exact.** Extract the MCU dict and count the table:
   ```text
   py -3 -c "import json; d=json.load(open('evidence/2026-05-28_noz_mcu_F008.dict.json')); print(len(d['enumerations']['static_string_id']))"
   ```
   You should get **43**. Now reproduce the failure: take a small `bytes` buffer with a
   non-ASCII run (e.g. `b'noz0 ADC \xb6\xc8 out of range'`, or a well-formed UTF-8 Chinese
   string truncated one byte short), and decode it three ways — `decode("utf-8")` (strict),
   `decode("utf-8")` on the *truncated* buffer, and `decode("ascii","replace")`. Record:
   which one raises; which one returns a string whose `len` is *less than* the byte count;
   and which one returns `len == len(bytes)`. Write the one-sentence reason `ascii`/
   `replace` is the choice that keeps the `43` a property of the firmware and not of your
   decoder. (Hint: the answer is the invariant from §7, Landmark 3.)
3. **Emit both columns yourself.** Pick any ELF vaddr you like (e.g. `0x0014df9c` from RE
   301 §4) and write the one-line transform that produces its Ghidra-displayed form, and
   the inverse. Then state: if a colleague hands you a bare `0x0015df9c` with no context,
   what are the *two* things you must ask before you can act on it? (Answer: which tool /
   image base produced it, and whether the underlying image is pre-link.)
4. **Generalize off-target.** Take any binary on your machine. Run `readelf -h` (or
   `dumpbin /headers` on Windows) and find its image base / entry point. Name the four
   address spaces *that* binary has, and the transform between file offset and vaddr for its
   `.text` (from `readelf -S`). Then `xxd` 16 bytes at a vaddr of your choice by first
   converting it to a file offset — and confirm you landed where you meant to.

> **Checkpoint.** You can now name the four address spaces a single byte can live in
> (file offset, ELF vaddr, tool-rebased, pre-link `.o` offset), state which one any number
> belongs to before acting on it, and record both raw and rebased forms when a tool rebases
> — the `slot_elf`/`slot_ghidra` habit you'll use in RE 301. And you can decode extracted
> strings *deterministically* (`ascii`/`replace`, one char per byte) so non-ASCII firmware
> messages neither crash your tools nor silently shift the lengths and counts your analysis
> depends on. Two silent first-contact errors, retired. Next chapter: the capstone synthesis
> (Ch. 13) — assembling the whole readable-layer pass into a single first-contact map, the
> work order RE 201 then opens the ELF against.
