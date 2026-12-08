# Changelog

# Unreleased — DX7 `.syx` presets (branch `edit-preset`, on 0.3.0)

- **DX7 `.syx` presets**: a Yamaha DX7 single voice dump sent over USB MIDI (`F0 43 0n 00 01 1B … F7`) becomes a VA
  sound on the selected track, kept at once as a **USER sound**; SOUND EDIT then edits it and SAVE + a key stores it
  again. The preset is read as a two operator FM pair: the two loudest operators are the carrier and the modulator,
  the modulator's level opens the filter and its ratio tunes OSC2, the envelopes and the LFOs follow the voice's.
  32 voice banks are refused (one voice at a time). New: `targets/smk37/dx7_syx.c` (the SysEx reader, no engine in
  it), `dx7_va_map.c` (the VA mapping, after the app so the DSP's fixed sample rate is kept).
- Host test: 161 checks (a `.syx` voice cut anywhere, its name, the mapping on the track, the USER sound in the
  flash, editing it, the same voice twice, a bank refused, another SysEx left alone), with fm1-base and smk37_open on
  the PC. Not on a real SMK-37 yet, and the MIDI delivery of SysEx is the SDK's: check it on hardware.
- Each track's delay is 32 samples shorter than 0.3.0's (1408 off 16 384; only delay times past ~0.34 s clamp): the
  reader's buffers had taken the SDK's heap to 57 548 B, under the 57 800 `build.py` needs. Built for both models
  locally with the JieLi toolchain: app image 323 796 / 453 921 bytes, flash 344 064 B, heap 57 804 B.

# Next (dev)

# v0.3.0 — 7 December 2026 (OpenVALive CORE v0.4.0)

## 7 December 2026 — 0.3.0: the live release

What the 0.2.x previews of the motion branch brought, tried on the keyboards.

- **Recording**: LOOP REC from bar line to bar line (GLOBE tapped, 1 to 12 bars, examples in the guide), GRAB (GLOBE
  held: the phrase just played becomes the loop), PUNCH (REC held + keys), overdub (REC tapped). The first loop sets
  the empty tracks; a loop's "1" is at the left of its line wherever it was started; QUANT keeps slides and fast notes.
- **Motion lanes**: ARP or REC held + K1..K4 records that knob's movement, four lanes a track (MOTION K1..K4 in OPTION
  CONTROL).
- **Layers rearranged**: FX + keys 1–7 go straight to the knob pages; SEL has MUTE OTHERS, ROTATE / REVERSE and
  UNMUTE ON BAR / LOOP; ARP the creative gestures; HOME the quick settings (CLOCK, FULL MIDI, drum keys).
- **Sound**: DELAY SYNC (note lengths at the tempo), a master REVERB (ROOM / HALL), Morph that leaves the mutes alone.
- **Never lost**: the live set saves itself when stopped (SAVE ALL still there); an empty scene says so.
- **Kids**: its own firmware (logo, sounds, MAX VOLUME), in the release v0.3.0-kids.

## 6 December 2026 — 0.2.10: Morph leaves the mutes alone, TEMPO keeps the header's right

- MORPH (knob or wheel) no longer brings muted tracks back; a scene recall and XFADE still take the scene's mutes.
- Turning the tempo: TEMPO on the left, MASTER, CPU, the transport and the BPM (bright, bold) stay on the right.

## 6 December 2026 — 0.2.9: UNMUTE ON BAR / LOOP

- SEL + the 2nd black key: an unmute while playing waits for the next bar (BAR) or for the start of the track's own
  loop (LP); kept with the settings. The waiting track's number and notes blink fast.

## 6 December 2026 — 0.2.8: FX page shortcuts, SEL / ARP / HOME rearranged

- FX + keys 1–7: the knob pages at once; FX RESET on the 3rd black key, PAN (SMK-37) on the 1st.
- SEL: MO (MUTE OTHERS), ROTATE < / >, REVERSE, EUCLID on keys 11–16. ARP: the other creative gestures on keys 1–12.
- HOME: CLOCK IN / OUT, FULL MIDI, DRUMS ORIGINAL / GM on the right.
- An unmute waiting for its bar blinks fast (keys, screen keyboard, SMK-37 pads).

## 6 December 2026 — 0.2.7: the live set kept by itself, clearer layer names (branch motion, CORE e33dd5b)

- The live set is saved by itself: stopped, 3 s after the last change (SAVE ALL still there; not after a SAFE START).
- GLO + an empty scene: "SCENE n EMPTY" in red, nothing done.
- On-screen key names: MUTE across SEL's keys 1–4, LOAD / SAVE across the scenes' and USER sounds' keys; SAVE's
  title "T1 SAVE SOUND"; let go to take it: an arrow up and a push button.

## 6 December 2026 — 0.2.6: a loop's "1" at the left, QUANT for slides, perform loops (branch motion, CORE 7f1482a)

- A LOOP REC take or a GRAB started on any bar: its first bar is the loop's start, at the left of the track line (the
  notes at the left showed nowhere when the loop came round). While a take records, the old notes dim and the take's
  notes show bright where they are played. LOOP EDIT's playhead from the loop's "1".
- QUANT: a slide across the keys keeps its rhythm, a fast double stays two notes, no same-pitch overlap.
- Perform loops divide the running loop again (same start) and let go on the next 1/16; a muted track comes back
  with its loop.

