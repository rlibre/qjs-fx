/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The drawing state of immediate mode, as LÖVE keeps it: the current color,
// the current transform (with a stack: push / pop), the current font; and
// the primitives, which apply them and write triangles into the frame being
// built. Everything a program draws goes through here (JS thread).
#pragma once

#include <stdint.h>

#include "font.h"
#include "frame.h"
#include "gradient.h"

// A 2D affine transform: x' = a x + c y + e, y' = b x + d y + f.
struct Transform {
    float              a;
    float              b;
    float              c;
    float              d;
    float              e;
    float              f;
};

// Transforms push() can stack.
static const int TRANSFORM_STACK = 32;

// The drawing state.
struct Painter {
    Frame             *frame;          // the frame being built; borrowed
    uint32_t           color;          // RGBA8 premultiplied
    Transform          transform;      // applied to every point drawn
    Transform          stack[TRANSFORM_STACK]; // saved by push()
    int                depth;          // transforms in 'stack'
    Font              *font;           // borrowed; nullptr: no text
    Gradient          *gradient;       // borrowed; the shapes are painted with it; nullptr: with the color
    Scene3D            scene;          // camera and light, kept from frame to frame (defaultScene at a run's start)
};

/**
 * Starts painting into 'frame': white, no transform, the stack empty (the
 * font and the 3D scene are kept from frame to frame: the scene is copied
 * into the frame).
 */
void             beginPainting(Painter *painter, Frame *frame);

/**
 * The color of what follows, channels 0..1 (the shapes too: no gradient).
 */
void             setColor(Painter *painter, float red, float green, float blue, float alpha);

/**
 * The shapes that follow (rectangles, discs, lines, arcs) painted with
 * 'gradient' (borrowed: kept alive by the caller while it is the current
 * one), until setColor(); text and images keep the color.
 */
void             setGradient(Painter *painter, Gradient *gradient);

/**
 * Saves the transform. False when the stack is full.
 */
bool             pushTransform(Painter *painter);

/**
 * Restores the last transform saved. False when the stack is empty.
 */
bool             popTransform(Painter *painter);

/**
 * Moves what follows by (x, y).
 */
void             translate(Painter *painter, float x, float y);

/**
 * Turns what follows by 'angle' radians (clockwise on the screen).
 */
void             rotate(Painter *painter, float angle);

/**
 * Scales what follows.
 */
void             scale(Painter *painter, float sx, float sy);

/**
 * A filled rectangle from (x, y), width x height, its corners rounded by
 * 'radius' (0: square; at most half the smaller side).
 */
void             fillRectangle(Painter *painter, float x, float y, float width, float height, float radius);

/**
 * A filled disc around (x, y), its edge smoothed by the shader.
 */
void             fillCircle(Painter *painter, float x, float y, float radius);

/**
 * A line from (x1, y1) to (x2, y2), 'width' pixels thick.
 */
void             drawLine(Painter *painter, float x1, float y1, float x2, float y2, float width);

/**
 * An arc around (x, y): a band 'width' pixels wide centered on 'radius',
 * from the angle 'from' to 'to' (radians, the direction of rotate: clockwise
 * on the screen; either order; a turn or more: a whole ring); butt ends, its
 * edges smoothed by the shader.
 */
void             drawArc(Painter *painter, float x, float y, float radius, float from, float to, float width);

/**
 * 'image' with its CENTER on (x, y), turned by 'angle' radians around it,
 * scaled by 'factor', tinted by the color.
 */
void             drawImage(Painter *painter, Image *image, float x, float y, float angle, float factor);

/**
 * UTF-8 'text' in the current font from (x, y), the top of the line. Nothing
 * without a font.
 */
void             drawText(Painter *painter, const char *text, float x, float y);
