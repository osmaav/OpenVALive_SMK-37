# OpenVALive SMK-37

<p align="center"><img src="docs/img/openvalive-logo.png" width="240" alt="OpenVALive — virtual analog"></p>

**A live-first open-source firmware for the M-VAVE SMK-37 Elite and Pro.**

Four tracks with their own loops, CAPTURE (play freely, press once, it loops in time), LOOP EDIT, undo, scenes and
Morph, hold-to-play effects and a Creative Engine — on a virtual analog synth (74 sounds) and seven drum kits — with
what the SMK-37 adds: 37 keys drawn on screen while a layer button is held, 16 pressure-sensitive RGB pads (CLIPS,
DRUMS with rolls by pressure, PERFORM, SCENES, MIDI), 4 faders, the wheels, a pedal, 8 knobs and a **MIDI OUT jack** that drives
a Roland T-8 (clock and notes). Built without M-VAVE's Bluetooth stack: room for the logo and more.

> 🇫🇷 **Français** — toute la documentation existe en français dans [`docs/_FR`](docs/_FR/), à commencer par
> [le SMK-37](docs/_FR/02-le-smk37.md) ; les repères d'un coup d'œil (clavier à l'écran, aide, menus) :
> [22 — Repères](docs/_FR/22-reperes-ecran-et-menus.md).

**Status (0.3.0):** played live on an SMK-37 Elite; host-tested (145 checks); the Pro builds but is untested.
Install from the browser: **[the web installer](https://tom-rfid.github.io/OpenVALive_SMK-37/install/)**.

## New in 0.3

- **Record live, bar line to bar line**: LOOP REC (GLOBE tapped twice), GRAB (GLOBE held: keep what you just played),
  PUNCH (REC held), overdub (REC tapped). Step by step with diagrams and examples:
  **[06 — Recording live](docs/_EN/06-recording-live.md)** · 🇫🇷 **[06 — Enregistrer en live](docs/_FR/06-enregistrer-en-live.md)** ·
  🇷🇺 **[06 — Запись вживую](docs/_RU/06-zapis-v-live.md)**
- **Motion lanes**: ARP or REC held + K3..K6 records a knob's movement, four lanes a track.
- **FX + keys 1–7** jump straight to a knob page; **NOTE REPEAT** (SEL) has MUTE OTHERS and UNMUTE ON BAR / LOOP;
  **PATCH** (HOME) the quick settings (MIDI clock, FULL MIDI, drum keys).
- DELAY SYNC, a master REVERB, the live set saved by itself when stopped.
- **Kids edition** (its own logo, sounds and volume ceiling): the release `v0.3.0-kids`, next to each release.

## At a glance

<table><tr>
<td width="250"><img src="docs/img/screen-help-1.png" width="240" alt="The help page at start: key colours"></td>
<td>

**Key colours** on the screen keyboard (hold a layer button to see it):

- **pink**: valid on release: let the menu button go first, then the key
- **violet**: on · **mint**: ready, acts at once · **yellow**: pressed
- **blue**: opens a set-up screen · **red**: a muted track

Each key shows its name (3 characters at most); a dark orange line marks each C. After the logo, two help pages
come in turn (OPTION CONTROL: HELP AT START).

</td></tr></table>

<p align="center"><img src="docs/img/keys-at-a-glance.png" width="560" alt="Every layer of the SMK-37's screen keyboard with its keys' names"></p>

The 16 pads, mode by mode; framed on the right, **SWITCH** (MODE: the next mode) and **REC + ▢** (REC + a pad: keep).
Three levels — in full words:

<p align="center"><img src="docs/img/pads-all-modes.png" width="560" alt="The pads in each mode, in full words: CLIPS, DRUMS, PERFORM, SCENES, MIDI"></p>

In short:

<p align="center"><img src="docs/img/pads-all-modes-short.png" width="560" alt="The pads in each mode, in short, in the pads' colours"></p>

And each pad as the key it stands for, drawn as the screen keyboard draws it (pink: valid on release on the keyboard,
mint: acts at once, violet: a track playing); the pad's background shows that key's light by default, layer held and
playing: light grey off, a white band at the bottom offered, bright white on, white rays on grey blinking:

<p align="center"><img src="docs/img/pads-all-modes-keys.png" width="560" alt="Each pad with the key it stands for, in the screen keyboard's colours"></p>

MODE held alone a moment shows the pads of the mode on the screen:

<p align="center"><img src="docs/img/screen-pad-map.png" width="320" alt="The SMK-37's screen with MODE held: the PERFORM pads, each in its colour with its short name"></p>

Every layer, the buttons, the set-up menus, the pads and the sounds:
**[22 — At a glance](docs/_EN/22-screen-keyboard-and-menus.md)** · 🇫🇷 **[22 — Repères](docs/_FR/22-reperes-ecran-et-menus.md)** ·
🇷🇺 **[22 — С одного взгляда](docs/_RU/22-ekran-klaviatura-i-menyu.md)**

## The OpenVALive family

| Repository | What | Licence |
|---|---|---|
| **OpenVALive_SMK-37** (this one) | the SMK-37 Elite / Pro firmware, on M-VAVE's [smk37_open](https://github.com/m-vave/smk37_open) | GPL-3.0 + linking exception |
| [OpenVALive_CORE](https://github.com/Tom-Rfid/OpenVALive_CORE) | the synth itself: DSP, engines, Live Core, the app — here in `va/` | MIT |
| [OpenVALive_FM-1](https://github.com/Tom-Rfid/OpenVALive_FM-1) | the same instrument on the FM-1 | MIT |

On [The Firmware Hub](https://thefirmwarehub.com): **FM-1_037** (this firmware) and **FM-1_023** (the FM-1's).

## Get started

| I want to... | Do this |
|---|---|
| **see every gesture, menu and pad** | the [visual guide](https://tom-rfid.github.io/OpenVALive_SMK-37/) ([en français](https://tom-rfid.github.io/OpenVALive_SMK-37/fr.html)) |
| **install it** | the latest [release](https://github.com/Tom-Rfid/OpenVALive_SMK-37/releases): `OpenVALive-SMK37-Elite-X.Y.Z.zip` (or Pro), then `FLASH-SMK37.bat` ([guide](docs/_EN/02-the-smk37.md)) |
| **try the latest build** | [preview-dev](https://github.com/Tom-Rfid/OpenVALive_SMK-37/releases/tag/preview-dev): `openvalive-smk37-elite-X.Y.Z.fwsc` (or pro) |
| **go back to M-VAVE's firmware** | the SMK37 OPEN web workbench: Restore factory V16 |
| **bring back a unit that no longer starts** | [jieli-usbkey-unbrick](https://github.com/Tom-Rfid/jieli-usbkey-unbrick) (also in `recovery/`): a Raspberry Pi through the USB cable, the unit stays closed |
| **build it** | `git clone --recursive`, then [02 — building it yourself](docs/_EN/02-the-smk37.md#building-it-yourself) |

## Repository map

```
targets/smk37/   the SMK-37 target: app.h, smk37_app.c (platform + extras), smk37_sdk.c (SDK hooks),
                 board/ (panel, audio), build.py (compile, link, package), tests/host_test.c, SMK37_OPEN_COMMIT
va/              OpenVALive CORE, a git submodule pinned to one version (sh scripts/va.sh status)
scripts/         va.sh / va.ps1 (the submodule), windows/ (FLASH-SMK37.bat, flash-smk37.ps1)
recovery/        jieli-usbkey-unbrick (submodule): bring back a unit that no longer starts
tests/           run_tests.sh: OpenVALive CORE's tests, then the SMK-37 host test
docs/            _EN (English), _FR (français) and _RU (русский)
```

## Documentation

| | English | Français | Русский |
|---|---|---|---|
| Overview | [01](docs/_EN/01-overview.md) | [01](docs/_FR/01-presentation.md) | [01](docs/_RU/01-obzor.md) |
| The SMK-37: install, controls, MAP CONTROL, T-8, test plan, building | [02](docs/_EN/02-the-smk37.md) | [02](docs/_FR/02-le-smk37.md) | [02](docs/_RU/02-smk37.md) |
| Recording live, step by step | [06](docs/_EN/06-recording-live.md) | [06](docs/_FR/06-enregistrer-en-live.md) | [06](docs/_RU/06-zapis-v-live.md) |
| The synth inside: how it is wired | [03](docs/_EN/03-the-synth-inside.md) | [03](docs/_FR/03-le-synthe-a-l-interieur.md) | [03](docs/_RU/03-sintez-vnutri.md) |
| Rules: code, git, publishing | [18](docs/_EN/18-rules-git-and-publishing.md) | [18](docs/_FR/18-regles-git-et-publication.md) | [18](docs/_RU/18-pravila-git-i-publikaciya.md) |
| FM-1 ↔ SMK-37: the controls side by side | [21](docs/_EN/21-fm1-smk37-controls.md) | [21](docs/_FR/21-commandes-fm1-smk37.md) | [21](docs/_RU/21-upravlenie-fm1-smk37.md) |
| **At a glance: screen keyboard, help, menus, pads** | [22](docs/_EN/22-screen-keyboard-and-menus.md) | [22](docs/_FR/22-reperes-ecran-et-menus.md) | [22](docs/_RU/22-ekran-klaviatura-i-menyu.md) |
| The SMK-37's memory: where everything is | [23](docs/_EN/23-flash-map.md) | [23](docs/_FR/23-carte-memoire.md) | [23](docs/_RU/23-karta-pamyati.md) |

How the target is made: [targets/smk37/README.md](targets/smk37/README.md). State: [STATUS.md](STATUS.md) ·
[CLAUDE.md](CLAUDE.md) · [CONTRIBUTING.md](CONTRIBUTING.md) · [CHANGELOG.md](CHANGELOG.md).

## Licence and thanks

GPL-3.0-only with `smk37_open`'s linking exception ([COPYING.md](COPYING.md), [LICENSE](LICENSE)); `va/` is MIT,
fm1-base's files MPL-2.0. Built on M-VAVE's [smk37_open](https://github.com/m-vave/smk37_open) and Charles Vestal's
[fm1-base](https://github.com/charlesvestal/fm1-base). OpenVALive is not affiliated with or endorsed by M-VAVE.
