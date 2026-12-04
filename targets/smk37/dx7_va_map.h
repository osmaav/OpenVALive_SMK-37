/* SPDX-License-Identifier: GPL-3.0-only WITH GPL-3.0-linking-exception
 * Copyright (c) 2026 Tom-Rfid (OpenVALive).
 *
 * OpenVALive - SMK-37: a DX7 single voice (dx7_syx.h) read as a VA sound.
 *
 * The VA is not an FM engine: this reads the voice as a two-operator FM pair. The two operators with the highest
 * output level stand for the carrier and the modulator, so any algorithm and any operator order gives the same pair.
 * The modulator's level is the brightness (cutoff, filter envelope, drive), its detune the fine tune, its frequency
 * ratio the second oscillator's; the amplifier's envelope comes from the carrier's, the filter's from the modulator's;
 * LFO1 is the pitch vibrato, LFO2 the cutoff wobble; the feedback is the resonance. Both oscillators are triangles,
 * the closest the VA has to an FM operator's sine. Chorus, delay and phaser stay off; the pitch EG and the transpose
 * are dropped (the VA has neither).
 */
#ifndef DX7_VA_MAP_H
#define DX7_VA_MAP_H

#include <stdint.h>
#include "dx7_syx.h"
#include "../../va/core/engines/va/engine_va.h"   /* va_param_t */

/* One VA parameter (va_param_t), normalised 0..1, as this DX7 voice reads for it. */
float dx7_syx_param(const dx7_voice_t *v, uint16_t id);

#endif /* DX7_VA_MAP_H */
