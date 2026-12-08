# 23 — The SMK-37's memory: where everything is

![The SMK-37's flash](../img/flash-map-smk37-en.svg)

## The flash (1 MB), from the bottom

| From | To | What | Who writes it |
|---|---|---|---|
| 0x00000 | 0x04000 | **Boot head**: the boot loader, `isd_config.ini`, the area records | every update (it is in the package) |
| 0x04000 | end of the firmware | **OpenVALive**: the program (`app.bin`) and M-VAVE's `cfg_tool.bin`. 0.1.2 ends at **0x50000** | every update |
| end of the firmware | 0x7B000 | **VM**: the SDK's own records (its settings; the calibration copies, records 51–54, if any were made). 32 KB at least | the SDK; OpenVALive never |
| 0x7B000 | 0x7C000 | **BTIF**: the Bluetooth pairing | **never** (no Bluetooth in OpenVALive) |
| 0x7C000 | 0xFF000 | **USER area** (M-VAVE's, 524 KB) | see below |
| 0xFF000 | 0x100000 | **key_mac**: the chip's key and address | **never** |

Inside the USER area:

| Address | What | Who writes it |
|---|---|---|
| 0x81000–0x8AFFF (its sectors 5 to 14) | **OpenVALive's settings**: 5 objects, 2 copies each with a CRC: the settings (OPTION CONTROL, SOUNDS, QUANTIZE…), the live set (2 objects), the USER sounds, MAP CONTROL | OpenVALive (SAVE, a setting kept at once) |
| 0xC1000 | **The factory calibration** (M-VAVE) | **never** |
| the rest | not used by OpenVALive. It may still hold what an earlier firmware left there (seen on one keyboard: M-VAVE's open firmware's projects, samples and tunings) | — |

**In M-Flasher** (seen on the keyboard, 2 Dec 2026, through M-FLASHER MODE): its map shows the same layout, with other
names. Its **SETTINGS 50–7A** is the SDK's VM above, not OpenVALive's settings; OpenVALive's settings (sectors 81 to
8A) sit in what it marks **free** (7C–C0). FLASH FIRMWARE does not touch them; **RESTORE FULL FLASH** writes them
back as they were in the backup.

So an update rewrites only 0x00000 to the end of the firmware: **your settings, live sets and USER sounds stay**, and
so do the calibration, the pairing and the chip's key.

## How big the firmware can be
- The room ends at **0x73000** (`build.py make_package`: 0x7C000 − 4 KB BTIF − 32 KB of VM at least): a program of
  453 921 bytes at most. OpenVALive 0.1.2 uses 0x50000: **140 KB are left**.
- **Tried on the keyboard over MIDI** (1–2 Dec 2026, `FLASH-SMK37.bat`): every size from 0x51000 to 0x73000 installed
  from the one before, and back (0x55000 → 0x54000, 0x73000 → 0x70000). `build.py` stops a firmware past 0x73000.
- What stopped the MIDI update before (26–27 Nov) was **SEQ + REC checked at power-on**, not the size. A keyboard
  also refuses the **very same build** again (it stops at the 9th read): that is normal.
- **The VM moves with the firmware's end**: a firmware that grows or shrinks starts the VM elsewhere. Most likely
  (not measured) the SDK then finds nothing there and starts it again, empty: its own records and the calibration
  copies 51–54, if any were made, would be lost, the keys falling back on the board's default curves (M-VAVE's
  scanner reads those records and keeps its defaults when they are missing). On one keyboard read back with M-Flasher
  (2 Dec 2026), the VM held no record at all, only its two empty headers: nothing to lose there. OpenVALive's settings are not in the VM: they
  stay. To keep the VM still, a firmware should keep its size class (today 0x50000).

## The RAM
- The SDK's heap must stay between **57 800 and 58 600 bytes** (`build.py` checks it): about 52 KB, the keyboard did
  not answer; 63 980 B, it stayed on the logo. `APP_DELAY_LEN` (the echoes, `smk37_app.c`) moves it by 8 bytes a
  sample. On the FM-1 there is no such SDK: far more RAM is left (a pool of about 344 KB).

## What was taken out
| Taken out | Why | Room won |
|---|---|---|
| **Bluetooth** (classic and BLE: the stack, A2DP, BLE MIDI): `targets/smk37/no_bluetooth.py` points every call into it at a stub, the linker drops it | not needed; the pairing data is never touched | ~180 KB of flash |
| **SEQ + REC at power-on** (the chip's update mode) | it stopped the MIDI update | now **OPTION CONTROL → M-FLASHER MODE** (turn twice within 3 s) |
| M-VAVE's own instrument | OpenVALive in its place (M-VAVE's scanner, USB and SDK stay) | — |

## The FM-1, side by side
The same JieLi chip family, not the same map: the FM-1 runs fm1-base (felucca-bsp), without M-VAVE's SDK. Its own
layout keeps the settings at fixed addresses, its program has about 580 KB of room, and its RAM is far larger. The
SMK-37 is the one that limits, above all in RAM.
