/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The 3D half of the renderer (user, 2026-12-07), used by renderer.cpp: the
// models of a frame, drawn in a render pass of their own, with a depth
// buffer, BEFORE the 2D (which goes over them). One pipeline: a model's
// vertices through its matrix and the camera, lit by one directional light
// and an ambient one, in the color of its piece's material (no texture, no
// cast shadow). Per frame: the camera and the light in one uniform buffer,
// each piece drawn (matrix, normal matrix, color) in one entry of a second
// one, reached by a dynamic offset; all written at once. A model's buffers
// are made at its first draw and kept. Render thread only.
#pragma once

#include "frame.h"
#include "renderer.h"

/**
 * Makes the 3D pipeline, its layouts and its uniform buffers (the renderer's
 * format and sample count chosen).
 */
void             start3d(Renderer *renderer);

/**
 * Releases what start3d() made, and the depth texture.
 */
void             stop3d(Renderer *renderer);

/**
 * The 3D pipeline made again (after a change of the sample count).
 */
void             remakePipeline3d(Renderer *renderer);

/**
 * The depth texture made again at the renderer's size and sample count
 * (none while minimized).
 */
void             makeDepthTexture(Renderer *renderer);

/**
 * Before the passes of a frame with models: the buffers of the models made
 * when missing, the camera, the light and every piece written.
 */
void             prepareModels(Renderer *renderer, const Frame *frame);

/**
 * In the 3D pass: draws the models of the frame.
 */
void             drawModels(Renderer *renderer, WGPURenderPassEncoder pass, const Frame *frame);
