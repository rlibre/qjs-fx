/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The native module "qjsfx/graphics" and the drawing object 'g' given to the
// program's draw(g): jsbind classes over the Painter (graphics/painter.h).
//   import { newImage, newFont } from "qjsfx/graphics";
//   newImage(png)                     the image of a PNG file given as its bytes
//                                     (8 bits per channel), e.g. imported:
//                                     import ship from "./ship.png" with { type: "bytes" };
//   newImage(width, height, pixels?)  an image (pixels: RGBA bytes, not
//                                     premultiplied, row by row; else transparent);
//                                     image.replacePixels(pixels, rect?): new pixels
//                                     for it or its rect { x, y, width, height }, from
//                                     the next frame built (user, 2026-12-08)
//   newFont(bytes, size)              a TTF / OTF font given as its bytes, at
//                                     'size' pixels per em; font.lineHeight,
//                                     font.width(text) (pixels)
//   newModel(bytes)                   a 3D model: a glTF file imported with
//                                     { type: "model" }; model.minX ... maxZ
//                                     (its bounds)
//   newShader(code)                   a shader of the program: its WGSL, an
//                                     effect() function (graphics/shader.h;
//                                     user, 2026-12-08)
// g: clear(r, g, b), color(r, g, b, a = 1), rectangle(x, y, w, h),
//   circle(x, y, radius), line(x1, y1, x2, y2, width = 1),
//   arc(x, y, radius, from, to, width = 1) (user, 2026-12-07: for the dial
//   gauge of stdlib/ui; butt ends, smoothed by the shader),
//   draw(image, x, y, angle = 0, scale = 1) (the image's center on x, y),
//   print(text, x, y) (x, y: the top left of the line), font(font),
//   triangles(positions, colors?, indices?) (user, 2026-12-08: a mesh of the
//   program's vertices, colors times the current one),
//   blend(mode) ("alpha", "add", "multiply": user, 2026-12-08; each frame
//   starts in "alpha"), shader(shader, params?, images?) (null: qjsfx's
//   own; each frame starts with it), push(), pop() (the transform, the
//   blend mode and the shader),
//   translate(x, y), rotate(angle), scale(sx, sy = sx),
//   width, height (of the window, pixels). Colors 0..1, angles in radians.
// g, 3D (user, 2026-12-07; drawn BEFORE the 2D, with depth, whatever the
//   order of the calls): camera(view, projection) (Float32Arrays of 16,
//   qjsfx/math3d), light(x, y, z, ambient = 0.35) (the direction the light
//   travels), both kept from frame to frame; model(model, matrix?) (a
//   Float32Array of 16; else the identity).
// JS thread only.
#pragma once

#include "font.h"
#include "frame_exchange.h"
#include "painter.h"
#include "quickjs.h"

// What the module works with, set by the game before the program runs.
struct GraphicsContext {
    Painter           *painter;        // the drawing state of the frames; borrowed
    FrameExchange     *exchange;       // where dropped images and shaders are retired; borrowed
    FT_Library         library;        // FreeType's, for newFont; borrowed
    WGPUDevice         device;         // the GPU's, for newShader; borrowed
};

/**
 * Sets what the module works with (before the program runs).
 */
void             setGraphicsContext(const GraphicsContext *context);

/**
 * Hands the replacements of pixels waiting (image.replacePixels) to the frame
 * that begins: the game calls it at the start of each frame it builds.
 */
void             flushImageReplacements(Frame *frame);

/**
 * Registers the native module "qjsfx/graphics" (before the program runs).
 */
void             registerGraphicsModule();

/**
 * A new drawing object 'g' (a new reference): what draw(g) receives.
 */
JSValue          newGraphicsObject(JSContext *ctx);

/**
 * Sets 'width', 'height' and 'devicePixelRatio' of a drawing object (the
 * window's size and display scale this frame).
 */
void             setGraphicsSize(JSValueConst graphics, int width, int height, float pixelRatio);

/**
 * Sets 'frameNumber' of the drawing object: the number of the frame being
 * built (the game calls it at the start of each frame it builds).
 */
void             setGraphicsFrameNumber(uint64_t number);
