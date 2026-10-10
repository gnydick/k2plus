
## FILED 2026-10-10T02:26:32Z SPEC 4f3579f9-89e8-4261-ac1f-4e25cecd4219

SPEC: 

<pasted_content id="0d04">
    - Code-address normalization. On ARM that is the Thumb bit.                                                                                                                                                                                                                                                 
      - Default image base.                                                                                                                                                                                                                                                                                       
      - Raw-image entry seeding.                                                                                                                                                                                                                                                                                  
      - Calling convention.                                                                                                                                                                                                                                                                                       
  - The contract between them.                                                                                                                                                                                                                                                                                    
    - A capability may ask only questions on that list.                                                                                                                                                                                                                                                           
    - A profile that cannot answer says "unsupported". The capability then stops and reports it.                                                                                                                                                                                                                  
    - It never falls back to a guess.
</pasted_content id="0d04">

disposition: filed → docs/dictated-specs/re-plugin.md § Architecture profile contract

## FILED 2026-10-10T02:28:53Z SPEC 4f3579f9-89e8-4261-ac1f-4e25cecd4219

SPEC: 

<pasted_content id="0d04">
SPEC: Design section 1: the two layers

- Capability layer.
  - One unit per capability: triage, function map, decompile, callers, string xrefs, data xrefs, thunk map, guard analysis, immediate scan, relocation-table recovery, entry seeding, annotation.
  - Each declares its inputs, its outputs and its steps.
  - It contains no ARM, x86 or RISC-V knowledge.
- Architecture layer.
  - One profile per architecture.
  - Every profile answers the same fixed list of questions.
  - The list, taken from where ARM is hard-wired today:
    - Ghidra language ID and analyzer options.
    - Pointer size and endianness.
    - ELF class, and REL or RELA.
    - Relative-relocation type.
    - Code-address normalization. On ARM that is the Thumb bit.
    - Default image base.
    - Raw-image entry seeding.
    - Calling convention.
- The contract between them.
  - A capability may ask only questions on that list.
  - A profile that cannot answer says "unsupported". The capability then stops and reports it.
  - It never falls back to a guess.

Your example, in this design

- Capability "function map": import the binary, run one Ghidra script, write name and address pairs.
- The profile supplies the language ID, the analyzer options and the address normalization.
- The script and the steps are the same for x86-64, ARM and ARM64. Only the profile differs.

What this buys

- Adding an architecture touches the architecture layer only.
- Adding a capability touches the capability layer only.
- The test grid is capabilities across architectures. Every cell is either a passing fixture test or a recorded "unsupported".
</pasted_content id="0d04">

disposition: filed → docs/dictated-specs/re-plugin.md § Architecture profile contract