## 5 December 2026 — DELAY SYNC, master reverb, unmutes on the bar (branch motion, CORE 03dac69)

- OPTION CONTROL: DELAY TIME SYNC / FREE, REVERB (OFF..100 %), REVERB SIZE (ROOM / HALL); a track unmuted while
  playing comes back on the next bar. SMK-37: the delays 896 samples shorter for the reverb's RAM (longest 0.340 s).

## 4 December 2026 — motion lanes v2 (branch motion, CORE 9f91b89)

- ARP or REC held + K1..K4, the loop playing: that knob's motion lane (MOTION K1..K4 in OPTION CONTROL); the track's
  line shows it (cyan playing, violet stopped). CREATIVE FORCE in OPTION CONTROL (was ARP + K1).

## 4 December 2026 — faders on the LEVEL knob's scale

- The faders (TRACK LEVELS) now cover the LEVEL knob's range: the top = 100 %, as the FX page shows it (it said
  125 % in the title and 83 % on the page). Unity at 2/3 of the travel.

## 4 December 2026 — LOOP REC bar line to bar line, GRAB on GLOBE held (CORE 2afc8d3)

- **GLOBE tapped**: LOOP REC from the bar line nearest the press to the bar line nearest GLOBE again, 1..12 bars
  ("3/4 BARS" / "4 BARS" on the line). **GLOBE held 0.4 s: GRAB**, the phrase just played becomes the loop.
- LIVE 2's LOOP REC pad does the same: tapped LOOP REC, held GRAB (FREE LOOP and its double tap are gone).
- Test plan 3.2 / 3.2b / 3.2c rewritten.

## 4 December 2026 — PUNCH on REC held (CORE d49cd16)

- **REC held + keys** (any key, the leftmost too): PUNCH, the old loop quiet and replaced, until REC is let go.
  REC + white key 1 (RESET) is gone: SEL's CLEAR TRACK does it. GLOBE held no longer punches.

## 4 December 2026 — GLOBE held + keys: the PUNCH works on the SMK-37 (CORE 7b239d0)

- The SMK-37 plays its keys itself and never started the punch: GLOBE held only silenced the old loop. Now GLOBE
  held + a key records over the track until GLOBE is let go, as on the FM-1.

## 4 December 2026 — pads: LOOP EDIT on LIVE 1, FREE LOOP on LIVE 2's LOOP REC (CORE ec29a9e)

- LIVE 1 (PERFORM), pad 14: **LOOP EDIT** in ALL OUT's place (violet, bright while open; the pad again closes it).
  ALL OUT stays on the keys (SEQ + key); MUTE ALL is on LIVE 2.
- LIVE 2, LOOP REC pad: tapped twice quickly, FREE LOOP, as GLOBE; armed, the track's old loop goes quiet, as GLOBE.

## 3 December 2026 — CORE b057b65: FREE LOOP, "HOLD = PUNCH"

- EDIT (GLOBE on the SMK-37) tapped twice within 0.4 s: FREE LOOP, its own length in whole bars from the first note
  to EDIT (1 to 12), yellow on the line; the track's next reference. Held without a note: "HOLD = PUNCH" in orange.
## 3 December 2026 — dev-kids: themes; va: CORE dev-kids 068aeaf

- **A firmware per theme** (OpenVALive CORE `profiles/`): electro as before, and **kids** (`openvalive-smk37-<model>-kids-X.fwsc`, `OpenVALive-SMK37-<Model>-Kids-X.zip`):
  its 54 sounds in 8 families (20 of its own, synthesised), its toy-block boot picture, MAX VOLUME 70 % and SCALE LOCK
  PENTA at start. Built by `python3 targets/smk37/build.py --model elite --profile kids ...`; CI builds both.
- OPTION CONTROL: **MAX VOLUME** (the MASTER's ceiling) and **SCALE LOCK** (OFF / MAJOR / MINOR / PENTA / PENTA MIN /
  BLUES), for every theme. Doc 21 = CORE's doc 19.
- Tests: the host test in the kids build too (electro settings on kids: its sounds and limits, the rest kept).

## 3 December 2026 — dev-sons: dev merged in; va: CORE 54a25e3 (sounds.conf, fixed sound numbers, settings OLSI)

- The sounds' numbers are fixed for good (drum kits from 96, USER from 112); settings "OLSI" read the OLSH of the
  dev-sons previews and every older format. The host test checks an OLSH (sounds, hidden sounds, pad kit, USER origin,
  QUANT, CLOCK). dev-sounds is dropped: its settings go back to the defaults.

## 3 December 2026 — install from the browser

- `web/install/` (from the `web-install` branch): Chrome or Edge, Web MIDI, the same update as FLASH-SMK37.bat, now
  on the site at `/install/` and linked from the home page; what to do when it does not work in an orange box at the
  end. Its test runs in CI against a simulated SMK-37. Guide (doc 02): "Installing from the browser".

## 3 December 2026 — CORE 5204735: LOOP REC, an elastic take (4 → 8 → 12 bars)

- The take keeps the track's own length and grows by it when played past the point it started from (an 8th after
  it: the phrase's end on the "1"); silent there, it plays itself back, a note reopens it, a round untouched ends it.
  The line orange while it grows, its bars on the right. Loops up to 12 bars.

## 3 December 2026 — CORE 4264873: LOOP REC and the punch, the track's old loop goes quiet

