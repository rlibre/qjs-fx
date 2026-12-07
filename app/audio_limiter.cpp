/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The limiter at the output of the mix (audio_limiter.h).
#include "audio_limiter.h"

#include <math.h>
#include <stddef.h>

namespace {

// How fast the gain goes down over the threshold and back up under it.
constexpr float ATTACK_SECONDS = 0.0002f;
constexpr float RELEASE_SECONDS = 0.1f;

/**
 * The part of the way toward a target made each frame so that about 63 % of
 * it is made in 'seconds' (a first-order smoothing).
 */
float smoothingOf(float seconds, int sampleRate) {
    return 1.0f - expf(-1.0f / (seconds * (float)sampleRate));
}

/**
 * 'value' as it is up to LIMIT_THRESHOLD, then rounded softly toward 1
 * without ever reaching it: over / (over + room) of the room left, a curve
 * that flattens slowly (a tanh reached 1 in floats at once: a flat top).
 */
float softClip(float value) {
    float size = fabsf(value);
    if (size <= LIMIT_THRESHOLD) {
        return value;
    }

    const float room = 1.0f - LIMIT_THRESHOLD;
    float over = size - LIMIT_THRESHOLD;
    float rounded = LIMIT_THRESHOLD + room * over / (over + room);
    return value < 0.0f ? -rounded : rounded;
}

} // namespace

/**
 * Its coefficients for the rate, its gain at 1.
 */
void initLimiter(Limiter *limiter, int sampleRate) {
    limiter->sampleRate = sampleRate;
    limiter->gain = 1.0f;
    limiter->attack = smoothingOf(ATTACK_SECONDS, sampleRate);
    limiter->release = smoothingOf(RELEASE_SECONDS, sampleRate);
}

/**
 * The mix brought up and held under 1, frame by frame.
 */
void limitSamples(Limiter *limiter, float *samples, int frames, int channels) {
    for (int frame = 0; frame < frames; frame++) {
        float *sample = samples + (size_t)frame * (size_t)channels;

        // the loudest channel of the frame, brought up
        float peak = 0.0f;
        for (int c = 0; c < channels; c++) {
            float size = fabsf(sample[c]) * AUDIO_MAKEUP;
            peak = size > peak ? size : peak;
        }

        // the gain it would need to stay under the threshold; reached fast
        // going down (the attack), slowly going back up (the release)
        float wanted = peak > LIMIT_THRESHOLD ? LIMIT_THRESHOLD / peak : 1.0f;
        float speed = wanted < limiter->gain ? limiter->attack : limiter->release;
        limiter->gain += (wanted - limiter->gain) * speed;

        // each channel: brought up, the gain, then what is still over
        // rounded softly
        for (int c = 0; c < channels; c++) {
            sample[c] = softClip(sample[c] * AUDIO_MAKEUP * limiter->gain);
        }
    }
}
