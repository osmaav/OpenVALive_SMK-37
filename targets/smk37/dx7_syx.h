/* SPDX-License-Identifier: GPL-3.0-only WITH GPL-3.0-linking-exception
 * Copyright (c) 2026 Tom-Rfid (OpenVALive).
 *
 * OpenVALive - SMK-37: Yamaha DX7 single-voice .syx presets, read over MIDI and mapped onto a VA sound.
 *
 * A DX7 single voice is one SysEx message of 163 bytes:
 *
 *     F0 43 0n 00 01 1B  <155 bytes>  F7
 *
 * 0n is the device number (0..15; the low nibble is not checked: senders disagree), 01 1B the format (1 voice,
 * 155 bytes). The 155 bytes are Yamaha's "VMEM" voice: six operators of 21 bytes, the pitch EG (4 rates, 4 levels),
 * then the algorithm, the feedback, the oscillator key sync, the LFO (speed, delay, pitch depth, amp depth, key
 * sync, waveform), the pitch mod sensitivity, the transpose and the 10 character name.
 *
 *     0  ..101  the six operators, 21 bytes each:
 *                0-3 R1..R4 (0-99, 99 fastest)      4-7 L1..L4 (0-99)     8 break point
 *                9 left depth   10 right depth  11 left curve  12 right curve  13 rate scaling
 *                14 detune (-7..+7 around 7)    15 amp mod sens  16 key vel sens  17 output level (0-99)
 *                18 oscillator mode (0 ratio, 1 fixed Hz)  19 frequency coarse  20 frequency fine
 *     126..133 the pitch EG (R1..R4, L1..L4; the VA has no pitch envelope: not used)
 *     134 algorithm   135 feedback (0-7)   136 oscillator key sync
 *     137 LFO speed   138 LFO delay   139 LFO pitch depth   140 LFO amp depth
 *     141 LFO key sync   142 LFO waveform (0 tri, 1 saw down, 2 saw up, 3 square, 4 sine, 5 S&H)
 *     143 pitch mod sensitivity   144 transpose   145..154 name
 *
 * A 32-voice bank (F0 43 0n 09 20 00 ... F7) is recognised and refused (DX7_SYX_BANK): this reads one voice per
 * message, and several single-voice messages one after another are fine.
 *
 * This file reads the message and nothing else (no engine, no app). What the voice becomes is dx7_va_map.h's: the VA
 * is not an FM engine, so the voice is read as a two-operator FM pair and mapped onto a VA sound.
 */
#ifndef DX7_SYX_H
#define DX7_SYX_H

#include <stdint.h>

#define DX7_VOICE_BYTES 155u
#define DX7_NAME_BYTES 10u
#define DX7_NAME_AT 145u        /* where the 10 character name starts in the voice */

/* One DX7 single voice, as it came (155 bytes, no SysEx framing). */
typedef struct {
    uint8_t data[DX7_VOICE_BYTES];
} dx7_voice_t;

/* What a byte stream gave: nothing yet, a complete single voice, or a bank (32 voices) not read here. */
enum { DX7_SYX_NONE = 0, DX7_SYX_VOICE, DX7_SYX_BANK };

/* The SysEx reader: bytes in order, however the sender or the SDK cuts them (whole message, 3-byte USB-MIDI
 * packets, or a message without its F0). */
typedef struct {
    uint8_t state;                              /* DX7_ST_* (dx7_syx.c) */
    uint8_t hdr[6];                             /* F0 43 n 00 01 1B */
    uint8_t hdr_n;
    uint16_t got;                               /* bytes of the voice collected */
    dx7_voice_t voice;
} dx7_syx_t;

void dx7_syx_init(dx7_syx_t *s);

/* Feeds bytes; returns DX7_SYX_NONE, or DX7_SYX_VOICE with s->voice full, or DX7_SYX_BANK once per bank. */
int dx7_syx_feed(dx7_syx_t *s, const uint8_t *bytes, unsigned n);

/* The voice's name, printable, trailing spaces gone ("--" when it has none): out holds 11 bytes. */
void dx7_syx_name(const dx7_voice_t *v, char out[DX7_NAME_BYTES + 1]);

#endif /* DX7_SYX_H */
