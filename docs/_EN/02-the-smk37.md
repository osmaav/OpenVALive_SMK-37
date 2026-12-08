# 02 — The SMK-37 (Elite and Pro)

OpenVALive runs on the **M-VAVE SMK-37 Elite and Pro** keyboards: the same app as the FM-1 (4 tracks, loops,
CAPTURE, scenes, Morph, macros, perform effects, Creative Engine), with what the SMK-37 adds: 37 keys, 16
pressure-sensitive RGB pads, 4 faders, the wheels, a pedal, a MASTER encoder and a **MIDI OUT jack**.

**Status (7 December 2026, 0.3.0)**: played live on the owner's Elite since 0.1; CI builds the Elite and the Pro and
tests the app on a computer with a fake SDK and a fake panel (161 checks, DX7 `.syx` presets included). Recording
loops step by step, with diagrams and examples: [06 — Recording live](06-recording-live.md).

## Before installing

- **Licence**: the SMK-37 firmware is **GPL-3.0** (with the SDK's linking exception) because it is built on
  `smk37_open`, M-VAVE's official kit. The core and the FM-1 app stay MIT ([17 — publishing](https://github.com/Tom-Rfid/OpenVALive_FM-1/blob/dev/docs/_EN/17-publishing.md)).
- **Calibration**: each key's and pad's velocity comes from the factory calibration. M-VAVE's scanner **reads** it;
  OpenVALive never writes it.
- **Bluetooth**: none. The firmware is built without M-VAVE's Bluetooth stack (`targets/smk37/no_bluetooth.py`: ~180 KB of flash and ~10 KB of RAM back, the boot logo with them); `build.py --bluetooth` links it as before. The Bluetooth button taps the tempo and opens the MAP CONTROL.
- **Keys on screen**: the keys have no lights, so while a layer button (SELECT, SEQ, ARP, GLO, SAVE, HOME, FX) is held the screen shows its keys in place of the scope, lit as the FM-1 lights them (KEYS ON SCREEN in the settings rows). Colours: **yellow** pressed; **violet** something on (a track playing, an effect running…); **mint** offered, not on; **pink** valid on release (let the button go first to take it); **mint / pink in turn** valid on release and on now (A VOL running…); **blue** the set-up screens (SOUNDS, LOOP EDIT, OPTIONS); **red** a muted track (SEL).
- **Drum keys**: ORIGINAL or GM map ([FM-1 doc 20](https://github.com/Tom-Rfid/OpenVALive_FM-1/blob/dev/docs/_EN/20-sounds-and-drum-keys.md)); the pads in DRUMS mode play GM 36 to 49 on the first drum track, as drum machines do.
- **Your M-VAVE Open data**: OpenVALive keeps its set in Open's project slots **6 to 16**. Open's projects 1 to 5,
  settings and samples are not touched. Back them up with the web workbench anyway before installing.
- **One package per model**: `openvalive-smk37-elite-X.Y.Z.fwsc` for the Elite, `-pro-` for the Pro. The keyboard
  refuses the other model's package.
- **The way back**: M-VAVE's SMK37 OPEN workbench (<https://open.m-vave.com/smk37-workbench>, Chrome or Edge):
  *Restore factory V16* (factory firmware) or *Switch to Open firmware*.
- **SEQ + REC at power-on (UPDATE MODE)**: some firmwares have it (OpenVALive's builds of 20 to 27 November 2026,
  others too); it is easy to try: switch on holding **SEQ + REC**. If **"UPDATE MODE"** shows on the screen, the chip's
  own USB loader is open (Windows sees a disk "WL82 UBOOT1.00": do not format it) and
  [M-Flasher](https://github.com/jvitkauskas/m-flasher) installs the firmware: put **`MFLASHER-SMK37.bat`** (in the
  zip) and the `.fwsc` next to `M-Flasher.exe` and double-click it, or type
  `.\M-Flasher.exe firmware .\openvalive-smk37-elite-0.1.0.fwsc --board smk37 --restart --yes` (the name of the
  package you install; `-pro-` for the Pro). Nothing on the screen: the firmware has no update mode, use
  `FLASH-SMK37.bat` below.
- **OpenVALive itself has no SEQ + REC** (from 0.1.0): checked at power-on, it stopped the MIDI update. Once
  OpenVALive is in, every update goes through **`FLASH-SMK37.bat`** (over MIDI): keep it, it also installs another
  firmware from OpenVALive, or from any firmware without SEQ + REC. For **M-Flasher** (a backup, a restore): **OPTION
  CONTROL → M-FLASHER MODE**, PRESETS turned twice within 3 s: "UPDATE MODE" shows and the chip waits for M-Flasher;
  switch off and on to come back. Where everything sits in the memory: [doc 23](23-flash-map.md).
- **If it does not start at all**: [jieli-usbkey-unbrick](https://github.com/Tom-Rfid/jieli-usbkey-unbrick) reaches
  the chip's USB loader from a Raspberry Pi, then M-Flasher.

## Installing from the browser (the simplest)

Open <https://tom-rfid.github.io/OpenVALive_SMK-37/install/> in **Chrome or Edge** (Windows, macOS, Linux), plug the
SMK-37 in over USB (a **data** cable), close any other MIDI app, then **Connect**, pick the firmware (Elite or Pro, or a
zip from your computer), **Install**. It is the same MIDI update as `FLASH-SMK37.bat`, under the same conditions
(above), with no script and no Python.

## Installing (Windows)

1. From the latest [release](https://github.com/Tom-Rfid/OpenVALive_SMK-37/releases) (or the `nightly` pre-release),
   download **`OpenVALive-SMK37-Elite-X.Y.Z.zip`** (or `-Pro-`) and unzip it.
2. Plug the SMK-37 in over USB (a **data** cable), switch it on, close the web workbench, your DAW and every MIDI
   program.
3. Double-click **`FLASH-SMK37.bat`** (or right-click `flash-smk37.ps1` → *Run with PowerShell*). The script
   prepares Python 3.12 the first time, shows the keyboard's identity, then installs.

From a command line (Windows, Linux, macOS):

```bash
py -3.12 smk37_install.py --port SMK --info
py -3.12 smk37_install.py --port SMK --force --no-resources openvalive-smk37-elite-0.0.3.fwsc
```

`--force`: the package carries M-VAVE's update loader (the kit's), not Felucca's; the keyboard checks the package
before writing. `--no-resources`: nothing else is written. `smk37_install.py` is fm1-base's `fm1_install.py` (in the
zip too) plus what the SMK-37's firmware asks first: it takes only a package it has been told about (its build id,
`openvalive-smk37-…​.build_id` beside the package). `fm1_install.py` alone stops with "stopped answering after 9
requests; nothing was written". When the keyboard already runs this very build, it asks whether to install it again
(`--reinstall`: without asking).

If the install stops halfway, the keyboard stays in update mode: run the same command again, it resumes. If nothing
answers any more, M-VAVE's web workbench can reinstall a firmware from update mode.

## The controls

| SMK-37 | OpenVALive |
|---|---|
| **37 keys** (C3 to C6) | play the selected track, with velocity; OCT− / OCT+ shift the selected line an octave (T1..T4 and A each their own; a USER sound brings back its octave) |
| white keys + a layer button held | the FM-1's 16 "layer keys" (GLO scenes, ARP Creative, SELECT tracks, SEQ effects, SAVE sounds): 1st white key = 1. On a track, ARP / SEQ / GLO + white key names the gesture: let ARP / SEQ / GLO go first to apply it (mint), the key first to give it up. ARP held + K1 (encoder 3): the creative gestures' FORCE; ARP held + K2 (encoder 4), the loop playing: MOTION REC; ARP + 1st black key: MOTION CLEAR ([21](21-fm1-smk37-controls.md)) |
| **16 pads**: 2 set-up pads on the right, 14 playing pads (during the logo and the help: a light goes round clockwise, one lap in 1.6 s, with a trail fading on the three pads behind it, its colour flowing round the wheel: red, orange, yellow, mint, blue, violet; it starts on the top left pad; a pad pressed then ends the logo and the help and does nothing else; then every pad stays off half a second before its mode) | top right **MODE**: held alone a moment, the **pads' map** shows on the screen (as the keyboard does for a layer button); a tap goes round **CLIPS** (yellow) → **DRUMS** (red) → **LIVE 1** (PERFORM, mint, the live colour) → **LIVE 2** (violet) → **SCENES** (blue) → **MIDI** (white); the pad shows the mode's colour; the title says it ("LIVE 1 LOOP", "LIVE 2 MUTE") and the pads' map stays on the screen 4 s, or until anything is touched (LIVE 1 / LIVE 2: until a button or a pad). Bottom right **REC**: REC + a pad acts **at once** (a clip armed, a scene stored, a kit chosen); in LIVE 1 and LIVE 2 it is their **switch** instead (green): LIVE 1 ↔ LIVE 2. **PAD/STEP** goes round the modes too (LED off: PERFORM) |
| pads in **CLIPS** | a clip = a phrase played on the selected line (a track or A), with its sound. **REC + pad** arms it at once (pad blinking red every 1/4 s, the line goes dark green on screen); the **first note** starts the take (bright green filling the line, the full width = 4 bars, the longest); **its pad or REC** ends it (any other pad, MODE or a button too), its own pad ends it and plays it. Length rounded to the beat, at most **4 bars / 48 notes**, 14 clips. **A tap = SINGLE**: once, now, from its first note. **The pad again stops it** (once or looping). **The pad held, then REC** = **LOOP**: latched, looping, in time (blinking green / violet, half a second each). **REC + a full pad**: REPLACE (the old one stays until the first note). **SHIFT + pad**: deleted. Colours: off = empty, red = drums, green = acid, pink = USER sound, blue = the others; bright = playing. Clips play on the line's sound as it is now, are not recorded in the loop, and are not saved (power off: gone) |
| pads in **DRUMS** | the pads' **own drum kit** (not a track): 14 sounds, C2 (kick) on the bottom left, as drum machines; out on **MIDI channel 10**. **REC held**: the nine kits on the first nine pads (the top row, then the bottom row's first two) (all, hidden ones too; bright = the pads' one); REC + pad = that kit, at once, kept (SAVE). Pressure = a **roll** on the beat grid, faster the harder: 1/8, then 1/16, then 1/32, a step every 1/4 s at most (the pads' pressure rises fast: it went straight to 1/32); eased off, it slows or stops at once. Not recorded in the loops |
| pads in **LIVE 2** (violet) | what must start fast while playing, one pad each. Top: **MUTE 1–4** (the tracks' own mutes, as SELECT + key: same state), **MUTE ALL**, **RESTART** (every track from its start), **CLEAR TRACK** (the selected track; ENV undoes it). Bottom: **LOOP REC** (as GLOBE: tapped, LOOP REC bar line to bar line; held 0.4 s, GRAB; red, blinking red while taking, mint held), **UNDO**, **REDO** (amber when there is something), **MOD** (what the mod wheel does, in turn: MORPH, FILTER, DELAY, CRUSH, DRIVE, PAN of the selected track; the pad in its colour), **A VOL**, **1/2** (the selected track's loop half as long: its first half again; ENV undoes it), **FX** (the knobs' next page, as FX tapped; the pad in that page's colour). The bottom right pad (green) goes back to LIVE 1. Colours on top: mutes green (red when out), MUTE ALL pink, RESTART green, CLEAR TRACK white |
| pads in **LIVE 1** (PERFORM, the default) | 14 perform effects grouped by colour: top row the time ones, loops 1 bar to 1/16 (cyan; a running loop blinks at its own length, OCT− / OCT+ change it), SLICER (violet; the selected track, OCT− / OCT+ its length), DELAY (yellow); bottom row FILTER shut / open (orange), CRUSH (yellow), BREAK, SOLO (red), **LOOP EDIT** (violet, bright while open: the pad again closes it; dark with no loop on the track), ALL OFF (white). ALL OUT stays on the keys (SEQ + key); MUTE ALL is on LIVE 2. DRIVE and DRUMS ONLY stay on the keys; LOOP 1/32 by OCT+ from 1/16. Hold = while held; a short tap = latched. **Pressure** on a held filter / delay / crush: a light touch = 40 %, a full press = 100 % |
| pads in **SCENES** | top row + the bottom left: scenes 1–8 (on the next bar when playing; bright: the last one, dim: stored, dark: empty); **REC + pad** (or SHIFT + pad) SAVES (pink); then mute / unmute tracks 1–4, all four (fast red blink while all are out), **A VOL** (green swell while it runs) |
| pads in **MIDI** | 14 notes from C2 on **MIDI channel 16** only (USB and the MIDI OUT jack), no sound inside: for a drum machine or a sampler |
| pads + a layer button held | that layer's 16 slots, in any mode: GLO + pads 1–8 recall the scenes, 9–16 store them… |
| HOME + the 4th black key (G#3) | **LOOP EDIT**: the loop's notes one at a time (SELECT, a key = pitch, K1–K4 position / length / velocity / pitch, REC deletes, EDIT adds, EDIT held + keys: a chord) |
| **the 12 buttons on the right** | in the FM-1's order. Top: ARP, NOTE REPEAT = SEL, SCALE = ENV (undo), CHORD = LFO (redo), GLOBE = EDIT, BT = GLO. Below: PATCH = HOME, PARA = SAVE, FX, SEQ, PLAY, REC |
| **left buttons** | KNOB BANK = SHIFT, FADER BANK; **<** = TAP (held: MAP CONTROL), **>** = the pads' mode |
| **8 knobs** | K1 the track (SELECT), K2 the sound (PRESET), K3–K6 the FM-1's K1–K4, K7 the tempo, K8 MASTER |
| **pads** | their own mode only (CLIPS / DRUMS / PERFORM / SCENES / MIDI): they never follow a held layer button (the keys and the screen do) |
| **4 faders** | the levels of tracks 1 to 4 (100 % at 4/5 of the travel) |
| **FADER BANK** | goes round three banks: **levels** → **macros** ENERGY, SPACE, TENSION, DENSITY (LED lit) → **USER**, what MAP CONTROL gives them (LED blinking) |
| **HOME** + white key 8 (C4), HOME let go first | **SOUNDS**: which sounds PRESET offers. The screen stays open with HOME let go (both hands free). One line a family F1–F9: the whole line red = family hidden, “F2” blue = partly, green = all offered; a square a sound; on the chosen line, the chosen sound's name (and under the title its place “3/5”, its family and ON / HIDDEN). Each family's name takes its colour. SELECT the line, PRESET the sound, SEL offered (green) / hidden (red), OCT− / OCT+ the whole family hidden / offered. Last line **→ NEXT PAGE** (the help says "<- PRESET ->"): PRESET or OCT goes on to **MAP CONTROL** (OCT−: **OPTION CONTROL**), which have the same last line; a list longer than the screen has a scroll bar on the right. Any menu button (HOME, FX, ARP, SEQ, GLO, SAVE) closes and saves. A hidden sound still plays where it is; PRESET and the family jumps skip it |
| **FX** + white keys 1–7 | the knob pages at once (SOUND, MOOD, LIVE, SETUP, USER, EQ / DRUM EQ, DIST, in their colours) |
| **FX** + the 3rd black key (F#3), FX let go first | **FX RESET**: the line as made (effects off, unmuted, octave 0) |
| **FX** + the 1st black key (C#3), FX let go first | the pitch wheel: **BEND** ↔ **PAN** (kept). In PAN, the wheel moves the selected track left (up) and right (down), back to the centre at rest |
| **key velocity** | curved: soft playing gets more of the range (half linear, half square root) |
| **pitch wheel** | by default ±2 semitones on the selected track (at rest: none); set in MAP CONTROL |
| **mod wheel** | by default **MORPH** between the last two recalled scenes (otherwise aftertouch); settable |
| **pedal** | holds the notes (sustain) |
| K1–K4 | **FX held + a knob** (every page but SETUP): the other tracks, A included, come to the selected track's value in 5 detents (mint bars). The knob page shown (FX changes page: SOUND, MOOD (formerly MACRO: each track its own), LIVE, SETUP, USER, **EQ** (the master: BASS, MID, TREBLE, MID FREQ), DRUM EQ, **DIST** (green, a synth line or A: MODE TUBE / HARD / FOLD, DRIVE, CRUSH, VOLUME); order and pages shown: MAP CONTROL) |
| **SHIFT + K1–K4** | the LIVE page (MORPH, SWING, PUMP, LEVEL), without leaving the page shown |
| SELECT / PAGE / PRESETS | track / tempo / sound (like SELECT, ALGO, PRESET on the FM-1) |
| **MASTER** (8th encoder) | the overall volume |
| ENV | UNDO of the selected track; **SHIFT + ENV**: REDO (none on A: live only) |
| **SHIFT + SELECT** (or ARP + SELECT) | **SOUND EDIT**: every parameter of the sound, tempo-locked LFOs, modulation matrix (see the manual) |
| SELECT (held: tracks layer — its black keys as the FM-1's: 1st (C#3) MUTE ALL, 4th (G#3) A VOL; pressed: takes a waiting sound; held + SELECT knob: point at a line, from A: swap), SEQ (held: perform layer), FX (knob pages) | as on the FM-1 |
| HOME, SAVE, ARP, GLO, PLAY, REC, EDIT | as on the FM-1 ([05](https://github.com/Tom-Rfid/OpenVALive_FM-1/blob/dev/docs/_EN/05-using-the-fm1.md)) |
| **Bluetooth** | tapped: TAP tempo; **held half a second: MAP CONTROL** |
| **MIDI OUT** (TRS jack) | clock, START/STOP and notes: everything that goes out over USB goes out there too (CLOCK OUT: the clock goes on with the transport stopped; CLOCK IN / OUT kept by SAVE ALL) |
| **MIDI in** (USB) | notes play the selected track; a **Yamaha DX7 single voice `.syx` preset** becomes its sound and is kept as a USER sound ([DX7 .syx presets](#dx7-syx-presets)) |

### MAP CONTROL and OPTION CONTROL: the pages, what the faders, the wheels and the knobs do

**Hold the Bluetooth button** (or GLO + SEL): **MAP CONTROL** opens. First the knob pages in FX's order (PRESETS
moves one up / down, PAGE shows / hides it), then the knobs of MOOD, LIVE, EQ and USER (K1 to K4 each), FADER 1 to 4
(the USER bank) and the PITCH and MOD wheels. **HOME + white key 7 (B3)** opens **OPTION CONTROL**: DRUM KEYS (ORIGINAL /
GM), **PERC 1–6** (each D# / G# key of the drum keyboard, D#3 to G#5, its own percussion), KEYS ON SCREEN, HELP AT START (the help pages after the logo), **QUANTIZE** and **QUANT FORCE** (below), and for
T1–T4 and A the page a new sound brings (SAME PAGE: none). On a row **EDIT** puts its default back; the last row, MENU,
goes on to SOUNDS / MAP CONTROL / OPTION CONTROL with PRESETS or OCT. Kept when the page closes, without SAVE.

| In the page | Does |
|---|---|
| move a fader, a wheel, turn K1–K4 | picks its row (the fader or wheel keeps playing) |
| SELECT | previous / next row |
| PRESETS | the target: LEVEL, ENERGY, SPACE, TENSION, DENSITY, MORPH, SWING, PUMP, **FILTER, RESO, DRIVE, DELAY, CHORUS, CRUSH, DECAY**, SOUND (a knob of the track's sound), TEMPO (60–180), BEND, AFTER (aftertouch), **MIDI CC**, BASS, MID, TREBLE, MID FREQ (the master EQ), **PAN** (a track left / right, notched in the middle), -- (nothing) |
| PAGE | the option: the track (1–4, or the selected one), ALL (every track, for the effects), the sound's knob, the CC number (0–127, e.g. to play the T-8's controls) |
| EDIT | the row back to its default |
| tap Bluetooth, or a menu button (HOME, FX, ARP, SEQ, GLO, SAVE), or SEL | closes the page; the map is kept in the flash (and with SAVE) |

The **effects** hold their value on the chosen tracks while the control is up; **all the way down** (under 2 %),
the sounds are back as stored. Factory map: K1–K4 = FILTER, RESO, DELAY, CHORUS on the selected track; USER faders =
FILTER, DELAY, DRIVE, CRUSH on the whole mix; PITCH = BEND; MOD = MORPH.

Pad colours: effects **blue** (loops), **orange** (filter, delay, drive, crush), **red** (breaks), white (all off);
bright = running, medium = latched. GLO: stored scenes in blue, the last one lighter. SELECT: tracks in green (red =
muted). ARP: purple. SAVE: kept sounds in amber. DRUMS: red, a pad lights while hit. CLIPS: by the sound (red drums,
green acid, pink USER, blue the others), bright while playing, blinking red while taking. MIDI: white.

## Recording: four gestures (step by step: [06](06-recording-live.md))

Everything records while the transport plays (stopped: "PLAY FIRST"), on the selected track, always from bar line
to bar line. Each take is one undo step: ENV undoes it, LFO puts it back.

| I want to… | Gesture | What happens |
|---|---|---|
| **make a new loop** | **GLOBE tapped**, play, **GLOBE tapped** again | **LOOP REC.** The take starts on the bar line nearest the first press and ends on the bar line nearest the second, half a bar either side: press a little late and it starts on the next "1"; a little early and what you just played is in. Pressed late at the end, the bar being played is finished first. 1 to 12 bars (3, 5, 7 too). The track's old loop goes quiet while you play. On the right of the line: "3/4 BARS" (orange: 3 bars, the next guide at 4, a multiple of the track's loop), "4 BARS" in mint: the length that fits the other loops. |
| **keep what I just played** | **GLOBE held** 0.4 s | **GRAB.** Nothing to arm: the phrase you just played (back to your last bar of silence, 12 bars at most) becomes the loop, from the bar line of its first note to the bar line nearest the press. For free playing: jam, and grab the good bit. |
| **replace a passage** | **REC held** + keys | **PUNCH.** From the first key, the track's old loop goes quiet and what the playhead passes is replaced by what you play, until REC is let go ("PUNCH DONE"). |
| **add a layer** | **REC tapped** | **Overdub.** The loop runs and every pass adds what you play; REC again ends it. |

Tip: GRAB is easiest on an empty or muted track (the phrase becomes the loop without the old one in the way). On a track that plays, it replaces its loop: playing live over it then grabbing is a way to start a new layer.

Motion: **ARP or REC held + K1..K4**, the loop playing, records that knob's motion lane (a bar of movement, round
and round), aimed where MOTION K1..K4 says in OPTION CONTROL (CUTOFF, RESO, DELAY, PW at first); the notes stay as they
are. The track's line shows it in cyan while playing (violet stopped). ARP + the 1st black key clears it.

In OPTION CONTROL: **DELAY TIME SYNC** (the delays in note lengths at the tempo, the default) or FREE, **REVERB**
(a master reverb, OFF to 100 %) and **REVERB SIZE** (ROOM / HALL). A track unmuted while playing comes back on the next
bar (its number blinks until then). The SLICER perform key is the rhythmic gate (it cuts the second half of each
slice, in time).

Then LOOP EDIT (HOME + black key 4, or SEL + black key 3) shows the loop note by note.

On the pads: LIVE 2's LOOP REC pad does what GLOBE does (tapped / held); LIVE 1's pad 14 opens LOOP EDIT.

## Quantize: the loops in time, still played

When a take ends (REC off, CAPTURE, STOP), its notes are recalled to the grid in two steps:

1. **The start**: the take's first note goes on the nearest 16th, and the whole take moves with it. The gaps between
   your notes stay as you played them.
2. **The force**: each note then goes part of the way to its own 16th. QUANT FORCE says how far: **0 %** leaves your
   playing as it is, **100 %** puts every note on the grid (the "robot" sound), **60 %** (the default) brings a note
   played 30 ms late to 12 ms late: in time, and still played.

A note a third of a 16th or more from the grid (a triplet, a note pushed on purpose) stays where it is; a flam (two
hits within ~25 ms) moves as one. **AUTO** (the default) also finds rolls, three hits or more much closer than a
16th, and puts them on the 32nd or the 16th triplet, whichever their pace is nearer. **1/16** keeps the 16th
everywhere; **OFF** leaves everything as played. While the take runs you hear it as you play it; UNDO takes the whole
take back.

QUANTIZE and QUANT FORCE are settings, not live controls: **OPTION CONTROL** (HOME + white key 7, B3), kept with the
settings (a live set opened does not change them). EDIT on either row: AUTO at 60 %.

## A, the live line

Turn SELECT past track 4: the line **A** under the tracks turns mint. The keys then play A's own sound, live over the
loops and not recorded (PRESETS picks it among the synth sounds). Tap **ARP** for an arpeggio of the keys held: UP,
DOWN, UP/DOWN, RANDOM, OFF. With A selected, the perform effects, CLEAR and the Creative Engine act on every track (no
UNDO / REDO on A: it is live only); with a track selected, on that track only. SELECT + 5th pad mutes the four tracks (A plays on) and lets A
go; SELECT + 6th pad is CLEAR. A new LOOP length while one runs divides it (same start, as a DJ loop); let go, the music is back on the next 1/16, in time.

## DX7 .syx presets

Send the keyboard a **Yamaha DX7 single voice** over **USB MIDI** — any SysEx sender, or a `.syx` file holding one
voice (`F0 43 0n 00 01 1B … F7`, 163 bytes) — and the selected track **T1–T4** takes it as a VA sound. The voice is
read as a two operator FM pair: the two loudest operators are the carrier and the modulator, the modulator's level
opens the filter and its frequency ratio tunes OSC2, the modulator's detune is the fine tune, the two envelopes and
the LFOs follow the voice's, the feedback is the resonance. Both oscillators are triangles, the closest the VA has to
an operator's sine. It is an interpretation, not a conversion: the VA is not an FM engine. The pitch EG, the transpose,
the algorithm number and the operators' break points and curves are dropped (the VA has no such parameters), and
chorus, delay and phaser stay off.

The voice is kept at once as a **USER sound** (the flash, one short silence) and the track plays it: the first free
USER slot, or the imported sound the track already plays, so sending a preset again after editing it on the computer
replaces it instead of filling the eight. **SOUND EDIT** (SHIFT + SELECT) then edits it like any sound, and **SAVE + a
key** stores it again (keys 9–16: another slot). The screen says `DX7 USER n` with the DX7's name; the slot itself
shows `-- NA --` for its origin (the DX7's name has nowhere to live in a USER sound).

- **One voice per message**: a 32 voice bank (`F0 43 0n 09 20 00 … F7`) is refused (`DX7 .SYX — ONE VOICE AT A
  TIME`). A file of several single-voice messages gives one voice every ~150 ms (the parameters go to the sound a few
  at a time): let the sender leave that much between them, or the next voice is dropped.
- The same voice twice within a second is taken once (the SDK may hand the same bytes over twice).
- A **drum track** takes a synth sound first (INIT), then the voice.
- Tested on a computer only (host test, `fm1-base` and `smk37_open`): the way the SDK hands SysEx over is not tried on
  hardware yet.

## Syncing the Roland T-8

1. A **type A TRS-MIDI** cable from the SMK-37's MIDI OUT to the T-8's MIDI in (the T-8 is type A).
2. On the T-8: *MIDI Clock Sync* to **AUTO** (or **MIDI**).
3. On the SMK-37: **PATCH (HOME) + the 13th white key** (A4), PATCH let go first: CLOCK OUT on.
4. PLAY: the T-8 starts with OpenVALive, at the same tempo; STOP stops it.

Track 2's notes go out on channel 2: the T-8's bass plays them if it listens there.

## Test plan (the Elite first)

Mark each line ✅, ❌ (and what happens) or ? (unclear). The French version ([20](../_FR/02-le-smk37.md)) has the same
table; the steps are:

| # | Step | Expected |
|---|---|---|
| 0 | `fm1_install.py --port SMK --info`, install, `--info` again | `SMK-37 Elite_037` after |
| 1 | power on; play a key; power on holding HOME | splash then the FM-1 screen; sound; "SAFE START" |
| 2 | every key soft then hard; OCT; pads PERFORM (hold, tap, pressure); MODE (top right pad) to DRUMS, a pad pressed harder (roll); SCENES (REC + pad 2 stores at once; pad 2 recalls; the bottom row's 2nd pad mutes track 1); CLIPS (REC + pad 1, play, pad 1: once (SINGLE), pad 1 again: stop; pad 1 held then REC: LOOP, green / violet; pad 1: stop); DRUMS: REC held + pad 2 = kit 2; MIDI (channel 16, silent); faders; FADER BANK; wheels; pedal; the 8 encoders; SHIFT + K3; ENV / SHIFT + ENV; Bluetooth taps; button LEDs | as in the table above |
| 3 | REC; EDIT (CAPTURE); GLO + pads (scenes); GLO + PLAY (chain); ARP + pads | as on the FM-1 |
| 4 | T-8 on MIDI OUT, SELECT + pad 9, PLAY, change tempo, STOP | the T-8 follows |
| 5 | PARA (SAVE) + C#4 (SAVE ALL), PARA let go first; power off and on | the set comes back |
| 6 | a DAW: MIDI port, USB audio both ways | notes, clock and sound |
| 7 | 4 busy tracks | no crackles; CPU on screen under 80 % |
| 8 | (if needed) the workbench: *Switch to Open firmware* / *Restore factory V16* | M-VAVE's firmware back |

**For the Pro**: the same plan with the `-pro-` package. The Pro and the Elite share the board and the scanner in
M-VAVE's kit; the SDK handles the model differences.

## Building it yourself

```bash
bash ~/fm1-base/tools/get_toolchain.sh                    # JieLi's Linux toolchain (JIELI_TOOLCHAIN)
git clone https://github.com/m-vave/smk37_open ~/smk37_open
git -C ~/smk37_open checkout $(cat targets/smk37/SMK37_OPEN_COMMIT)
python3 targets/smk37/build.py --model elite --smk37-open ~/smk37_open --fm1-base ~/fm1-base
python3 targets/smk37/build.py --test --smk37-open ~/smk37_open --fm1-base ~/fm1-base   # no toolchain needed
```

The script does what M-VAVE's `sdk/Build.ps1` does on Windows: compiles our files and M-VAVE's scanner, links with
the SDK, and packs with the SDK's update loader (a package writer ported from `Package.cs`, MIT). It checks that the
SDK's heap keeps its 48 KiB (listing what takes the RAM otherwise) and that the interrupts and the panel scan sit in internal RAM. The package writer gives byte-identical files to M-VAVE's `Package.cs` (checked with mono on a test image, 17 Nov 2026).

How it is made: [targets/smk37/README.md](../../targets/smk37/README.md).

**Themes** (OpenVALive CORE's `va/profiles/`: kids...): `--profile kids` builds that theme's firmware from the same
code (`build/elite-kids/openvalive-smk37-elite-kids-X.fwsc`, its own build id; `--test --profile kids` the host test).
CI builds electro and every theme, for the Elite and the Pro: `OpenVALive-SMK37-Elite-Kids-X.zip` and so on, with the
same installers.
