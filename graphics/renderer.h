/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The GPU half of the 2D renderer (trial 4's, in LÖVE's manner): draws a
// Frame built by the CPU (frame.h) with ONE pipeline, a draw call per batch of
// the same image, after copying the images' new pixels to their textures.
// Colors and textures are premultiplied by their alpha; blending is
// "premultiplied over". The surface is configured here (not sRGB: colors are
// given as they look), with the present mode and the multisampling chosen.
// Render thread (the main thread) only.
#pragma once

#include <stdint.h>

#include "frame.h"
#include "gpu_device.h"

// How the renderer shows its frames.
struct RendererOptions {
    bool               vsync;          // Fifo (waits for the vertical blank), else Immediate
    int                samples;        // 1, or 4 for multisampling (smoothed edges of shapes)
};

// The renderer.
struct Renderer {
    const Gpu         *gpu;            // borrowed
    WGPUTextureFormat  format;         // of the surface: a non-sRGB one when there is
    WGPUPresentMode    presentMode;    // chosen from RendererOptions
    bool               canCapture;     // the surface allows copying its textures (captures)
    int                samples;        // 1 or 4
    int                width;          // pixels of the surface; 0 while minimized
    int                height;         // pixels of the surface

    WGPUBindGroupLayout uniformLayout; // owned: group 0, the uniforms
    WGPUBindGroupLayout textureLayout; // owned: group 1, a texture and the sampler
    WGPURenderPipeline pipelines[BLEND_MODE_COUNT]; // owned: one per blend mode (a BlendMode is its index)
    WGPUBindGroupLayout shaderLayout;  // owned: group 2 of a program's shader, its params and its images
    WGPUPipelineLayout shaderPipelineLayout; // owned: the three groups of a program's shader
    uint32_t           pipelineGeneration; // counts the makings of the 2D pipelines: a shader's older ones are made again
    WGPUBuffer         paramsBuffer;   // owned; room for paramsRoom blocks of params of shaders
    uint32_t           paramsRoom;
    WGPUBuffer         uniformBuffer;  // owned: pixels -> clip space
    WGPUBindGroup      uniformGroup;   // owned
    WGPUSampler        sampler;        // owned: linear, clamped
    WGPUTexture        msaaTexture;    // owned when samples > 1: drawn into, resolved to the surface
    WGPUTextureView    msaaView;       // owned when samples > 1
    WGPUBuffer         vertexBuffer;   // owned; room for vertexBufferRoom vertices
    uint32_t           vertexBufferRoom;
    WGPUBuffer         indexBuffer;    // owned; room for indexBufferRoom indices
    uint32_t           indexBufferRoom;
    Image             *white;          // owned: one white pixel, for untextured shapes
    WGPUTexture        acquired;       // the surface's texture taken ahead (acquireSurface), for the next
                                       // drawFrame; owned; nullptr: none

    // the 3D (renderer3d.cpp): the models of a frame, drawn before its 2D
    WGPUTexture        depthTexture;   // owned: the depth, at the surface's size and sample count; nullptr: minimized
    WGPUTextureView    depthView;      // owned
    WGPUBindGroupLayout sceneLayout;   // owned: group 0 of the 3D pipeline, the camera and the light
    WGPUBindGroupLayout pieceLayout;   // owned: group 1, one piece (a dynamic offset in pieceBuffer)
    WGPURenderPipeline pipeline3d;     // owned
    WGPUBuffer         sceneBuffer;    // owned
    WGPUBindGroup      sceneGroup;     // owned
    WGPUBuffer         pieceBuffer;    // owned; room for pieceRoom pieces
    WGPUBindGroup      pieceGroup;     // owned, on pieceBuffer
    uint32_t           pieceRoom;
    uint8_t           *pieceData;      // memory::allocate'd: the pieces of a frame, sent in one write; pieceRoom of them
};

/**
 * Makes the pipelines, the buffers and the white image, and configures the
 * surface of 'gpu' at width x height. False after printing why.
 */
bool             startRenderer(const Gpu *gpu, RendererOptions options, int width, int height, Renderer *renderer);

/**
 * Releases everything startRenderer() made.
 */
void             stopRenderer(Renderer *renderer);

/**
 * True once startRenderer() made the pipelines (stopRenderer() is then
 * due).
 */
bool             isRendererStarted(const Renderer *renderer);

/**
 * The surface at a new size (0: minimized, nothing drawn).
 */
void             resizeRenderer(Renderer *renderer, int width, int height);

/**
 * Waits for the vertical blank or not from now: the surface is configured
 * again with the present mode that does it.
 */
void             setRendererVsync(Renderer *renderer, bool vsync);

/**
 * Draws with 'samples' per pixel from now (1, or more: 4): the pipeline and
 * the multisampled texture are made again when it changes.
 */
void             setRendererSamples(Renderer *renderer, int samples);

/**
 * Releases the texture of an image (the image itself stays).
 */
void             releaseImageTexture(ImageTexture *texture);

/**
 * Releases the GPU buffers of a model (the model itself stays).
 */
void             releaseModelBuffers(ModelBuffers *buffers);

/**
 * Takes the surface's texture the next drawFrame draws into, ahead: with
 * vsync it waits for the screen there (a frame in flight at most), so that
 * what follows (the input read, the frame built) is drawn at once and shown
 * at the next vertical blank (window "lowLatency"; user, 2026-12-07). Nothing
 * when one is taken already. False when the surface gave none (it is
 * configured again).
 */
bool             acquireSurface(Renderer *renderer);

// How long the parts of a drawFrame took, ms, wall time on the render thread
// (frameTimes() of qjsfx/graphics). With MAX_FRAME_LATENCY 1, the wait for
// the GPU still drawing the previous frame is in acquireMs.
struct DrawTimes {
    double             acquireMs;      // the surface's texture waited for (the vertical blank, or the GPU behind); ~0 when taken ahead
    double             uploadMs;       // the images' textures, the models', the vertices, indices and params written for the GPU
    double             encodeMs;       // the commands of the passes recorded, then submitted to the queue
    double             presentMs;      // the capture when asked, then the present
};

/**
 * Draws 'frame' and shows it: the textures of the images it uses made when
 * missing, its uploads copied, its vertices and indices sent in one write
 * each; its models first, with depth, in a pass of their own, then the 2D
 * over them; then present. With 'capturePath', also writes the
 * frame to that BMP file before showing it. False when the surface gave no
 * texture (it is configured again; the frame is not shown). 'times' (may be
 * null) receives how long its parts took (0 each for the parts not reached).
 */
bool             drawFrame(Renderer *renderer, const Frame *frame, const char *capturePath, DrawTimes *times);
// (it draws into the texture acquireSurface took, else takes one itself)
