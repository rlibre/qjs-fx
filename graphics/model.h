/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// A 3D model the renderer draws (user, 2026-12-07): read from the bytes
// 'qjsfx build' made of a glTF file (tool/js/model.js, whose top describes
// the format; keep both in step), its vertices and indices copied here. Its
// GPU buffers are made by the render thread the first time a frame draws it,
// and kept (like an image's texture). The JS thread makes models; the render
// thread only reads them.
#pragma once

#include <stddef.h>
#include <stdint.h>

#include <webgpu/webgpu.h>

// A vertex of a model: 32 bytes, the layout of its vertex buffer.
struct Vertex3D {
    float              x;              // position, in the model's units
    float              y;
    float              z;
    float              nx;             // normal, length 1
    float              ny;
    float              nz;
    float              u;              // texture coordinates
    float              v;
};

// A run of triangles with one material.
struct ModelPiece {
    uint32_t           firstIndex;     // in the model's indices
    uint32_t           indexCount;
    float              color[4];       // the material's base color, r g b a (0..1, not premultiplied)
};

// What the render thread holds of a model on the GPU.
struct ModelBuffers {
    WGPUBuffer         vertices;       // owned; nullptr until the render thread made it
    WGPUBuffer         indices;        // owned
};

// A model.
struct Model {
    Vertex3D          *vertices;       // memory::allocate'd, owned
    uint32_t           vertexCount;
    uint32_t          *indices;        // memory::allocate'd, owned (uint32)
    uint32_t           indexCount;
    ModelPiece        *pieces;         // memory::allocate'd, owned
    uint32_t           pieceCount;
    float              min[3];         // bounds of the positions
    float              max[3];
    ModelBuffers       gpu;            // render thread only
};

/**
 * The model of the bytes 'data' (the format of tool/js/model.js), every
 * count and index checked; nullptr with the reason in 'error'. Any thread.
 */
Model           *readModel(const uint8_t *data, size_t size, char *error, size_t errorSize);

/**
 * Frees the model; its buffers must be released already
 * (releaseModelBuffers, render thread).
 */
void             freeModel(Model *model);
