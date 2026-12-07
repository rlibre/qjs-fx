/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The limiter at the output of the mix (user, 2026-12-07: the sounds
// crackled when they mixed; correction 2, without look-ahead). SDL3_mixer
// adds the voices with SDL_MixAudio, which cuts every sum at +-1 (a hard
// clip, heard as crackling): the mixer works at AUDIO_HEADROOM of the
// volume (12 dB of room, the cut almost never reached), and this limiter
// brings the mix back up (AUDIO_MAKEUP) on the way out, its gain lowered
// smoothly when the mix goes over LIMIT_THRESHOLD (attack 0.2 ms, release
// 100 ms), then what an attack lets over rounded softly below 1 instead of
// cut (checked offline: temp/limitertest). A sound alone keeps its level;
// only a mix too loud is softened. No SDL here: the audio thread calls it on
// SDL3_mixer's float samples.
#pragma once

// The gain of the mixer for a volume of 1, and its inverse at the output.
constexpr float AUDIO_HEADROOM = 0.25f;
constexpr float AUDIO_MAKEUP = 1.0f / AUDIO_HEADROOM;

// The level the limiter holds the mix under, and where the soft rounding of
// what goes over starts (it never reaches 1).
constexpr float LIMIT_THRESHOLD = 0.95f;

// The state of the limiter, kept from one buffer to the next.
struct Limiter {
    int                sampleRate;     // frames a second its coefficients are for; 0: not set yet
    float              gain;           // the gain it applies now, 0..1 (1: no reduction)
    float              attack;         // the part of the way toward a lower gain made each frame
    float              release;        // the part of the way back toward a higher gain made each frame
};

/**
 * The limiter for 'sampleRate' frames a second, its gain at 1.
 */
void             initLimiter(Limiter *limiter, int sampleRate);

/**
 * Brings 'frames' frames of 'channels' interleaved samples up by
 * AUDIO_MAKEUP and holds them under 1, in place (the channels of a frame
 * share one gain: the stereo image stays).
 */
void             limitSamples(Limiter *limiter, float *samples, int frames, int channels);
