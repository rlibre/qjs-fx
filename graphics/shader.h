/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The WGSL of the 2D drawing, and the shaders of the program (user,
// 2026-12-08: as LÖVE's setShader, in WGSL). The renderer's shader computes
// the color of a pixel (texture, color, smoothed edge of the shape), then
// calls effect(color, uv, pixel), which a shader of the program writes; the
// renderer's own effect returns the color as it is. A shader of the program
// is its WGSL placed before the renderer's (WGSL declarations may come in
// any order: the lines of its errors are those of the program's code), and
// it may use:
//   params                 array<vec4f, 16>, the numbers g.shader() gives
//                          (SHADER_PARAMS_SIZE floats, frame.h)
//   screen                 vec2f, the window's size, pixels
//   texel(uv)              the image being drawn, read anywhere (0..1)
//   image0(uv) .. image2(uv) the images g.shader() gives (white without;
//                          SHADER_IMAGE_SLOTS, frame.h)
// The renderer's own names start with qx / QX_.
#pragma once

#include <stddef.h>
#include <stdint.h>

#include <webgpu/webgpu.h>

#include "frame.h"

// The bytes of a block of params (frame.h: SHADER_PARAMS_SIZE floats, 16
// vec4f): 256, also the alignment of a block's offset in the GPU's buffer.
static const int SHADER_PARAMS_BYTES = SHADER_PARAMS_SIZE * 4;

// The function a program's shader must have, the renderer's own one.
extern const char *const DEFAULT_EFFECT;

// A shader of the program (newShader), freed by the render thread once no
// frame draws with it (retired).
struct Shader {
    WGPUShaderModule   module;         // owned: the program's WGSL with the renderer's, made on the JS thread
    WGPURenderPipeline pipelines[BLEND_MODE_COUNT]; // owned; render thread only: nullptr until a frame needs it
    uint32_t           generation;     // render thread: the renderer's pipeline generation they were made for
};

/**
 * The WGSL of the 2D drawing with 'effectCode' (the program's code, or
 * DEFAULT_EFFECT) before it. memory::allocate'd, released by the caller.
 */
char            *shaderSource(const char *effectCode);

/**
 * Compiles a shader of the program from its WGSL 'code' (JS thread; the
 * device takes it from any thread). nullptr when it does not compile, with
 * the compiler's message in 'error' (at most 'errorSize' bytes, always
 * ended). Its pipelines are made later, by the render thread.
 */
Shader          *newShader(WGPUDevice device, const char *code, char *error, size_t errorSize);

/**
 * Releases the pipelines of 'shader' (render thread): made again when a
 * frame needs them.
 */
void             releaseShaderPipelines(Shader *shader);

/**
 * Releases 'shader' and its GPU objects (render thread, once no frame draws
 * with it).
 */
void             freeShader(Shader *shader);
