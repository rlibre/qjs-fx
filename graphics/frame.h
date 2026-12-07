/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// A frame as the CPU builds it (trial 4's renderer, its CPU half): triangles
// (vertices in pixels, texture coordinates, a premultiplied color) in arrays,
// cut into batches of the same image, plus the rectangles of images whose
// pixels changed. Built by the JS thread, then drawn by the render thread
// (renderer.h) while the JS thread builds the next one into another Frame.
#pragma once

#include <stdint.h>

#include "image.h"
#include "model.h"

// What a vertex belongs to, for the smoothing of its edges by the shader
// (user, 2026-12-07: instead of MSAA's steps): the fragment shader computes
// how much of each pixel the shape covers from its distance to the edge.
static const float SHAPE_NONE = 0.0f;  // an image, a glyph: drawn as they are
static const float SHAPE_BOX = 1.0f;   // a rectangle (and a line): half sizes shapeA x shapeB, corners shapeR
static const float SHAPE_DISC = 2.0f;  // a disc: radius shapeA
static const float SHAPE_ARC = 3.0f;   // an arc around the x axis: radius shapeA, half width shapeB,
                                       // half its angle shapeR (radians; pi or more: a whole ring)
static const float SHAPE_GLYPH_SDF = 4.0f; // a glyph from its SDF (font.h): its page's side shapeA

// A vertex: 56 bytes, the layout of the vertex buffer.
struct Vertex2D {
    float              x;              // position, pixels from the top left of the window
    float              y;
    float              u;              // texture coordinates, 0..1
    float              v;
    uint32_t           color;          // RGBA8 premultiplied, red in the low byte
    float              shapeX;         // the point in the shape's own frame: its center at 0, before the transform
    float              shapeY;
    float              shapeA;         // SHAPE_BOX: half width; SHAPE_DISC, SHAPE_ARC: radius (shape units)
    float              shapeB;         // SHAPE_BOX: half height; SHAPE_ARC: half width of its band
    float              shape;          // SHAPE_NONE, SHAPE_BOX, SHAPE_DISC or SHAPE_ARC
    float              shapeR;         // SHAPE_BOX: radius of its rounded corners (0: square); SHAPE_ARC:
                                       // half its angle
    float              gradientX;      // the point in its gradient's frame (gradient.h): linear: t;
    float              gradientY;      // radial: over the radius; conic: turned to its start
    float              gradient;       // GRADIENT_NONE (its color), _LINEAR, _RADIAL or _CONIC
};

// A rectangle of the window the drawing is limited to (user, 2026-12-07:
// g.clip(), for the lists of stdlib/ui that scroll), in window pixels.
struct ClipRect {
    bool               on;             // false: the whole window
    int                x;
    int                y;
    int                width;
    int                height;
};

// A run of indices drawn with one image and one clip.
struct Batch2D {
    Image             *image;          // borrowed; nullptr: the renderer's white pixel
    ClipRect           clip;           // where it may draw
    uint32_t           firstIndex;     // in the frame's index array
    uint32_t           indexCount;     // indices of the run
};

// A rectangle of an image whose pixels changed while the frame was built:
// the render thread copies it to the image's texture before drawing.
struct ImageUpload {
    Image             *image;          // borrowed
    int                x;              // pixels
    int                y;
    int                width;
    int                height;
};

// The 3D of the frames (user, 2026-12-07): the camera and the light, kept
// from one frame to the next until the program changes them.
struct Scene3D {
    float              view[16];       // world -> camera, column-major
    float              projection[16]; // camera -> clip space (depth 0..1)
    float              light[3];       // the direction the light travels, length 1
    float              ambient;        // the light every face gets, 0..1
};

// A model drawn in a frame.
struct ModelDraw {
    Model             *model;          // borrowed (retired models outlive the frames that draw them)
    float              matrix[16];     // model -> world, column-major
};

/**
 * The scene of a program that has set nothing: the identity for the view
 * and the projection, a light from above, in front, a little to the left.
 */
void             defaultScene(Scene3D *scene);

// A frame. Its 3D (the models) is drawn first, with depth, then its 2D over it.
struct Frame {
    Vertex2D          *vertices;       // malloc'd; vertexRoom of them
    uint32_t           vertexCount;
    uint32_t           vertexRoom;
    uint32_t          *indices;        // malloc'd; indexRoom of them
    uint32_t           indexCount;
    uint32_t           indexRoom;
    Batch2D           *batches;        // malloc'd; batchRoom of them
    int                batchCount;
    int                batchRoom;
    ImageUpload       *uploads;        // malloc'd; uploadRoom of them
    int                uploadCount;
    int                uploadRoom;
    uint64_t           number;         // which frame of the run it is (1, 2...): set when handed to the render thread
    float              clearRed;       // the background, 0..1
    float              clearGreen;
    float              clearBlue;
    int                width;          // the surface the frame is built for, pixels
    int                height;
    float              jsMilliseconds; // the program's update + draw for it, ms (the fps panel)
    ClipRect           clip;           // the clip of the triangles added from now (g.clip)
    Scene3D            scene;          // camera and light of the models
    ModelDraw         *models;         // malloc'd; modelRoom of them
    int                modelCount;
    int                modelRoom;
};

/**
 * An empty frame with room for a first few triangles.
 */
void             initFrame(Frame *frame);

/**
 * Frees the arrays.
 */
void             freeFrame(Frame *frame);

/**
 * Starts building again for a surface of width x height: no triangle, no
 * upload, a black background.
 */
void             beginFrame(Frame *frame, int width, int height);

/**
 * Room for 'vertexCount' vertices and 'indexCount' indices drawn with
 * 'image' (nullptr: white), returned in *vertices and *indices for the caller
 * to write. Returns the number of the first of those vertices: the indices
 * the caller writes are that number plus the position of the vertex among its
 * own. A new batch starts when the image changes.
 */
uint32_t         addTriangles(Frame *frame, Image *image, uint32_t vertexCount, uint32_t indexCount,
                              Vertex2D **vertices, uint32_t **indices);

/**
 * Notes that the rectangle (x, y, width, height) of 'image' changed: copied to
 * its texture before this frame is drawn.
 */
void             addUpload(Frame *frame, Image *image, int x, int y, int width, int height);

/**
 * Limits what is added from now to the rectangle 'clip' of the window
 * ('clip->on' false: the whole window).
 */
void             setFrameClip(Frame *frame, ClipRect clip);

/**
 * Draws 'model' placed by 'matrix' (16 floats, column-major) in this frame.
 */
void             addModelDraw(Frame *frame, Model *model, const float *matrix);
