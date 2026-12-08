# 06 — Recording live, step by step

Everything here works on the SMK-37 and on its twin, with the same gestures. On the SMK-37: **GLOBE** makes loops,
**REC** records over them, **SCALE** undoes and **CHORD** redoes (8 steps a track). The LIVE 2 pads have LOOP REC too (tapped / held, as GLOBE), the mutes, UNDO and REDO. The loops play on a common
clock; the screen shows each track's loop on its line, the playhead running from left to right.

Before anything: **PLAY** (recording needs the transport running; stopped, the screen says "PLAY FIRST"), and pick the
track with SELECT (K1) (1 to 4; past 4 is **A**, the live line, which is played and never recorded).

## The four gestures at a glance

| I want to… | Gesture | Name |
|---|---|---|
| make a new loop, from bar line to bar line | **GLOBE tapped**, play, **GLOBE tapped** again | LOOP REC |
| keep what I just played, without having armed anything | **GLOBE held** 0.4 s | GRAB |
| replace a passage of a loop | **REC held** + keys | PUNCH |
| add a layer on each round | **REC tapped** (again to stop) | overdub |

Each take is one undo step: **SCALE** takes it back, **CHORD** puts it back.

## LOOP REC: from bar line to bar line

![LOOP REC](../img/rec-looprec-en.svg)

1. The loops play. Tap **GLOBE**: it blinks fast, a red infinity sign shows, the track's old loop goes quiet.
2. Play. The line paints green from the take's start; on its right, its length so far and the next guide.
3. Tap **GLOBE** again (or any menu button, or select another line): the take ends on the bar line nearest that press.
   "LOOP CAPTURED T1 3 BARS". No note played: "NO NOTE", nothing changes.

The two presses never need to be exact: each one goes to the **nearest bar line, half a bar either side**.

![Where it starts](../img/rec-snap-en.svg)

- Pressed a little late (just after the "1"): the take starts on that "1", with the notes you played since.
- Pressed early (late in the bar before): it starts on the next "1".
- At the end, pressed late in a bar: the bar is finished first. Pressed just after a bar line: it ends on it, and
  what you played since is already the loop's next round.
- Any length, 1 to 12 bars (3, 5, 7 too). At 12 it ends by itself.

**The guides** on the right of the line help to stop at a length that fits the other loops: "3/4 BARS" in orange
(you are at 3, the next length that fits is 4), "4 BARS" in mint (this length fits: stop now).

**The first loop sets the others**: every empty track takes its length (and its start), so REC on them records in
that length. A track that already has notes keeps its own.

### Examples

**A 4-bar bass line over the drums.** The drums play on T4. Select T2, tap **GLOBE** just before a "1", play your
4 bars, tap **GLOBE** when the line says "4 BARS" in mint. The bass loops with the drums.

**A phrase that starts late.** You tap **GLOBE** a beat after the "1": no harm, the take starts on that "1" and keeps
the notes you played in that beat.

**A 3-bar loop against 4 bars.** Stop on "3/4 BARS" (orange) instead of "4 BARS": the loop is 3 bars and drifts
against the drums, a polyrhythm; it comes back in line every 12 bars.

**A loop started anywhere.** Started on bar 5, a 3-bar loop's "1" is still at the left of its line, and its
playhead starts there on each round:

![The loop's "1"](../img/rec-phase-en.svg)

## GRAB: keep what you just played

![GRAB](../img/rec-grab-en.svg)

Play freely, without arming anything. When a phrase was good, **hold GLOBE 0.4 s**: the phrase (back to your last
bar of silence, 12 bars at most) becomes the loop, from the bar line at its first note to the bar line nearest the
press. Stopped, GRAB takes the last phrase and starts the transport with it.

**Example: jam, then grab.** On an empty or muted track, improvise over the drums. After a phrase you like, hold
GLOBE: it loops at once, in time. On a track that plays, GRAB replaces its loop: play over it, then grab, to start
a new layer.

## PUNCH: replace a passage

![PUNCH](../img/rec-punch-en.svg)

**Hold REC and play**: from the first key, the track's old loop goes quiet and what the playhead passes is replaced
by what you play, until REC is let go ("PUNCH DONE"). The rest of the loop stays as it was.

**Example: a new fill.** The loop has a weak last beat. Hold REC just before it, play the fill, let REC go after it.
Not good? **SCALE**.

## Overdub: layer by layer

![Overdub](../img/rec-overdub-en.svg)

**Tap REC**: the loop runs and every round adds what you play; tap REC again to stop. Ideal for drums: the kick on
the first round, the snare on the second, the hats on the third.

## Quantize: in time, still played

When a take ends, its notes are brought to the grid (QUANTIZE and QUANT FORCE in OPTION CONTROL, AUTO at 60 % by
default): the take's first note goes on the nearest 16th and the rest follows; each note then goes part of the way to
its own 16th. A slide across the keys keeps its rhythm, a fast double stays two notes, rolls go to 32nds or triplets.

## Playing the loops

| Gesture | What it does |
|---|---|
| **NOTE REPEAT + white keys 1–4** | mute / unmute tracks 1–4. Muting is at once; unmuting while playing waits (the key and the track's line blink fast) |
| **NOTE REPEAT + 2nd black key** | **UNMUTE ON**: BAR (back on the next bar) or LP (back at the start of the track's own loop: its phrase from its first note) |
| **NOTE REPEAT + white key 5** | **MO**, MUTE OTHERS: the selected track alone; again: the mutes as they were |
| **NOTE REPEAT + 1st black key** | MUTE ALL (A plays on) |
| **SEQ + white keys 1–5** | perform loops 1 bar … 1/16: they divide the running loop (a DJ loop); SEQ tapped lets go on the next 1/16 |
| **BT + white keys** | scenes: 1–8 load, 9–16 save (the sounds and the mutes, not the loops) |
| **OCT− / OCT+**, a perform loop running | the loop twice as long / half as long |

![UNMUTE ON](../img/rec-unmute-en.svg)

## Motion lanes: record a knob's movement

![Motion lane](../img/rec-motion-en.svg)

The loop playing, **hold ARP (or REC) and turn K3..K6**: that knob's movement is recorded over a bar (16 steps) and
played back on each bar. Each knob its own lane, four a track; where each goes is set in OPTION CONTROL (MOTION K1..K4:
CUTOFF, RESO, DELAY, PW at first). The track's line shows it in cyan. ARP + the 1st black key clears it.

## Keeping it all

The live set (the four tracks and A: sounds, loops, mutes, levels, the 8 scenes, the settings) **saves itself** when
the transport is stopped, 3 s after the last change. PARA + its 6th black key (**SAVE ALL**) saves at once.
Switch off after a STOP: what was made while playing since the last stop is not kept.

## If something goes wrong

| It… | Why, and what to do |
|---|---|
| says "PLAY FIRST" | recording needs the transport running: PLAY |
| says "NO NOTE" | nothing was played on the selected track during the take |
| a track does not come back right away | it waits for the next bar (or its loop's start, UNMUTE ON LP): its key blinks |
| a loop is not where I expected | SCALE undoes the take; LOOP EDIT (PATCH + the 4th black key) shows it note by note |
