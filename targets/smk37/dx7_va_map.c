/* SPDX-License-Identifier: GPL-3.0-only WITH GPL-3.0-linking-exception
 * Copyright (c) 2026 Tom-Rfid (OpenVALive).
 *
 * OpenVALive - SMK-37: a DX7 single voice (dx7_syx.h) read as a VA sound, see dx7_va_map.h.
 *
 * No C library, every value in 0..1 (the engine's own scale).
 */
#include "dx7_va_map.h"

/* where the voice keeps things (Yamaha's VMEM layout, dx7_syx.h) */
enum {
    DX7_OP_BYTES = 21,
    DX7_OP_R1 = 0, DX7_OP_R2 = 1, DX7_OP_R4 = 3,
    DX7_OP_L1 = 4, DX7_OP_L2 = 5,
    DX7_OP_DETUNE = 14, DX7_OP_LEVEL = 17, DX7_OP_MODE = 18, DX7_OP_COARSE = 19, DX7_OP_FINE = 20,
    DX7_FEEDBACK = 135,
    DX7_LFO_SPEED = 137, DX7_LFO_PMD = 139, DX7_LFO_AMD = 140, DX7_LFO_SYNC = 141, DX7_LFO_WAVE = 142,
    DX7_PMS = 143
};

/* the coarse frequency's ratio, as semitones (0 = 0.5: one octave down; the VA stops at +24) */
static const int8_t COARSE_SEMITONES[32] = {
    -12, 0, 12, 19, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24,
    24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24
};

/* 0..99 of the DX7 -> 0..1, as it is */
static float frac100(uint8_t x)
{
    return (float)(x > 99u ? 99u : x) * (1.0f / 99.0f);
}

/* the two loudest operators: the carrier and the modulator of the pair (any algorithm, any operator order) */
static void dx7_pair(const dx7_voice_t *v, int *carrier, int *modulator)
{
    int best = 0, second = 0;
    uint8_t best_level = 0, second_level = 0;
    for (int i = 0; i < 6; i++) {
        uint8_t level = v->data[i * DX7_OP_BYTES + DX7_OP_LEVEL];
        if (level > best_level) {
            second = best;
            second_level = best_level;
            best = i;
            best_level = level;
        } else if (level > second_level) {
            second = i;
            second_level = level;
        }
    }
    *carrier = best;
    *modulator = second;
}

/* the modulator's ratio -> the second oscillator's coarse tune (semitones through the ratio table above) */
static float dx7_coarse(const dx7_voice_t *v, int op)
{
    const uint8_t *o = &v->data[op * DX7_OP_BYTES];
    int semitones = 0;
    if ((o[DX7_OP_MODE] & 1u) == 0u) {           /* ratio mode (1 is a fixed frequency: no ratio to take) */
        uint8_t coarse = o[DX7_OP_COARSE] > 31u ? 31u : o[DX7_OP_COARSE];
        semitones = COARSE_SEMITONES[coarse];
    }
    return ((float)semitones + 24.0f) * (1.0f / 48.0f);   /* -24..+24 -> 0..1, as the engine reads it */
}

/* the modulator's fine frequency and detune -> the second oscillator's fine tune (+-0.5 semitone) */
static float dx7_fine(const dx7_voice_t *v, int op)
{
    const uint8_t *o = &v->data[op * DX7_OP_BYTES];
    float cents = 0.0f;
    if ((o[DX7_OP_MODE] & 1u) == 0u) {
        cents = 50.0f * frac100(o[DX7_OP_FINE]);          /* the fine ratio: up to a semitone, halved here */
    }
    cents += (float)((int)o[DX7_OP_DETUNE] - 7) * 3.0f;   /* detune -7..+7 -> +-21 cents */
    if (cents < -50.0f) {
        cents = -50.0f;
    } else if (cents > 50.0f) {
        cents = 50.0f;
    }
    return 0.5f + cents * (1.0f / 100.0f);
}

/* the DX7's LFO waveforms -> the VA's four: triangle (also for the two saws), square, sine, S&H */
static float dx7_lfo_wave(uint8_t wave)
{
    static const float INDEX[6] = { 0.375f, 0.375f, 0.375f, 0.625f, 0.125f, 0.875f };
    return INDEX[wave < 6u ? wave : 4u];
}

