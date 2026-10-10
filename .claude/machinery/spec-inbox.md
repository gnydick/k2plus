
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
