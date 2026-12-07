/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "model.h"

#include <stdio.h>
#include <string.h>

#include "memory.h"

// The format (tool/js/model.js).
static const char MODEL_MAGIC[4] = { 'Q', 'M', 'D', 'L' };
static const uint32_t MODEL_VERSION = 1;
static const size_t HEADER_SIZE = 48;
static const size_t MATERIAL_SIZE = 16;
static const size_t PIECE_SIZE = 12;

/**
 * The uint32 at 'at' (little endian, as the PC and the format are).
 */
static uint32_t readUint32(const uint8_t *data, size_t at) {
    uint32_t value;
    memcpy(&value, data + at, sizeof(value));
    return value;
}

/**
 * The float at 'at'.
 */
static float readFloat(const uint8_t *data, size_t at) {
    float value;
    memcpy(&value, data + at, sizeof(value));
    return value;
}

/**
 * Reads a model.
 */
Model *readModel(const uint8_t *data, size_t size, char *error, size_t errorSize) {
    // the header
    bool hasHeader = size >= HEADER_SIZE && memcmp(data, MODEL_MAGIC, sizeof(MODEL_MAGIC)) == 0;
    if (!hasHeader) {
        snprintf(error, errorSize, "not a model (import a glTF file with { type: \"model\" })");
        return nullptr;
    }

    uint32_t version = readUint32(data, 4);
    if (version != MODEL_VERSION) {
        snprintf(error, errorSize, "model of version %u, this runtime reads version %u", version, MODEL_VERSION);
        return nullptr;
    }

    uint64_t vertexCount = readUint32(data, 8);
    uint64_t indexCount = readUint32(data, 12);
    uint64_t pieceCount = readUint32(data, 16);
    uint64_t materialCount = readUint32(data, 20);

    // the size of every part (64 bits: no overflow), all present
    uint64_t materialsAt = HEADER_SIZE;
    uint64_t piecesAt = materialsAt + materialCount * MATERIAL_SIZE;
    uint64_t verticesAt = piecesAt + pieceCount * PIECE_SIZE;
    uint64_t indicesAt = verticesAt + vertexCount * sizeof(Vertex3D);
    uint64_t end = indicesAt + indexCount * sizeof(uint32_t);
    if (end != size) {
        snprintf(error, errorSize, "the model is damaged (%llu bytes, %llu expected)", (unsigned long long)size,
                 (unsigned long long)end);
        return nullptr;
    }

    // every piece within the indices, with a material; every index a vertex
    for (uint64_t i = 0; i < pieceCount; i++) {
        size_t at = (size_t)(piecesAt + i * PIECE_SIZE);
        uint64_t first = readUint32(data, at);
        uint64_t count = readUint32(data, at + 4);
        uint32_t material = readUint32(data, at + 8);
        bool valid = first + count <= indexCount && material < materialCount;
        if (!valid) {
            snprintf(error, errorSize, "the model is damaged (piece %llu)", (unsigned long long)i);
            return nullptr;
        }
    }

    for (uint64_t i = 0; i < indexCount; i++) {
        if (readUint32(data, (size_t)(indicesAt + i * sizeof(uint32_t))) >= vertexCount) {
            snprintf(error, errorSize, "the model is damaged (index %llu)", (unsigned long long)i);
            return nullptr;
        }
    }

    // the model: its parts copied
    Model *model = (Model *)memory::allocate(sizeof(Model));
    memset(model, 0, sizeof(*model));
    model->vertexCount = (uint32_t)vertexCount;
    model->indexCount = (uint32_t)indexCount;
    model->pieceCount = (uint32_t)pieceCount;
    model->vertices = (Vertex3D *)memory::allocate(vertexCount * sizeof(Vertex3D));
    model->indices = (uint32_t *)memory::allocate(indexCount * sizeof(uint32_t));
    model->pieces = (ModelPiece *)memory::allocate(pieceCount * sizeof(ModelPiece));
    memcpy(model->vertices, data + verticesAt, vertexCount * sizeof(Vertex3D));
    memcpy(model->indices, data + indicesAt, indexCount * sizeof(uint32_t));

    for (int axis = 0; axis < 3; axis++) {
        model->min[axis] = readFloat(data, 24 + (size_t)axis * 4);
        model->max[axis] = readFloat(data, 36 + (size_t)axis * 4);
    }

    // each piece with the color of its material
    for (uint64_t i = 0; i < pieceCount; i++) {
        size_t at = (size_t)(piecesAt + i * PIECE_SIZE);
        ModelPiece *piece = &model->pieces[i];
        piece->firstIndex = readUint32(data, at);
        piece->indexCount = readUint32(data, at + 4);

        size_t materialAt = (size_t)(materialsAt + readUint32(data, at + 8) * MATERIAL_SIZE);
        for (int channel = 0; channel < 4; channel++) {
            piece->color[channel] = readFloat(data, materialAt + (size_t)channel * 4);
        }
    }

    return model;
}

/**
 * Frees a model.
 */
void freeModel(Model *model) {
    memory::release(model->vertices);
    memory::release(model->indices);
    memory::release(model->pieces);
    memory::release(model);
}
