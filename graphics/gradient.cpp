/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The gradients: their stops and the ramp the shader reads (gradient.h).
#include "gradient.h"

#include <string.h>

#include "memory.h"

/**
 * A new gradient, no stop.
 */
Gradient *newGradient(float kind, float x1, float y1, float x2, float y2) {
    Gradient *gradient = (Gradient *)memory::allocate(sizeof(Gradient));
    memset(gradient, 0, sizeof(*gradient));
    gradient->kind = kind;
    gradient->x1 = x1;
    gradient->y1 = y1;
    gradient->x2 = x2;
    gradient->y2 = y2;
    return gradient;
}

/**
 * Retires its ramp, if made: the next use makes it again.
 */
static void forgetRamp(Gradient *gradient, RampRetirer *retire, void *opaque) {
    if (gradient->ramp != nullptr) {
        retire(opaque, gradient->ramp);
        gradient->ramp = nullptr;
    }
}

/**
 * A stop added after those of the same offset (the order of the web's).
 */
void addGradientStop(Gradient *gradient, float offset, const float *color, RampRetirer *retire, void *opaque) {
    // room for one more
    if (gradient->stopCount == gradient->stopRoom) {
        gradient->stopRoom = gradient->stopRoom == 0 ? 4 : gradient->stopRoom * 2;
        size_t bytes = (size_t)gradient->stopRoom * sizeof(GradientStop);
        gradient->stops = (GradientStop *)memory::reallocate(gradient->stops, bytes);
    }

    // its place: after every stop of an offset not above its own
    int at = gradient->stopCount;
    while (at > 0 && gradient->stops[at - 1].offset > offset) {
        at--;
    }

    memmove(&gradient->stops[at + 1], &gradient->stops[at], (size_t)(gradient->stopCount - at) * sizeof(GradientStop));
    gradient->stops[at].offset = offset;
    memcpy(gradient->stops[at].color, color, 4 * sizeof(float));
    gradient->stopCount++;

    // the ramp made from the former stops: no longer right
    forgetRamp(gradient, retire, opaque);
}

/**
 * The color at 't' (0..1) between the stops, premultiplied (as the web
 * interpolates): the first before them, the last after them.
 */
static uint32_t colorAt(const Gradient *gradient, float t) {
    const GradientStop *stops = gradient->stops;
    int count = gradient->stopCount;

    // before the first, after the last
    if (t <= stops[0].offset) {
        const float *c = stops[0].color;
        return premultipliedColor(c[0], c[1], c[2], c[3]);
    }

    if (t >= stops[count - 1].offset) {
        const float *c = stops[count - 1].color;
        return premultipliedColor(c[0], c[1], c[2], c[3]);
    }

    // between two: the last stop not after t, and the next one
    int next = 1;
    while (stops[next].offset <= t) {
        next++;
    }

    const GradientStop *from = &stops[next - 1];
    const GradientStop *to = &stops[next];
    float span = to->offset - from->offset;
    float part = span > 0.0f ? (t - from->offset) / span : 1.0f;

    // premultiplied, mixed, then back to straight colors for premultipliedColor
    float mixed[4];
    float alpha = from->color[3] + (to->color[3] - from->color[3]) * part;
    for (int c = 0; c < 3; c++) {
        float fromPremultiplied = from->color[c] * from->color[3];
        float toPremultiplied = to->color[c] * to->color[3];
        float premultiplied = fromPremultiplied + (toPremultiplied - fromPremultiplied) * part;
        mixed[c] = alpha > 0.0f ? premultiplied / alpha : 0.0f;
    }

    return premultipliedColor(mixed[0], mixed[1], mixed[2], alpha);
}

/**
 * Its ramp: pixel i is the color at i / (width - 1), so that its first and
 * last pixels are the ends (the shader reads their centers for t = 0 and 1).
 */
Image *gradientRamp(Gradient *gradient) {
    if (gradient->ramp != nullptr) {
        return gradient->ramp;
    }

    // a new image (no stop: left transparent)
    Image *ramp = newImage(GRADIENT_RAMP_WIDTH, 1);
    if (gradient->stopCount > 0) {
        for (int i = 0; i < GRADIENT_RAMP_WIDTH; i++) {
            float t = (float)i / (float)(GRADIENT_RAMP_WIDTH - 1);
            ramp->pixels[i] = colorAt(gradient, t);
        }
    }

    gradient->ramp = ramp;
    return ramp;
}

/**
 * Frees it, its ramp retired.
 */
void freeGradient(Gradient *gradient, RampRetirer *retire, void *opaque) {
    forgetRamp(gradient, retire, opaque);
    memory::release(gradient->stops);
    memory::release(gradient);
}
