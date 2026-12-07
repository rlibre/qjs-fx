/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "frame.h"

#include <string.h>

#include "memory.h"

// Room of the arrays at the start; they double when full.
static const uint32_t FIRST_VERTEX_ROOM = 4096;
static const uint32_t FIRST_INDEX_ROOM = 6144;
static const int FIRST_BATCH_ROOM = 64;
static const int FIRST_UPLOAD_ROOM = 16;
static const int FIRST_MODEL_ROOM = 64;

/**
 * An empty frame.
 */
void initFrame(Frame *frame) {
    memset(frame, 0, sizeof(*frame));
    frame->vertexRoom = FIRST_VERTEX_ROOM;
    frame->vertices = (Vertex2D *)memory::allocate(frame->vertexRoom * sizeof(Vertex2D));
    frame->indexRoom = FIRST_INDEX_ROOM;
    frame->indices = (uint32_t *)memory::allocate(frame->indexRoom * sizeof(uint32_t));
    frame->batchRoom = FIRST_BATCH_ROOM;
    frame->batches = (Batch2D *)memory::allocate((size_t)frame->batchRoom * sizeof(Batch2D));
    frame->uploadRoom = FIRST_UPLOAD_ROOM;
    frame->uploads = (ImageUpload *)memory::allocate((size_t)frame->uploadRoom * sizeof(ImageUpload));
    frame->modelRoom = FIRST_MODEL_ROOM;
    frame->models = (ModelDraw *)memory::allocate((size_t)frame->modelRoom * sizeof(ModelDraw));
    defaultScene(&frame->scene);
}

/**
 * Frees the arrays.
 */
void freeFrame(Frame *frame) {
    memory::release(frame->vertices);
    memory::release(frame->indices);
    memory::release(frame->batches);
    memory::release(frame->uploads);
    memory::release(frame->models);
    memset(frame, 0, sizeof(*frame));
}

/**
 * Starts building again.
 */
void beginFrame(Frame *frame, int width, int height) {
    frame->vertexCount = 0;
    frame->indexCount = 0;
    frame->batchCount = 0;
    frame->uploadCount = 0;
    frame->modelCount = 0;
    frame->clip.on = false;
    frame->clearRed = 0.0f;
    frame->clearGreen = 0.0f;
    frame->clearBlue = 0.0f;
    frame->width = width;
    frame->height = height;
}

/**
 * Makes the vertex and index arrays hold 'moreVertices' and 'moreIndices' more.
 */
static void growArrays(Frame *frame, uint32_t moreVertices, uint32_t moreIndices) {
    uint32_t vertexNeed = frame->vertexCount + moreVertices;
    if (vertexNeed > frame->vertexRoom) {
        while (frame->vertexRoom < vertexNeed) {
            frame->vertexRoom *= 2;
        }

        frame->vertices = (Vertex2D *)memory::reallocate(frame->vertices, frame->vertexRoom * sizeof(Vertex2D));
    }

    uint32_t indexNeed = frame->indexCount + moreIndices;
    if (indexNeed > frame->indexRoom) {
        while (frame->indexRoom < indexNeed) {
            frame->indexRoom *= 2;
        }

        frame->indices = (uint32_t *)memory::reallocate(frame->indices, frame->indexRoom * sizeof(uint32_t));
    }
}

/**
 * True when two clips limit the drawing alike (two "whole window" are alike
 * whatever their rectangles).
 */
static bool sameClip(const ClipRect *a, const ClipRect *b) {
    if (!a->on || !b->on) {
        return a->on == b->on;
    }

    return a->x == b->x && a->y == b->y && a->width == b->width && a->height == b->height;
}

/**
 * Room for triangles of one image; a new batch when the image or the clip
 * changes.
 */
uint32_t addTriangles(Frame *frame, Image *image, uint32_t vertexCount, uint32_t indexCount, Vertex2D **vertices,
                      uint32_t **indices) {
    growArrays(frame, vertexCount, indexCount);

    // the same image and clip as the last run continue it; else a new run
    const Batch2D *last = frame->batchCount > 0 ? &frame->batches[frame->batchCount - 1] : nullptr;
    bool continuesBatch = last != nullptr && last->image == image && sameClip(&last->clip, &frame->clip);
    if (!continuesBatch) {
        if (frame->batchCount == frame->batchRoom) {
            frame->batchRoom *= 2;
            frame->batches = (Batch2D *)memory::reallocate(frame->batches, (size_t)frame->batchRoom * sizeof(Batch2D));
        }

        Batch2D *batch = &frame->batches[frame->batchCount];
        batch->image = image;
        batch->clip = frame->clip;
        batch->firstIndex = frame->indexCount;
        batch->indexCount = 0;
        frame->batchCount++;
    }

    frame->batches[frame->batchCount - 1].indexCount += indexCount;

    // the room handed to the caller
    uint32_t firstVertex = frame->vertexCount;
    *vertices = &frame->vertices[firstVertex];
    *indices = &frame->indices[frame->indexCount];
    frame->vertexCount += vertexCount;
    frame->indexCount += indexCount;
    return firstVertex;
}

/**
 * Notes a changed rectangle of an image.
 */
void addUpload(Frame *frame, Image *image, int x, int y, int width, int height) {
    if (frame->uploadCount == frame->uploadRoom) {
        frame->uploadRoom *= 2;
        frame->uploads = (ImageUpload *)memory::reallocate(frame->uploads,
                                                           (size_t)frame->uploadRoom * sizeof(ImageUpload));
    }

    ImageUpload *upload = &frame->uploads[frame->uploadCount];
    upload->image = image;
    upload->x = x;
    upload->y = y;
    upload->width = width;
    upload->height = height;
    frame->uploadCount++;
}

/**
 * The clip of what follows.
 */
void setFrameClip(Frame *frame, ClipRect clip) {
    frame->clip = clip;
}

/**
 * The default camera and light.
 */
void defaultScene(Scene3D *scene) {
    memset(scene, 0, sizeof(*scene));

    // the identity for both matrices
    for (int i = 0; i < 4; i++) {
        scene->view[i * 5] = 1.0f;
        scene->projection[i * 5] = 1.0f;
    }

    // a light going down, backwards and to the right: (0.3, -1, -0.5)
    // normalized
    scene->light[0] = 0.26f;
    scene->light[1] = -0.86f;
    scene->light[2] = -0.43f;
    scene->ambient = 0.35f;
}

/**
 * A model drawn in the frame.
 */
void addModelDraw(Frame *frame, Model *model, const float *matrix) {
    if (frame->modelCount == frame->modelRoom) {
        frame->modelRoom *= 2;
        frame->models = (ModelDraw *)memory::reallocate(frame->models, (size_t)frame->modelRoom * sizeof(ModelDraw));
    }

    ModelDraw *draw = &frame->models[frame->modelCount];
    draw->model = model;
    memcpy(draw->matrix, matrix, sizeof(draw->matrix));
    frame->modelCount++;
}
