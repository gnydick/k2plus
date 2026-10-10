# Reverse-engineering plugin

## Architecture profile contract

Dictated 2026-10-09 (Gabe). The dictated text began partway through the profile's question list; only the dictated items are recorded here.

- The plugin has a capability layer and an architecture layer.
- One profile exists per architecture.
- Every profile answers the same fixed list of questions.
- Dictated items on that list:
  - Code-address normalization. On ARM that is the Thumb bit.
  - Default image base.
  - Raw-image entry seeding.
  - Calling convention.
- The contract between the two layers:
  - A capability may ask only questions on that list.
  - A profile that cannot answer says "unsupported".
  - The capability then stops and reports it.
  - It never falls back to a guess.
