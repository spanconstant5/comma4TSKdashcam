# Agent handoff: `test` first-time enrollment

## Base and intent

- Base: commaai/openpilot `bcb9f1f6e1` (2026-11-28).
- Destination: `spanconstant5/openpilot:test`.
- Scope: collect and persist first-time signer research evidence on one parked car without hard-coding its observed bus orientation.
- Non-goal: this branch does not create, inject, or load a functional signer.

## Ownership map

- `openpilot/selfdrive/car/signer_start.py`: single receive-only capture and topology report foundation.
- `openpilot/selfdrive/car/signer_setup.py`: three-stage state machine, parked/engagement gate, topology consensus, state differential, final local profile.
- `openpilot/selfdrive/ui/signer_setup_launcher.py`: button-facing state/action API and process launch.
- `openpilot/selfdrive/ui/signer_setup_overlay.py`: parked-only onroad prompt banner.
- Developer layouts: button/confirmation integration for standard and mici UI.
- `SIGNER_TEST.md`: user workflow and precise completion boundary.

## Safety invariants to preserve

1. No CAN transmission or ECU diagnostic/write operation in the setup or Start modules.
2. Never capture while observed speed exceeds 0.3 m/s or openpilot is enabled.
3. Operator labels NRTD/READY; generic traffic is evidence, not independent proof of vehicle mode.
4. Reversed topology may be saved for analysis but never changes panda safety or control routing automatically.
5. `functional_signer_ready` remains false until a separately reviewed vehicle-specific implementation exists.
6. Active dumper instructions are a handoff reference, not code executed by this branch.

## Review/test focus

- Interrupted/restarted stage recovery and double-tap launch races.
- UI readability on comma 4/mici and standard tici; banner must remain hidden while moving or engaged.
- Large capture storage and final ZIP duplication/retention.
- Real-car proof that all three captures stay alive through ignition/mode transitions.
- Compare the locally saved bus-role consensus against physical harness continuity before any future routing work.

## Clean parallel-work boundary

Another agent may review or refine only the UI copy/layout in:

- `openpilot/selfdrive/ui/signer_setup_overlay.py`
- the first-time setup sections of both Developer layouts

Do not change the state names, launcher API, capture engine, topology thresholds, or safety invariants without coordinating with the enrollment-engine owner.
