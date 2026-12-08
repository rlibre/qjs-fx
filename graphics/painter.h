/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The drawing state of immediate mode, as LÖVE keeps it: the current color,
// the current transform, blend mode and shader (with a stack: push / pop),
// the current font; and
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

// Transforms (with their blend modes) push() can stack.
static const int TRANSFORM_STACK = 32;

// The drawing state.
struct Painter {
    Frame             *frame;          // the frame being built; borrowed
    uint32_t           color;          // RGBA8 premultiplied
    float              tint[4];        // the same color, straight, 0..1 (drawTriangles multiplies by it)
    Transform          transform;      // applied to every point drawn
    Transform          stack[TRANSFORM_STACK]; // saved by push()
    BlendMode          blendStack[TRANSFORM_STACK]; // the blend modes saved with them (the current one is the frame's)
    ShaderUse          shaderStack[TRANSFORM_STACK]; // the shaders saved with them (the current one is the frame's)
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
 * Mixes what follows with what is under it in 'mode' (until the next call, a
 * pop() or the next frame).
 */
void             setBlend(Painter *painter, BlendMode mode);

/**
 * Draws what follows with 'use' (its shader nullptr: the renderer's own),
 * until the next call, a pop() or the next frame.
 */
void             setShader(Painter *painter, ShaderUse use);

/**
 * Saves the transform, the blend mode and the shader. False when the stack
 * is full.
 */
bool             pushState(Painter *painter);

/**
 * Restores the last transform, blend mode and shader saved. False when the
 * stack is empty.
 */
bool             popState(Painter *painter);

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

// The triangles of drawTriangles (g.triangles): their vertices, and how
// they make triangles.
struct TriangleMesh {
    const float       *positions;      // x, y of each vertex
    const float       *colors;         // r, g, b, a of each vertex, straight, 0..1; nullptr: the current color
    int                vertexCount;
    const uint16_t    *shortIndices;   // 3 vertices a triangle; or longIndices; or none
    const uint32_t    *longIndices;
    int                indexCount;     // of the indices (0 without): a multiple of 3
};

/**
 * The triangles of 'mesh' through the current transform, each vertex of
 * its color times the current one (or of the current one), not smoothed at
 * their edges (but by msaa). Made of the vertices its indices name, three a
 * triangle, or without indices of the vertices three by three. The caller
 * checked the counts and that every index names a vertex.
 */
void             drawTriangles(Painter *painter, const TriangleMesh *mesh);

/**
 * UTF-8 'text' in the current font from (x, y), the top of the line. Nothing
 * without a font.
 */
void             drawText(Painter *painter, const char *text, float x, float y);
