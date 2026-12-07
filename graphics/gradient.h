/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// A gradient (user, 2026-12-07, as the web canvas's): linear between two
// points, radial around a center, or conic around a center from an angle;
// its color stops (offset 0..1, color), sorted by offset as they are added
// (equal offsets in their order). Shapes painted with it (g.gradient) take
// their color, pixel by pixel, from where they are in it: the shader reads
// it in a texture of one row (its "ramp"), made from the stops when it is
// first used and made again when a stop was added since (an image the
// render thread may still draw is never written: the former ramp is retired).
#pragma once

#include "image.h"

// The kinds of gradients, as the vertices carry them (0: none, a color).
static const float GRADIENT_NONE = 0.0f;
static const float GRADIENT_LINEAR = 1.0f;   // t along the line from (x1, y1) to (x2, y2)
static const float GRADIENT_RADIAL = 2.0f;   // t the distance from (x1, y1) over the radius x2
static const float GRADIENT_CONIC = 3.0f;    // t the angle around (x1, y1) from x2 radians, over a turn

// The pixels of a ramp: one row.
static const int GRADIENT_RAMP_WIDTH = 256;

// A color stop.
struct GradientStop {
    float              offset;         // 0..1
    float              color[4];       // red, green, blue, alpha 0..1, not premultiplied
};

// A gradient.
struct Gradient {
    float              kind;           // GRADIENT_LINEAR, GRADIENT_RADIAL or GRADIENT_CONIC
    float              x1;             // linear: from; radial, conic: the center
    float              y1;
    float              x2;             // linear: to; radial: the radius; conic: the start angle (radians)
    float              y2;             // linear: to
    GradientStop      *stops;          // memory::allocate'd, sorted by offset; owned
    int                stopCount;
    int                stopRoom;       // stops allocated
    Image             *ramp;           // its texture of one row; nullptr: not made since the last stop
};

// Where a ramp no longer used goes: the render thread frees it once no frame
// draws it (the same retirer as the pages of a font).
typedef void RampRetirer(void *opaque, Image *image);

/**
 * A new gradient of 'kind' with its geometry (see Gradient), no stop. Never
 * null.
 */
Gradient        *newGradient(float kind, float x1, float y1, float x2, float y2);

/**
 * Adds a stop at 'offset' (0..1) of 'color' (4 floats, not premultiplied):
 * after the stops of the same offset. Its ramp, if made, is retired.
 */
void             addGradientStop(Gradient *gradient, float offset, const float *color, RampRetirer *retire,
                                 void *opaque);

/**
 * Its ramp, made from its stops when needed (no stop: transparent).
 */
Image           *gradientRamp(Gradient *gradient);

/**
 * Frees the gradient; its ramp is retired.
 */
void             freeGradient(Gradient *gradient, RampRetirer *retire, void *opaque);
