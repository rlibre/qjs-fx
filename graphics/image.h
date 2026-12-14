/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// An image the renderer draws with: its pixels kept on the CPU (RGBA8,
// premultiplied by their alpha, red in the low byte), its GPU texture made by
// the render thread (the main thread) from them the first time a frame draws
// with it. The JS thread makes images and writes their pixels (a page of
// glyphs grows while the program runs: each frame lists the rectangles
// changed); the render thread only reads them. image.replacePixels does not
// write them: its pixels go to the texture in a copy of their own (frame.h,
// ImageUpload), so the pixels here are only the start of such an image.
#pragma once

#include <stdint.h>

#include <webgpu/webgpu.h>

// What the render thread holds of an image on the GPU.
struct ImageTexture {
    WGPUTexture        texture;        // owned; nullptr until the render thread made it
    WGPUTextureView    view;           // owned
    WGPUBindGroup      bindGroup;      // owned: the texture and the sampler (group 1 of the pipeline)
};

// An image: RGBA, or one channel (user, 2026-12-07: the SDF pages of the
// fonts, a quarter of the memory; the GPU reads it as (value, 0, 0, 1)).
struct Image {
    uint32_t          *pixels;         // width x height, RGBA8 premultiplied; malloc'd, owned; nullptr: one channel
    uint8_t           *channel;        // width x height, one byte each; malloc'd, owned; nullptr: RGBA
    int                width;          // pixels
    int                height;         // pixels
    ImageTexture       gpu;            // render thread only
};

/**
 * A new image of width x height pixels, all transparent. Never null (out of
 * memory is fatal). Any thread.
 */
Image           *newImage(int width, int height);

/**
 * A new image of one channel, width x height bytes, all 0. Never null. Any
 * thread.
 */
Image           *newChannelImage(int width, int height);

/**
 * Frees the pixels and the image; its texture must be released already
 * (releaseImageTexture, render thread).
 */
void             freeImage(Image *image);

/**
 * A color for the vertices or the pixels: channels 0..1 (clamped),
 * premultiplied here, as RGBA8 with red in the low byte.
 */
uint32_t         premultipliedColor(float red, float green, float blue, float alpha);

/**
 * A pixel of bytes 0..255 (not premultiplied) as RGBA8 premultiplied by its
 * alpha, red in the low byte: the same as premultipliedColor of the bytes
 * over 255, in integers (for whole images, a pixel at a time). Each color is
 * round(color x alpha / 255): (color x alpha + 127) / 255 in integers is
 * that rounding exactly, the quotient never being half an integer (255 is
 * odd).
 */
inline uint32_t  premultipliedBytes(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) {
    uint32_t r = (red * alpha + 127) / 255;
    uint32_t g = (green * alpha + 127) / 255;
    uint32_t b = (blue * alpha + 127) / 255;
    return (alpha << 24) | (b << 16) | (g << 8) | r;
}