- From EDIT (GLOBE on the SMK-37) pressed to the take's end, the selected track's old loop is silent: only the keys
  and the take sound, the other tracks play on. Another line selected ends the take on its own track.

## 2 December 2026 — M-FLASHER MODE in OPTION CONTROL; the firmware may grow to 0x73000; doc 23 (the memory)

- OPTION CONTROL → M-FLASHER MODE (CORE 35cbe75): PRESETS turned twice within 3 s, the chip's update mode for
  M-Flasher (backup, restore); nothing at power-on.
- `FLASH_MAX_FOR_MIDI_UPDATE` 0x73000 (the whole room): every size from 0x51000 to 0x73000 updated over MIDI on the
  keyboard, each from the one before and back; what stopped it before was SEQ + REC at power-on.
- Doc 23 (EN/FR): the flash map (boot head, firmware, VM, BTIF, USER area with OpenVALive's settings and the factory
  calibration, key_mac), the RAM, what was taken out (Bluetooth, SEQ + REC), the FM-1 beside it.

## 1 December 2026 — QUANTIZE AUTO and its force, in OPTION CONTROL (CORE 1497892; tried on the keyboard 2 Dec: it works)

- When a take ends, its first note goes on the 16th with the whole take, then each note QUANT FORCE % of the way to
  its grid line (60 % by default); triplets and pushed notes stay, a flam moves as one; AUTO (default) puts rolls on
  the 32nd or the 16th triplet. QUANTIZE (OFF / 1/16 / AUTO) and QUANT FORCE are OPTION CONTROL rows, kept with the
  settings; SETUP's K3 and SEL's 7th white key (QNT) are free. Docs: the user guide's "Quantize" section, doc 21, 22.

## 1 December 2026 — branch dev-sons (on dev-tribal, with evo)

- CORE dev-sons: 13 new synth sounds (PWM PAD, SYNTH BASS, FAT MONO, FOREST BASS, AIRPORT PAD, BREATH, OB BRASS,
  HARP, GLASS, DUNGEON, MUSIC BOX, ACID FOLD, LIVING PAD), kits DRUMS 606 and DRUMS PSY: 81 factory sounds; settings
  OLSH (0.1.x's and dev-tribal's migrate); the level classes (CORE tools/levels, doc 23).
- REC held on DRUMS pads: the seven kits on the top row; the host test follows. Docs 02, 22, README.

## 1 December 2026 — branch evo (preview, not released): CORE evo

- OpenVALive CORE evo: the **DIST** page, **motion lanes** (ARP held + encoder 4), the creative **FORCE** (ARP held +
  encoder 3), CLOCK IN / OUT kept by SAVE ALL and the clock sent while stopped (CORE's CHANGELOG).
- `APP_DELAY_LEN` 15968 (64 samples shorter: the delays 0.362 s): the SDK's heap 58188 B (CI build), the image
  within 0x51000.
- Docs: 02, 21, 22 (MCL, the DIST screen).

# v0.1.2 — 27 November 2026

- The package identity is now `SMK-37 Elite_037` / `SMK-37 Pro_037`: the model and The Firmware Hub's number, three
  digits, as M-UPGRADE and the hub expect (OberVave: `SMK-37 Elite_95N`). Until 0.1.1: `SMK-37 Elite_8XXYYZZ`.
- `smk37_install.py` announces the update (cmd 49 / 50) whenever the keyboard tells its update state, and installs
  without it on M-VAVE's own firmware.

# v0.1.1 — 27 November 2026

- `MFLASHER-SMK37.bat` in the zip: beside M-Flasher.exe, installs OpenVALive on a keyboard in UPDATE MODE (SEQ + REC
  held at power-on, on the firmwares that have it). The guide explains both ways: M-Flasher from UPDATE MODE, then
  FLASH-SMK37.bat over MIDI for every update (kept: it also installs another firmware from OpenVALive).
- `fmhub.json`: the card image (docs/img/smk37-card.png) and the visual guide.

## 27 November 2026 — the MIDI update again; SEQ + REC at power-on taken out

- LIVE 1 / LIVE 2 taken: the pads' map stays on the screen until a button or a pad is touched (no time limit; the
  keys and knobs leave it).
