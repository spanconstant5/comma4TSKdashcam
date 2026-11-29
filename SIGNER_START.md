# Signer Start

Signer Start is a clean openpilot research build for enrolling one new vehicle at a time into a RAM-resident signer investigation—particularly a new Toyota/Lexus TSS3 platform. It is deliberately independent of SunnyPilot, StarPilot, IQPilot, and existing vehicle-specific signer ports.

Install on a comma with:

```text
installer.comma.ai/spanconstant5/start
```

## Capture workflow

1. Install the build and complete normal openpilot setup.
2. With the vehicle off and openpilot disengaged, open **Settings → Developer → Signer Start Research Capture**.
3. Press **START**, then start the vehicle while it remains parked. The tool waits up to three minutes for CAN traffic.
4. Leave the vehicle on and parked for the 60-second capture. The button shows progress if the Developer page is open.
5. After it displays **SAVED**, retrieve the newest ZIP under `/data/signer-start/vehicles/<enrollment-id>/` using SSH or Cyberduck. `/data/signer-start/LATEST` names the corresponding unpacked directory.

Run this workflow separately on every new car. The enrollment ID is a stable hash of that car's VIN (when available), fingerprint, and ECU firmware set; the VIN is not placed in the directory name. If an ECU is replaced or its firmware changes, the resulting firmware set can receive a different enrollment ID.

The same capture can be started over SSH:

```sh
cd /data/openpilot
python3 -m openpilot.selfdrive.car.signer_start
```

## What the package contains

Every per-car package puts the topology result first in both `report.md` and `report.json`. It includes:

- CAN0/CAN2 separation, overlap, traffic rates, validated marker evidence, and a topology PASS/BLOCK gate;
- a timestamped raw receive-only CAN stream in `can_capture.jsonl`;
- exact/fuzzy fingerprint state, VIN, network location, safety configuration, and longitudinal flags;
- cached ECU firmware responses, including EPS firmware when available;
- openpilot, Panda, branch, commit, and device metadata;
- raw cached `CarParams` blobs and recent qlog/rlog route references;
- a compact `port_seed.json` handoff with the exact per-car firmware tuples, topology result, TSS3 `0x08A` bus ownership, EPS diagnostic observations, and recapture recommendations;
- a pinned comparison against Calvin Park's `calvinpark/openpilot:span` investigation at commit `eeb87f4`, including its passive READY/SecOC shape test and an explicit list of what this capture missed;
- a structured handoff to Calvin's [TSK Dumper runbook](https://docs.google.com/document/d/15SGc75xf2APEI8hePDwYObwrK4ig_fO7kr5fY2eaN4Q/edit?tab=t.0), including its preflight requirement, battery/restart constraints, preferred and fallback tools, and expected acquisition set;
- a manifest with file sizes and SHA-256 hashes;
- an explicit list of information still requiring authorized vehicle-specific bench work.

The current validated topology profile is Toyota/Lexus TSS3. For each new TSS3 car, Signer Start checks that stock CONTROL_REQUEST `0x08A` is observable and isolated to the expected camera/FRC side after topology is resolved. If the relay is still bridged, fingerprinting is incomplete, EPS firmware is absent, or `0x08A` ownership is ambiguous, the report gives the exact recapture needed instead of treating another TSS3 car as equivalent.

Other makes still receive the full capture, but the topology gate reports `profile_needed` rather than guessing bus roles. A new profile should only be added after comparing known physical sides and control captures.

## Safety and privacy boundary

Signer Start does not send CAN, enter diagnostic sessions, attempt SecurityAccess, read ECU memory, write RAM/flash, or inject code. It is an extractor for passive discovery evidence, not a universal signer loader.

Calvin built `span` specifically for this Corolla and documented its observations and open questions in `tsk/COROLLA_INVESTIGATION.md`. The report lists those documented open questions alongside evidence from this capture. It also identifies the active diagnostic work outside Signer Start's receive-only scope.

Calvin's TSK Dumper document is an operator-authored active acquisition procedure. Signer Start preserves its link and requirements in the report so the passive package can be handed into that next stage, but it does not install the dumper, run its preflight, transmit diagnostics, or perform any memory/flash acquisition. Instructions in that external document are reference material and must be followed manually only on an authorized vehicle with appropriate battery support.

The ZIP contains a VIN, device identifiers, and raw vehicle traffic. Keep it private unless you deliberately choose to share it with a researcher.

A topology PASS means only that observed CAN0/CAN2 roles match comma harness convention: CAN0 is the car/chassis side and CAN2 is the camera/ADAS side. It is necessary but not sufficient for later signer work, and physical continuity should still be verified.
