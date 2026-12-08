# STATUS — OpenVALive SMK-37

*Updated: 2026-11-17 — V0.3, its own repository*

## In one line

The OpenVALive app on the SMK-37 Elite and Pro (GPL-3.0, on M-VAVE's `smk37_open`): **builds in CI and passes the
host test (139 checks); not yet run on a real SMK-37.**

## What works

| Item | Verified |
|---|---|
| The app on the SDK: keys (factory velocity), pads PERFORM / PLAY with pressure, faders (levels / macros / USER), wheels via the CONTROL MAP, pedal, MASTER, MIDI OUT (T-8), storage A/B in Open's project slots | host test with a fake SDK and panel (139 checks) |
| **DX7 `.syx` presets**: a single voice over USB MIDI becomes a VA sound on the selected track, kept as a USER sound (edited by SOUND EDIT, stored again by SAVE + a key); 32 voice banks refused | host test (the reader, the mapping, the USER sound in the flash, editing it, a bank refused); the SDK's SysEx delivery not tried on hardware |
| Firmware packages for the Elite and the Pro, byte-identical package writer to M-VAVE's `Package.cs` | CI (monorepo, 17 Nov); mono check of the writer |
| Memory: app image 312 084 / 453 921 bytes, flash 331 776 B (0x51000), heap 57 804 B | local build, JieLi toolchain (8 Dec 2026) |
| `va/` submodule and `scripts/va.sh` / `va.ps1` | va.sh on Linux |
| Boot text: "OpenVALive" and its version (`V_0.0.03`) in orange; the CONTROL MAP (Bluetooth held) shows them too | host test builds it |

## Not verified yet

- **Everything on hardware**: boot, controls, sound, the T-8 on MIDI OUT, saving, the way back to V16
  ([02 — test plan](docs/_EN/02-the-smk37.md#test-plan-the-elite-first)).
- The render from flash during flash writes (saving, updating).

## Decisions

- Route C (17 Nov 2026): a GPL-3.0 target on M-VAVE's `smk37_open`, Elite and Pro, calibration protected.
- Own repository since 17 Nov 2026 (history kept from OpenVALive); the app and the synth are OpenVALive
  VirtualAnalog (`va/`, MIT).
- `dev` by default, `main` for releases.
- The Firmware Hub number: `FM-1_037` (17 Nov). The packages: `SMK-37 Elite_037` / `SMK-37 Pro_037` (the model, then
  the hub number, three digits as M-UPGRADE and the hub expect; until 0.1.1: `SMK-37 Elite_8XXYYZZ`).

## Next steps

1. Install on the owner's Elite and run the test plan; then the Pro.
2. Release `v0.0.3` (the OpenVALive family restarts at 0.0.3, 17 Nov) from `main` once the Elite test passes; then The Firmware Hub.