- SEQ + REC at power-on (the chip's update mode, a7f11db) taken out: the firmwares with it stopped the MIDI update when
  they read the update loader, 20 November's without it updated. Recovery: jieli-usbkey-unbrick + M-Flasher.
- The DSP compiled -Os (the flash image 0x50000); build.py refuses an image past 0x51000.

## 26 November 2026 — CORE 8416fe9: MOOD per track, FX held aligns the tracks, a taken sound in green, BLEEP / METAL levels

- MACRO renamed MOOD, each track its own; USER's knobs on the selected track keep a value per track; FX held + a knob:
  the other tracks come to its value in five detents (mint bars); a sound taken: the title green with a check mark.
- BLEEP 20 % louder, METAL 10 % softer. (CORE's CHANGELOG has the details.)

## 26 November 2026 — LIVE 2 reworked; the pads' map after a change of mode; FLASH-SMK37.bat works again

- The install over USB-MIDI stopped with "stopped answering after 9 requests; nothing was written": the SMK-37's
  firmware (an SMK37 OPEN SDK one, ours too) takes only a package it has been told about, as M-VAVE's workbench does.
  `smk37_install.py` (in the zip, used by FLASH-SMK37.bat) tells it first: cmd 49 (its state), cmd 50 (the image's
  length, the build id, `NAME.build_id` beside the package). Tested against a simulated SMK-37 (tests/install_test.py).

- LIVE 2: TAP and the scene pads gone; MOD (what the mod wheel does, in turn: MORPH, FILTER, DELAY, CRUSH, DRIVE, PAN of
  the selected track, the pad in its colour), A VOL, 1/2 (the loop half as long), PAGE (the knobs' next page, in its
  colour). Colours: mutes green, MUTE ALL pink, CLEAR TRACK white, LOOP REC red (blinking while armed, mint held).
- Titles "LIVE 1 LOOP" / "LIVE 2 MUTE"; a mode taken shows its pads' map 4 s, or until anything is touched.

## 26 November 2026 — the firmware update gets its RAM back

- The MIDI update stopped after 9 requests (the SDK's heap at 54.6 KB): the tracks' delay buffers are 1024 samples
  shorter (8 KB back; only delay times past 0.35 s clamp) and the build now refuses less than 60 KB of heap.

## 26 November 2026 — the pads' LIVE 2 mode

- A pad mode LIVE 2 (violet), right after PERFORM (now called LIVE 1): MUTE 1–4 (the tracks' own mutes), MUTE ALL,
  RESTART, CLEAR TRACK on top; LOOP REC, UNDO, REDO, TAP, the previous / next stored scene, A VOL below.
- In LIVE 1 and LIVE 2, the bottom right pad switches between them (green, "LV2" / "LV1" on the pads' map); it is
  REC (red) in the other modes.

## 20 November 2026 — the sounds levelled by measure; the slicer on a track; SEL and SEQ rearranged

- Every synth sound levelled by measure (`tools/level_sounds.py`: a K-weighted level, each note by its loudest 100 ms,
  to the median, 3 dB of headroom at the peak): 50 of 59 within 0.1 dB; it replaces the levels set by ear today.
- SLICER: the selected track only (on A, the whole mix as before); OCT- / OCT+ while it runs: 1/4 … 1/64.
- SEL layer: A VOL on the 6th white key, CLEAR TRACK on the 4th black key (red name), LOOP EDIT on the 3rd black key
  (at once). SEL + SELECT: "SWAP TRACK" / "SELECT LINE" in the title; OCT- / OCT+ give it up.
- SEQ layer in groups: the loops, SLICER, DELAY (time), FILTER shut / open, DRIVE, CRUSH, the cuts, OFF; the names
  coloured by group. FX: the drum keys ORIGINAL / GM on the 6th / 7th white keys.
- SEQ lit with FX and SEL; SAVE no longer lit for something to save (its SAVE ALL key blinks).
- The C lines on the screen keyboard 2 pixels wide.
- A setting kept at once (HELP AT START...) is written with the sound paused and tried again if the flash refuses.
- SAVE can go in one step behind a fade (APP_SAVE_ONE_GO, the SMK-37).
- SMK-37 pads: PERFORM mint, CLIPS yellow; PERFORM grouped by colour (cyan loops blinking at their length, violet
  slicer, yellow delay / crush, orange filters, red cuts); REC + pad acts at once; a clip pad again stops it, held then
  REC = LOOP; the take blinks every 1/4 s; rolls go faster a step at a time (no more straight to 1/32); a pad's
  pressure acts on its effect's own track.
- SMK-37 boot: the pads off before the screen's set-up; the light starts on the top left pad; a pad pressed then ends
  the logo and the help and does nothing else; every pad off half a second after.
- SMK-37: SAVE ALL in one go behind a short fade (it stuttered).

## 20 November 2026 — bigger key names on the screen keyboard

- The keys' names on the screen keyboard in a 5x7 font (was 3x5): easier to read. The black keys are 20 % shorter
  from the bottom, so the white keys' names sit under them.
- SMK-37: the light going round the pads during the logo flows round the colour wheel (red, orange, yellow, mint,
  blue, violet), a step a lap, the trail keeping the light's colour.
- SMK-37: the pads' LED chain ends each update with a low reset too, so the colours latch at once: the top left pad
  took a stray bit at the start of the next update and flashed green or showed old colours.
- SMK-37 host test: pictures of the screen keyboard (SMK_SHOTS).

## 20 November 2026 — SEQ + REC at power-on: the update mode

- SEQ + REC held while switching on: "UPDATE MODE" on the screen and the chip's own USB loader (download mode), checked
  before the app starts. M-Flasher then writes a firmware from any computer, with no USB key and nothing opened (the
  same keys as m-bootloader's, which takes them first when installed).

## 20 November 2026 — the top left pad no longer flashes green during the logo

- The pads' LED chain gets a longer reset before each update (200 bytes, was 36): the top left pad, first on the
  chain, flashed green during the logo and the help.
- LOAD USER (CORE) takes the sound at once, also while the loop plays.

## 20 November 2026 — sound levels evened out

- Louder: DEEP SUB, ARP and DUB CHORD by 20 %; RUBBER, PLUCK, POLY, VINTAGE KEYS, LUTE and the whole F7 family (PAD,
  STRINGS, DEEP PAD, STRINGS 70, CHOIR, SWEEP, FLUTE, WHALE) by 10 %.
- Softer: PSY BASS by 20 %; the whole F9 family (DRONE, RUMBLE, WIND, HOLD, CREAK, GRUNGE, SCREECH) by 5 %.

## 20 November 2026 — the pads' light during the logo: slower, with a trail

- During the logo and the help pages, one light goes round the 16 pads clockwise, one lap in 1.6 s (it was 1 s),
  with a trail fading on the three pads behind it; each lap in the next mode's colour.

## 20 November 2026 — the help pages go by themselves; GOA LEAD and METAL 10 % lower; MODE held shows the pads' map

- The help pages go by themselves after three rounds (six pages, 18 s).
- GOA LEAD and METAL 10 % lower.
- SMK-37: MODE held alone a moment shows the pads' map on the screen, in place of the scope (each pad in its colour
  with its short name, MODE and REC framed); letting it go keeps the mode, a tap still changes it. (CORE: a target may
  draw in place of the scope, APP_SCOPE_OVERLAY.)

## 20 November 2026 — the pads during the logo

- During the logo and the help pages, two pads go round the 16 clockwise, one lap a second, in the next mode's
  colour each lap (it was a wave over every pad, which looked like a fault).

## 20 November 2026 — nine new families; SEL on the help pages turns them off

- The 65 sounds in nine families, the most played first in each: ACID, BASS, DRUMS, PERC (short tones), LEAD, KEYS
  (stabs, chords, keys), SOFT, FX, DARK (drones and the harsh ones); USER last. The sounds' numbers in saves are kept.
- On the help pages SEL (NOTE on the SMK-37) turns HELP AT START off for good ("SEL: NO HELP AT START"), and that
  press does nothing else (no tracks layer); another button closes them.

## 20 November 2026 — LOOP REC on EDIT, SAVE on A, sounds

- EDIT tapped while playing arms a loop take: the first note starts it (the line paints green), EDIT again or a menu
  button ends it, and everything played since the first note becomes the loop, to the end of the take (Live Core:
  LIVE_CAPTURE_ARM, LIVE_CAPTURE b = 1). EDIT held + notes is still the punch, over what was there.
- SAVE + SU1–SU8 on A keeps A's own sound (it took the last track's).
- CLICK, DROPS and BLIP longer and louder, DUB CHORD as loud as the other chords, RAVE SAX brassier (two saws, the
  filter blown open on the attack, the pitch scooping up, drive).

## 20 November 2026 — help page KEY COLOURS redrawn; doc 22 and the README at a glance

- KEY COLOURS shows do ré mi (do# ré# neutral) in each colour; pink reads ON RELEASE, LET GO BTN MENU FIRST, THEN KEY,
  with green arrows up.
- Doc 22 (EN / FR): the key colours, the help pages, every layer with its keys' names, the buttons, the set-up
  menus, the pads and the sound families, with the firmware's screens; the README shows it at a glance.

## 20 November 2026 — help pages at start

- After the logo, two help pages in turn every 3 s: KEY COLOURS (blue set-up screens, pink on release, mint ready)
  and IN PLAY (EDIT: push FULL LOOP AT END, hold PART LIVE LOOP; REC: LIVE OVERDUB, adds notes on top). Notes and
  SEL (NOTE on the SMK-37) leave them up; any other button or a knob closes them and does its job. A logo cut short
  skips them. OPTION CONTROL: HELP AT START ON / OFF (in a byte that was padding: the settings format stays OLSF).

## 20 November 2026 — key names on the screen keyboard

- The screen keyboard writes each key's name, 3 characters at most, stacked down the key in a 3x5 font (white keys
  at the bottom, every name starting on the same line; black keys at the top). Some names are coloured: E3–E5 and
  SV1–SV8 yellow, STP / FX's RST / T-1 / O- red, HOME's RST / T+1 / O+ green. A dark orange line marks each C.
- SAVE ALL moves to the 6th black key (C#4), between LOAD 8 and SAVE 1.

## 20 November 2026 — WORLD family, RAVE SAX, LUTE, FLUTE, BAGPIPE, DROPS (65 sounds)

- New family **WORLD** (instruments in the module's electro / underground style): RAVE SAX, LUTE, FLUTE, BAGPIPE.
  DROPS (water drops) joins MINIMAL. Nine factory families F1–F9, then USER shown as "US".
- Settings OLSF: the drum kits and USER sounds 5 higher, OLSE / OLSD moved (hidden sounds, USER origins too).

## 20 November 2026 — USER sounds named after their origin

- A USER sound shows the factory sound it was made from: "U3 ACID 303" (in place of "F9 USER 3"); one kept before
  shows "U3 -- NA --". Settings OLSE (OLSD moved, the origins unknown).

## 20 November 2026 — SLICER, LOOP 1/32 by OCT+, effects at once

- PERFORM key 6 is the **SLICER** (the whole mix cut in 1/16s on the beat, smoothed edges). LOOP 1/32 has no key:
  OCT+ from LOOP 1/16 reaches it, OCT- comes back.
- On a track, only the loops are valid on release (SEQ let go first); the effects and breaks (SLICER, filters, delay,
  DRIVE, CRUSH, BREAK, SOLO...) act at once: hold = while held, tap = latched.
- PERFORM pads: SLICER in, DRUMS ONLY out (DRIVE was already out). Host test: 101 checks.

## 20 November 2026 — 12 new sounds (60), families by style and dynamics

- New: PLATE (struck metal sheet), DUB CHORD, DEEP STAB, DEEP PAD, RUMBLE (deep, dub, underground), BOOM (808-style
  bass), RUBBER, BLEEP, CLICK (minimal), SQUELCH (between acid and techno), GOA LEAD, HOOVER (psytrance, rave).
- Families: ACID, BASSES, DRUMS, PUNCH (leads, stabs, keys: GOA LEAD, HOOVER, ARP join), MINIMAL (RUBBER, BLEEP,
  CLICK, BLIP, METAL), UNDER (deep, dub, underground), SFX (ZAP and LASER join the transitions), SOFT, USER.
- Settings OLSD: the drum kits and USER sounds 12 higher, older settings moved (hidden sounds too).

## 20 November 2026 — CAPTURE only on an empty track, METAL rings

- CAPTURE's green line (EDIT blinking fast) starts only on a track without a loop: after a REC take, the next note
  no longer starts it. Simulator script capture.txt.
- METAL rings on while held and after (longer decay and release, a little chorus and echo).

## 20 November 2026 — STAB, PLUCK, RISER

- STAB and PLUCK hold with the keys (a body after the attack, a longer release) instead of a 200 ms blip; RISER is
  heard at once (shorter attack, the filter a little open).

## 20 November 2026 — more RAM for the firmware update, CAPTURE shows what it takes

- Playing on the selected track (not recording), from the first note the line paints green as the playhead goes (what
  CAPTURE would take: you see when the loop comes round), the red infinity sign shows and EDIT blinks fast; CAPTURE
  (EDIT tapped) puts the line back at once. A stop, REC or another line ends it too.
- Clips keep their notes in one pool (160 notes for the 14): 3 KB of RAM less.
- The firmware update did not start from the 20 November builds (0 requests): the SDK's heap had shrunk from 58 KB to
  52 KB (clips, the pads' kit). Clips' pool and smaller MIDI rings give 4.4 KB back; the build now refuses less than
  54 KB of heap.

## 20 November 2026 — REC + key 1: RESET

- REC is a layer too: REC + the leftmost white key, REC let go first, RESETs (clears) the selected track's loop (ENV
  undoes it). REC alone now acts on release.
- Drum pad rolls need a firm press (a hand resting on a pad no longer rolls at 1/32).

## 20 November 2026 — families: PSY BASS with the basses, PSY before USER

- PSY BASS joins the basses (F2) and holds as long as the key. The psy hits (ZAP, LASER, BLIP, METAL, ARP) go to F8,
  just before USER: ACID, BASSES, DRUMS, PUNCH, SFX, UNDER, SOFT, PSY, USER.

## 20 November 2026 — no breathing

- Lights and the screen keyboard: offered but not on = dim (steady), on = lit, a few blink fast (MUTE ALL...);
  nothing breathes any more (keys, buttons, A VOL).

## 20 November 2026 — pads at power-on, MODE / REC held

- At power-on the pads go off at once, then a wave (mint on top, orange below) while the boot screen shows.
- Fixed: MODE or REC held made a roll (a repeated note, "ROLL 1/32"): the set-up pads take no pressure.
- DRUMS and MIDI: the pads off until hit. And OpenVALive CORE's changes (hints, HOME keys, CAPTURE, sounds).

## 20 November 2026 — scroll bars, NEXT PAGE

- MAP CONTROL, OPTION CONTROL and SOUND EDIT show a scroll bar on the right when their list is longer than the screen.
- The menus' last line is "→ NEXT PAGE" (was MENU); on it, the help says "<- PRESET ->".

## 20 November 2026 — SAVE ALL is a key

- SAVE alone saves nothing any more: SAVE + the 1st black key = **SAVE ALL** (blinking when something is to be
  saved). Every SAVE-layer key is valid on release (SAVE let go first): LOAD USER 1–8, SAVE USER 1–8, SAVE ALL.
- On a screen keyboard: LOAD keys violet when they hold a sound, grey when empty.

## 20 November 2026 — SAVE in steps, colours by meaning

As OpenVALive CORE: SAVE in steps (each pause short, only what changed), SAVE not lit by a mute, FX / NOTE REPEAT
lit, GLOBE lit while playing, A VOL valid on release; the screen keyboard's colours (yellow pressed, violet on, mint
offered, pink valid on release, blue set-up). The SMK-37's LEDs have one level: no breathing on its buttons.

## 20 November 2026 — SINGLE / LOOP clips, the pads' own drum kit, LOAD / SAVE

- CLIPS: a tap plays once (SINGLE); MODE + pad, or the pad held then MODE, latches a LOOP from the next beat
  (blinking green / violet); a tap lets it go.
- DRUMS: the pads have their own kit (MIDI channel 10); REC held shows the five kits, REC + pad chooses (kept).
- SCENES: REC held, the save pads pink. SAVE / GLO: LOAD keys 1–8, SAVE keys 9–16 (pink on screen); held keys
  yellow, muted tracks red. Host test: 97 checks.

## 20 November 2026 — the pads redone: MODE, REC, CLIPS, DRUMS, MIDI

- The two right pads set up the others: **MODE** (top right, a tap: CLIPS → DRUMS → PERFORM → SCENES → MIDI, in the
  mode's colour) and **REC** (bottom right: REC + pad, REC let go first, records a clip or stores a scene).
- **CLIPS**: 14 phrases on a pad; the take starts at the first note, any pad / button ends it, its own pad plays it;
  rounded to the beat, 4 bars at most; MODE + pad starts on the beat; SHIFT + pad deletes. Colours by sound.
- **DRUMS** replaces PLAY (the pads no longer copy the keyboard): the first drum track, kick bottom left, rolls kept.
- **PERFORM** on 14 pads (LOOP 1/32 and DRIVE stay on the keys); **MIDI**: channel 16 only.
- Fixed: keys played at power-on did not end the boot logo. PERFORM's title: "∞ DIV / FILTER".
- Host test: 90 checks (clips, REC valid on release, MODE, MIDI, DRUMS, the boot screen).
- OPTION CONTROL: **PLAY MODE** LIVE (default) / FULL MIDI. Doc 21: the FM-1 ↔ SMK-37 controls side by side.

## 20 November 2026 — breathing keys on the screen keyboard

As on the FM-1, on the screen keyboard (the SMK-37's LEDs have one level).

## 20 November 2026 — the SMK-37's own names on screen

- The screen names the SMK-37's buttons (NOTE, GLOBE, PARA, PATCH, BT, SCALE, CHORD, PAGE, PRESETS). With the
  FM-1's changes: HOME (PATCH) + white keys 8–10, titles, REC / CAPTURE while playing.

## 19 November 2026 — SEL (NOTE REPEAT) valid on release, lights, drum levels

As on the FM-1; NOTE REPEAT blinks fast while a sound waits for it. Host test: every layer valid on release (ARP,
SEQ, GLO, SEL).

## 19 November 2026 — A plays its own sound, SAVE in one pause, chords

- Fixed: with A selected, the keys and the pads played the last track's sound (T4) instead of A's own; now A's voice
  (MIDI channel 5), as on the FM-1. Host test: a key held while moving to A, then a key on A.
- SAVE (PARA): one short silence instead of a choppy sound (the flash writes pause the audio).
- GLOBE (EDIT) blinks while recording; the infinity sign shows with the pink line; LOOP EDIT chords; UNDER.

## 19 November 2026 — 12 new sounds, families by character

As on the FM-1 (48 sounds; ACID, PSY, BASSES, DRUMS, PUNCH, SFX, DARK, SOFT, USER).

## 19 November 2026 — recording's pink from the first note

As on the FM-1.

## 19 November 2026 — lights checked, PAN target

As on the FM-1; the screen keyboard shows the black keys too (checked in the host test).

## 19 November 2026 — new sounds, MAP CONTROL, OPTION CONTROL, EQ page

As on the FM-1; PERC 1–6 (D#3 to G#5). The Bluetooth button held opens MAP CONTROL.

## 19 November 2026 — A VOL, MUTE ALL on a black key

- SELECT held: the black keys act as the FM-1's (1st C#3 MUTE ALL, 4th G#3 A VOL); SCENES pads: 13 MUTE ALL (fast
  red blink when all are out), 14 A VOL (green swell while it runs).

## 19 November 2026 — SOUNDS and SETTINGS tidied

As on the FM-1: SOUNDS place line under the title, colours; DRUM KEYS as two keys, ON green / OFF red.

## 19 November 2026 — SOUNDS: one line a family

As on the FM-1: one line a family with its colour, a MENU line to SETTINGS, any menu button closes and saves.

## 19 November 2026 — SOUNDS (favourites)

As on the FM-1: HOME + white key 14 chooses the sounds PRESET offers; the set-up keys are red on the screen keyboard.

## 19 November 2026 — wheel PAN, softer keys, STAB / POLY / DRUM EQ, flash tool

- FX + white key 14: the pitch wheel BEND or PAN (the selected track, up = left), kept past a power cycle.
- The keys' velocity curved: more nuance when playing softly.
- As on the FM-1 (CORE): STAB and POLY, the DRUM EQ page (red) on a drum track.
- `FLASH-SMK37.bat` finds the keyboard as "SMK…" or "USB-Midi…", and points to jieli-usbkey-unbrick if it is not seen.

## 19 November 2026 — buttons read reliably, K1 track / K2 sound, pads on their own, recovery scripts (va: dfcc162)

- The scanner is read between the screen's bands too: a long frame lost button taps, and past 256 events let every
  button go (pushes validated too early, held titles gone, LOOP only while held, FX pages not turning).
- HOME and FX are layers on the white keys too (PANIC / RESTART / STOP, the line's reset, the drum maps).
- K1 the track, K2 the sound. The pads keep their own mode, whatever button is held.
- `recovery/`: bring back a unit that no longer boots, from a Raspberry Pi's GPIO through the USB cable (JieLi USB
  key, then M-Flasher); FR / EN scripts, a Raspberry Pi Pico variant (untested), a README.
- As on the FM-1 (va): titles held while a layer button is, ↑ gestures, ARP %, recording shown, drums +30 %.

## 18 November 2026 — the screen's greys, buttons in the FM-1's order, knobs remapped (first test on a device)

- Fixed: the screen's palette was never set (labels, values, BPM, STOP drawn in black). Now as on the FM-1.
- The 12 buttons on the right in the FM-1's order: ARP, NOTE REPEAT = SEL, SCALE = ENV, CHORD = LFO (REDO),
  GLOBE = EDIT, BT = GLO; PATCH = HOME, PARA = SAVE, FX, SEQ, PLAY, REC. Left: KNOB BANK = SHIFT, FADER BANK,
  < = TAP (held: the CONTROL MAP; also HOME + white key 16 for the settings), > = the pads' mode.
- Knobs: K1 the sound (PRESET), K2 the track (SELECT), K3–K6 the FM-1's K1–K4, K7 the tempo, K8 MASTER.

## 18 November 2026 — sound families

As on the FM-1: F1–F7 before the sound's name; PRESET then OCT− / OCT+ jumps families.

## 18 November 2026 — 7 new sounds

As on the FM-1: ACID SQUARE, ACID SCREAM, ACID DEEP, REESE, WOBBLE, DEEP SUB, DUB SIREN.

## 18 November 2026 — LOOP EDIT

As on the FM-1: HOME + white key 15 edits the selected track's loop a note at a time.

## 18 November 2026 — pads: SCENES mode, drum rolls; the 37 keys on screen (va: fbf68c9)

- PAD/STEP goes round PERFORM → PLAY → **SCENES** (LED blinking): pads 1–8 recall scenes 1–8, SHIFT + them store,
  pads 9–12 mute tracks 1–4, pad 13 all four, at once.
- **Drum rolls**: in PLAY on a drum track, a pad pressed harder repeats on the beat grid, 1/8, 1/16, 1/32 the harder;
  eased off, it stops.
- Keys on screen: the SMK-37's own 37 keys (dark grey = nothing, half filled in mint = it does something now,
  violet = on, blinking between).

## 18 November 2026 — no Bluetooth, the boot logo, keys on screen, drum maps (va: a50da80)

- Built without M-VAVE's Bluetooth stack by default (`no_bluetooth.py`: the 46 calls into it go to a stub of ours,
  the linker leaves the stack out): the app image 275 KB of 453 KB, the heap 59 KB; `--bluetooth` links it as before.
  The boot logo is back. To be confirmed on a device.
- Keys on screen (`APP_KEYS_SCREEN`): a layer button held shows its keys in place of the scope.
- Drum keys in the ORIGINAL or GM map (keys and the CONTROL MAP's settings rows); the keys send GM notes.

## 18 November 2026 — DRUMS 909, ACID 303, triangle, PRESET order, scope auto-gain (va: e894943)

As on the FM-1: DRUMS 909 after DRUMS 808, ACID named ACID 303, saved sounds moved by themselves.

## 18 November 2026 — HOME and FX gestures, readable bars, room in flash (va: 092c24e)

As on the FM-1: HOME + key 1 / 2 / 3 PANIC / RESTART / STOP ALL, FX + key 1 the line's reset, bars white on grey.
The Live Core's control side is built for size (OLS_COLD): the image fits again. No boot logo (3.7 KB short).

## 18 November 2026 — SELECT validates, PUNCH, GLO on release, REC on a muted track (va: e9919a0)

As on the FM-1: SELECT holds the tracks layer, takes a waiting sound, points at a line (from A: swaps); FX turns
the pages; EDIT held + keys: PUNCH; GLO + key / pad taken on release; OCT resizes a running loop. Host test: 47
checks. Doc 02.

## 18 November 2026 — look before you act (va: b43e89d)

As on the FM-1: on a track, ARP / SEQ + white key applies when ARP / SEQ is let go first; SEQ tapped lets the loop
go; SEQ + OCT resizes it. The perform pads still act at once. Doc 02.

## 18 November 2026 — A swaps with a track, page colours (va: 881ddb8)

From A (SELECT lit), SELECT held + SELECT knob on a synth track, let go: A and the track swap sounds and octaves
(ENV on the track swaps back). Page colours, centred values, a running LOOP: red track, EDIT flickering.

## 18 November 2026 — FX tracks, SEQ perform, SELECT pages; an octave per line (va: 61a3ed5)

As on the FM-1: FX + pad / key = tracks layer, SEQ = perform layer, SELECT = pages; OCT- / OCT+ per line (T1..T4,
A), kept with USER sounds; no UNDO / REDO on A; a running LOOP white on red. Host test: 47 checks. Doc 02.

## 18 November 2026 — the live line (va: dadae9a)

A, the live line (its own sound, live, arpeggiator), per-track gestures and undo, loops let go on the grid, from
OpenVALive CORE. The SMK-37's buttons keep their places: SEQ is still the tracks layer (SEQ + 5th pad: the
four tracks muted; CLOCK OUT moved to the 9th pad), SELECT still the pages. Host test: 47 checks.

## 17 November 2026 — its own repository

The SMK-37 target leaves OpenVALive (history kept). The app comes from OpenVALive CORE, the `va/`
submodule, through `targets/smk37/app.h`; `scripts/va.sh` / `va.ps1` move it. Docs: 01, 02 (the SMK-37), 03 (how
the synth is wired), 18 (rules). Same firmware as V0.3 in OpenVALive.

## 17 November 2026 — V0.3 (in OpenVALive)

The OpenVALive app on the SMK-37 Elite and Pro, on M-VAVE's `smk37_open`: 37 keys with the factory velocity, pads
PERFORM / PLAY with pressure, faders, wheels through the CONTROL MAP, pedal, MASTER, MIDI OUT to a T-8, storage in
Open's project slots. CI builds both models; host test with a fake SDK (47 checks).
