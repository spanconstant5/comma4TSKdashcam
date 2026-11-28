# ZoomPilot Corolla TSS3 build

This branch adds the Corolla TSS3 RAM-resident signer integration to ZoomPilot while retaining ZoomPilot's JetLink support.

## Version provenance

- ZoomPilot source: `f628686b278675501933c8b9aba9efcb43534648` (release v2026.11.21-22 source)
- JetLink: `9cfde98eec1d7cc714d800504944cf1a3944513d` (unchanged from that ZoomPilot release)
- Corolla opendbc integration: `spanconstant5/opendbc:zoom`

Install with:

```text
installer.comma.ai/spanconstant5/zoom
```

The bundled signer kit is RAM-only. It does not flash the EPS and must be brought up again after an EPS power cycle. Its status and bring-up control are available near the top of Device settings as well as in Developer settings.

JetLink remains the interface for a supported Jetson host and its iOS, macOS, or Linux clients. This branch does not change JetLink's pairing or host requirements; follow the JetLink documentation included by ZoomPilot.

## Validation boundary

The source build, signer unit tests, Toyota car tests, and Toyota safety tests pass off-device. That does not establish road safety or prove a particular harness topology. Confirm the harness, relay behavior, bus ownership, signer status, and steering response while stationary, then use a closed course with an immediate manual takeover path before any normal-road evaluation.
