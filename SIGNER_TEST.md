# First-Time Signer Setup (`test` branch)

This branch starts from current stock openpilot and adds a parked, receive-only enrollment wizard. Its purpose is to test whether an unfamiliar vehicle can produce a complete and reproducible signer-research dataset without first baking that vehicle's bus assignment or READY-message list into the build.

Install with:

```text
installer.comma.ai/spanconstant5/test
```

## On-device workflow

Open **Settings → Developer → First-Time Signer Setup** and follow the button and parked onroad banner:

1. Begin a new setup.
2. Put the vehicle in **Not Ready To Drive**, remain parked and disengaged, then tap **CAPTURE NRTD**.
3. Put the vehicle in **Ready To Drive**, remain parked and disengaged, then tap **CAPTURE READY**.
4. Turn the vehicle off or return it to **Not Ready To Drive**, remain parked, then tap the final **CAPTURE NRTD**.
5. The device compares the three captures and saves a local enrollment profile.

Each capture is 60 seconds. Setup requires 4 GiB free before it begins. A stage is rejected instead of advanced when it receives no CAN, is interrupted, or records less than 90% of the requested duration. The tool continuously checks observed vehicle speed and engagement during capture, not only at the button press, and stops if speed exceeds 0.3 m/s or openpilot becomes engaged. State names remain operator assertions because there is no universal CAN signal proving READY on every vehicle.

## Smart harness handling

The tool evaluates each state independently, then requires at least two agreeing topology observations, every accepted observation above the confidence threshold, and no conflicting state. Only the two known comma harness orientations can pass:

- standard comma convention: chassis/car on bus 0, camera/FRC on bus 2; or
- observed reversed convention: chassis/car on bus 2, camera/FRC on bus 0.

That mapping is used only to label and compare the captured evidence. The branch intentionally does **not** change panda safety, relay behavior, or steering/control-message routing automatically. A traffic heuristic is not enough evidence for a safety-critical routing change.

## Local output

The current state and completed data are under:

```text
/data/signer-setup/state.json
/data/signer-setup/active.json
/data/signer-setup/LATEST
/data/signer-setup/sessions/<timestamp>/
/data/signer-setup/sessions/<timestamp>.zip
```

The final profile includes the best exact identity observed across all three stages, merged firmware observations, identity-conflict checks, three raw CAN captures, state snapshots, topology consensus, READY-vs-NRTD message/rate differences, repeated-NRTD stability, manifests, checksums, and portable relative links to the source reports. Per-stage ZIPs are removed after validation; the raw stage directories remain in the one final package.

## What completion means

`research_dataset_status: COMPLETE` means the branch obtained consistent topology, non-conflicting exact cached identity/EPS firmware, reproducible NRTD traffic, and a substantive READY/NRTD difference. One transient frame cannot satisfy the contrast check. It does **not** mean a functional signer exists.

The branch does not send CAN, enter a diagnostic session, attempt SecurityAccess, dump ECU memory, upload code, or load a RAM-resident signer. If active acquisition is later authorized, the saved profile points to Calvin's TSK Dumper procedure and requires its own successful preflight. Its vehicle/ECU support must be confirmed separately.
