/* SPDX-License-Identifier: GPL-3.0-only WITH GPL-3.0-linking-exception
 * Copyright (c) 2026 Tom-Rfid (OpenVALive).
 *
 * OpenVALive - SMK-37: the DX7 single-voice .syx reader, see dx7_syx.h.
 *
 * Bytes in, one voice out: no C library, no engine, no app.
 */
#include "dx7_syx.h"

/* the reader's states */
enum { DX7_ST_IDLE, DX7_ST_HEADER, DX7_ST_DATA, DX7_ST_SKIP };

void dx7_syx_init(dx7_syx_t *s)
{
    s->state = DX7_ST_IDLE;
    s->hdr_n = 0;
    s->got = 0;
    for (unsigned i = 0; i < DX7_VOICE_BYTES; i++) {
        s->voice.data[i] = 0;
    }
}

void dx7_syx_name(const dx7_voice_t *v, char out[DX7_NAME_BYTES + 1])
{
    unsigned n = DX7_NAME_BYTES;
    for (unsigned i = 0; i < DX7_NAME_BYTES; i++) {
        uint8_t c = v->data[DX7_NAME_AT + i];
        out[i] = (c >= 32u && c < 127u) ? (char)c : ' ';
    }
    while (n > 0 && out[n - 1] == ' ') {
        n--;
    }
    if (n == 0) {
        out[n++] = '-';
        out[n++] = '-';
    }
    out[n] = 0;
}

int dx7_syx_feed(dx7_syx_t *s, const uint8_t *bytes, unsigned n)
{
    int done = DX7_SYX_NONE;
    if (bytes == 0) {
        return done;
    }
    for (unsigned i = 0; i < n; i++) {
        uint8_t c = bytes[i];
        if (c >= 0xF8u) {                       /* real time: inside a message too */
            continue;
        }
        if (c == 0xF0u) {                       /* a message starts (any other is dropped) */
            s->state = DX7_ST_HEADER;
            s->hdr[0] = c;
            s->hdr_n = 1;
            s->got = 0;
            continue;
        }
        if (s->state == DX7_ST_IDLE) {
            if (c == 0x43u) {                   /* a sender (or the SDK) left the F0 out */
                s->hdr[0] = 0xF0u;
                s->hdr[1] = 0x43u;
                s->hdr_n = 2;
                s->got = 0;
                s->state = DX7_ST_HEADER;
            }
            continue;
        }
        if (s->state == DX7_ST_HEADER) {
            if (c >= 0x80u) {                   /* a status where a header byte was: not this message */
                s->state = DX7_ST_IDLE;
                continue;
            }
            if (s->hdr_n < (uint8_t)sizeof s->hdr) {
                s->hdr[s->hdr_n++] = c;
            }
            if (s->hdr_n < 6u) {
                continue;
            }
            /* F0 43 n 00 01 1B: one voice, 155 bytes */
            if (s->hdr[1] == 0x43u && s->hdr[3] == 0x00u && s->hdr[4] == 0x01u && s->hdr[5] == 0x1Bu) {
                s->state = DX7_ST_DATA;
                s->got = 0;
            } else {
                if (s->hdr[1] == 0x43u && s->hdr[3] == 0x09u) {
                    done = DX7_SYX_BANK;        /* 32 voices: one at a time here */
                }
                s->state = DX7_ST_SKIP;
            }
            continue;
        }
        if (s->state == DX7_ST_SKIP) {
            if (c == 0xF7u) {
                s->state = DX7_ST_IDLE;
            }
            continue;
        }
        /* DX7_ST_DATA */
        if (c == 0xF7u) {
            if (s->got == DX7_VOICE_BYTES) {
                done = DX7_SYX_VOICE;
            }
            s->state = DX7_ST_IDLE;
            continue;
        }
        if (c >= 0x80u) {                       /* a status inside the voice: it was not one */
            s->state = DX7_ST_IDLE;
            continue;
        }
        if (s->got < DX7_VOICE_BYTES) {
            s->voice.data[s->got] = c;
        }
        s->got++;
        if (s->got > DX7_VOICE_BYTES) {
            s->state = DX7_ST_SKIP;             /* too long: not a single voice */
        }
    }
    return done;
}