float dx7_syx_param(const dx7_voice_t *v, uint16_t id)
{
    int car = 0, mod = 1;
    dx7_pair(v, &car, &mod);
    const uint8_t *c = &v->data[car * DX7_OP_BYTES];
    const uint8_t *m = &v->data[mod * DX7_OP_BYTES];
    uint8_t feedback_byte = v->data[DX7_FEEDBACK] > 7u ? 7u : v->data[DX7_FEEDBACK];
    float feedback = (float)feedback_byte * (1.0f / 7.0f);
    float bright = frac100(m[DX7_OP_LEVEL]) + 0.5f * feedback;   /* how much the modulator opens the sound */
    if (bright > 1.0f) {
        bright = 1.0f;
    }

    switch ((va_param_t)id) {
    /* oscillators: triangles, the closest the VA has to an operator's sine; the modulator's ratio on OSC2 */
    case VA_P_OSC1_WAVE:
    case VA_P_OSC2_WAVE:    return 0.85f;
    case VA_P_OSC2_COARSE:  return dx7_coarse(v, mod);
    case VA_P_OSC2_FINE:    return dx7_fine(v, mod);
    case VA_P_PW:           return 0.5f;
    case VA_P_MIX_OSC1:     return 0.45f + 0.50f * frac100(c[DX7_OP_LEVEL]);
    case VA_P_MIX_OSC2:     return 0.10f + 0.60f * bright;
    case VA_P_MIX_SUB:      return 0.0f;
    case VA_P_MIX_NOISE:    return 0.0f;

    /* filter: the modulator's level is the brightness, the feedback the resonance */
    case VA_P_CUTOFF:       return 0.28f + 0.62f * bright;
    case VA_P_RESO:         return 0.08f + 0.50f * feedback;
    case VA_P_FILTER_MODE:  return 0.0f;                       /* low pass */
    case VA_P_FENV_AMT:     return 0.50f + 0.35f * bright;
    case VA_P_KEYTRACK:     return 0.5f;
    case VA_P_DRIVE:        return 0.15f + 0.25f * bright;

    /* the filter's envelope from the modulator, the amplifier's from the carrier (rate 99 fastest, level 0..99) */
    case VA_P_F_ATTACK:     return 1.0f - frac100(m[DX7_OP_R1]);
    case VA_P_F_DECAY:      return 1.0f - frac100(m[DX7_OP_R2]);
    case VA_P_F_SUSTAIN:    return frac100(m[DX7_OP_L2]);
    case VA_P_F_RELEASE:    return 1.0f - frac100(m[DX7_OP_R4]);
    case VA_P_A_ATTACK:     return 1.0f - frac100(c[DX7_OP_R1]);
    case VA_P_A_DECAY:      return 1.0f - frac100(c[DX7_OP_R2]);
    case VA_P_A_SUSTAIN:    return frac100(c[DX7_OP_L2]);
    case VA_P_A_RELEASE:    return 1.0f - frac100(c[DX7_OP_R4]);

    /* the LFO: its speed both ways, its pitch depth on LFO1, its amp depth on LFO2's cutoff */
    case VA_P_LFO1_RATE:
    case VA_P_LFO2_RATE:    return frac100(v->data[DX7_LFO_SPEED]);
    case VA_P_LFO1_WAVE:
    case VA_P_LFO2_WAVE:    return dx7_lfo_wave(v->data[DX7_LFO_WAVE]);
    case VA_P_LFO1_PITCH:   return v->data[DX7_PMS] ? 0.45f * frac100(v->data[DX7_LFO_PMD]) : 0.0f;
    case VA_P_LFO1_PW:      return 0.0f;
    case VA_P_LFO2_CUTOFF:  return 0.60f * frac100(v->data[DX7_LFO_AMD]);
    case VA_P_LFO1_SYNC:
    case VA_P_LFO2_SYNC:    return 0.0f;                       /* FREE: the LFO's speed as a rate */
    case VA_P_LFO1_TRIG:
    case VA_P_LFO2_TRIG:    return v->data[DX7_LFO_SYNC] ? 0.5f : 0.0f;   /* RETRIG, else FREE */

    /* playing and effects: a dry sound, chorus, delay, phaser and crush off */
    case VA_P_GLIDE:        return 0.0f;
    case VA_P_MONO:         return 0.0f;                       /* poly */
    case VA_P_VEL_SENS:     return 0.65f;
    case VA_P_DELAY_TIME:   return 0.45f;
    case VA_P_DELAY_FB:     return 0.30f;
    case VA_P_DELAY_TONE:   return 0.50f;
    case VA_P_DELAY_MIX:    return 0.0f;
    case VA_P_CHORUS_MODE:  return 0.0f;
    case VA_P_CHORUS_MIX:   return 0.0f;
    case VA_P_VOLUME:       return 0.80f;
    case VA_P_PHASER_RATE:  return 0.30f;
    case VA_P_PHASER_DEPTH: return 0.50f;
    case VA_P_PHASER_MIX:   return 0.0f;
    case VA_P_CRUSH:        return 0.0f;
    case VA_P_VEL_FILTER:   return 0.35f * bright;

    /* the modulation matrix: nothing (a DX7 voice has none) */
    case VA_P_MOD1_SRC: case VA_P_MOD1_DST:
    case VA_P_MOD2_SRC: case VA_P_MOD2_DST:
    case VA_P_MOD3_SRC: case VA_P_MOD3_DST:
    case VA_P_MOD4_SRC: case VA_P_MOD4_DST:
        return 0.0f;                                           /* OFF */
    case VA_P_MOD1_AMT: case VA_P_MOD2_AMT: case VA_P_MOD3_AMT: case VA_P_MOD4_AMT:
        return 0.5f;                                           /* no amount */
    default:
        return 0.0f;
    }
}
