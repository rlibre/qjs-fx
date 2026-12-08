/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "painter.h"

#include <math.h>
#include <string.h>

// The shapes (rectangles, lines, discs) are quads whose edges the fragment
// shader smooths (renderer.cpp): each quad is the shape plus a margin of one
// pixel all round, where the shader fades the edge out.

// ### State ####################################################################

/**
 * Starts painting into a frame.
 */
void beginPainting(Painter *painter, Frame *frame) {
    painter->frame = frame;
    painter->color = 0xffffffff;
    painter->tint[0] = 1.0f;
    painter->tint[1] = 1.0f;
    painter->tint[2] = 1.0f;
    painter->tint[3] = 1.0f;
    painter->gradient = nullptr;
    painter->transform = Transform{ 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };
    painter->depth = 0;
    frame->scene = painter->scene;
}

/**
 * The current color.
 */
void setColor(Painter *painter, float red, float green, float blue, float alpha) {
    painter->color = premultipliedColor(red, green, blue, alpha);
    painter->tint[0] = red;
    painter->tint[1] = green;
    painter->tint[2] = blue;
    painter->tint[3] = alpha;
    painter->gradient = nullptr;
}

/**
 * The gradient of the shapes that follow.
 */
void setGradient(Painter *painter, Gradient *gradient) {
    painter->gradient = gradient;
}

/**
 * The blend mode of what follows (kept by the frame, as its clip).
 */
void setBlend(Painter *painter, BlendMode mode) {
    setFrameBlend(painter->frame, mode);
}

/**
 * The shader of what follows (kept by the frame, as its blend mode).
 */
void setShader(Painter *painter, ShaderUse use) {
    setFrameShader(painter->frame, use);
}

/**
 * Saves the transform, the blend mode and the shader.
 */
bool pushState(Painter *painter) {
    if (painter->depth == TRANSFORM_STACK) {
        return false;
    }

    painter->stack[painter->depth] = painter->transform;
    painter->blendStack[painter->depth] = painter->frame->blend;
    painter->shaderStack[painter->depth] = painter->frame->shader;
    painter->depth++;
    return true;
}

/**
 * Restores the transform, the blend mode and the shader.
 */
bool popState(Painter *painter) {
    if (painter->depth == 0) {
        return false;
    }

    painter->depth--;
    painter->transform = painter->stack[painter->depth];
    setFrameBlend(painter->frame, painter->blendStack[painter->depth]);
    setFrameShader(painter->frame, painter->shaderStack[painter->depth]);
    return true;
}

/**
 * The current transform followed by 'next' (applied first to the points):
 * current x next.
 */
static void compose(Painter *painter, Transform next) {
    Transform t = painter->transform;
    painter->transform.a = t.a * next.a + t.c * next.b;
    painter->transform.b = t.b * next.a + t.d * next.b;
    painter->transform.c = t.a * next.c + t.c * next.d;
    painter->transform.d = t.b * next.c + t.d * next.d;
    painter->transform.e = t.a * next.e + t.c * next.f + t.e;
    painter->transform.f = t.b * next.e + t.d * next.f + t.f;
}

/**
 * A translation.
 */
void translate(Painter *painter, float x, float y) {
    compose(painter, Transform{ 1.0f, 0.0f, 0.0f, 1.0f, x, y });
}

/**
 * A rotation.
 */
void rotate(Painter *painter, float angle) {
    float cosine = cosf(angle);
    float sine = sinf(angle);
    compose(painter, Transform{ cosine, sine, -sine, cosine, 0.0f, 0.0f });
}

/**
 * A scaling.
 */
void scale(Painter *painter, float sx, float sy) {
    compose(painter, Transform{ sx, 0.0f, 0.0f, sy, 0.0f, 0.0f });
}

/**
 * Writes vertex 'vertex' at (x, y) through the current transform, part of no
 * shape (SHAPE_NONE: an image, a glyph).
 */
static void putVertex(const Painter *painter, Vertex2D *vertex, float x, float y, float u, float v) {
    const Transform *t = &painter->transform;
    vertex->x = t->a * x + t->c * y + t->e;
    vertex->y = t->b * x + t->d * y + t->f;
    vertex->u = u;
    vertex->v = v;
    vertex->color = painter->color;
    vertex->shapeX = 0.0f;
    vertex->shapeY = 0.0f;
    vertex->shapeA = 0.0f;
    vertex->shapeB = 0.0f;
    vertex->shape = SHAPE_NONE;
    vertex->shapeR = 0.0f;
    vertex->gradientX = 0.0f;
    vertex->gradientY = 0.0f;
    vertex->gradient = GRADIENT_NONE;
}

/**
 * The point (x, y) of the painter's coordinates in the frame of 'gradient',
 * into the vertex (an affine map: the GPU interpolates it exactly; the
 * shader makes t of it): linear: t along it; radial: over its radius;
 * conic: turned so that its start angle is 0.
 */
static void putGradientPoint(const Gradient *gradient, Vertex2D *vertex, float x, float y) {
    float dx = x - gradient->x1;
    float dy = y - gradient->y1;
    float gradientX = 0.0f;
    float gradientY = 0.0f;

    if (gradient->kind == GRADIENT_LINEAR) {
        float alongX = gradient->x2 - gradient->x1;
        float alongY = gradient->y2 - gradient->y1;
        float lengthSquared = alongX * alongX + alongY * alongY;
        gradientX = lengthSquared > 0.0f ? (dx * alongX + dy * alongY) / lengthSquared : 0.0f;
    } else if (gradient->kind == GRADIENT_RADIAL) {
        float radius = gradient->x2;
        gradientX = radius > 0.0f ? dx / radius : 0.0f;
        gradientY = radius > 0.0f ? dy / radius : 0.0f;
    } else {
        float cosine = cosf(gradient->x2);
        float sine = sinf(gradient->x2);
        gradientX = dx * cosine + dy * sine;
        gradientY = dy * cosine - dx * sine;
    }

    vertex->gradientX = gradientX;
    vertex->gradientY = gradientY;
    vertex->gradient = gradient->kind;
    vertex->color = 0xffffffff;
}

// A shape as the shader smooths it: a box, a disc or an arc, in its own frame
// (its center at 0, its axes along 'axisX' and the perpendicular).
struct Shape {
    float              centerX;        // its center, in the painter's coordinates
    float              centerY;
    float              axisX;          // the direction of its x axis there (unit length)
    float              axisY;
    float              halfX;          // the half sizes of what it covers in its frame (its quad, less
    float              halfY;          // the margin)
    float              a;              // SHAPE_BOX: half width; SHAPE_DISC, SHAPE_ARC: radius
    float              b;              // SHAPE_BOX: half height; SHAPE_DISC: radius too; SHAPE_ARC: half width
    float              kind;           // SHAPE_BOX, SHAPE_DISC or SHAPE_ARC
    float              radius;         // SHAPE_BOX: of its rounded corners (0: square); SHAPE_ARC: half its angle
};

/**
 * The length on the screen, in pixels, of a unit vector (x, y) of the
 * painter's coordinates (through the current transform).
 */
static float screenLength(const Painter *painter, float x, float y) {
    const Transform *t = &painter->transform;
    float screenX = t->a * x + t->c * y;
    float screenY = t->b * x + t->d * y;
    return sqrtf(screenX * screenX + screenY * screenY);
}

/**
 * A shape: one quad of the white image, the shape plus one pixel of margin
 * all round, its vertices carrying where they are in the shape for the
 * shader.
 */
static void shapeQuad(Painter *painter, const Shape *shape) {
    // one pixel of the screen along each axis of the shape, in its units;
    // nothing to draw when the transform flattens it
    float pixelsAlongX = screenLength(painter, shape->axisX, shape->axisY);
    float pixelsAlongY = screenLength(painter, -shape->axisY, shape->axisX);
    if (pixelsAlongX <= 0.0f || pixelsAlongY <= 0.0f) {
        return;
    }

    float halfX = shape->halfX + 1.0f / pixelsAlongX;
    float halfY = shape->halfY + 1.0f / pixelsAlongY;

    // painted with the gradient's ramp, else the white pixel and the color
    const Gradient *gradient = painter->gradient;
    Image *image = gradient != nullptr ? gradientRamp(painter->gradient) : nullptr;

    Vertex2D *vertices;
    uint32_t *indices;
    uint32_t first = addTriangles(painter->frame, image, 4, 6, &vertices, &indices);

    // the corners in the shape's frame, round it, then in the painter's
    const float localX[4] = { -halfX, halfX, halfX, -halfX };
    const float localY[4] = { -halfY, -halfY, halfY, halfY };

    for (int i = 0; i < 4; i++) {
        float x = shape->centerX + localX[i] * shape->axisX - localY[i] * shape->axisY;
        float y = shape->centerY + localX[i] * shape->axisY + localY[i] * shape->axisX;
        putVertex(painter, &vertices[i], x, y, 0.5f, 0.5f);
        vertices[i].shapeX = localX[i];
        vertices[i].shapeY = localY[i];
        vertices[i].shapeA = shape->a;
        vertices[i].shapeB = shape->b;
        vertices[i].shape = shape->kind;
        vertices[i].shapeR = shape->radius;
        if (gradient != nullptr) {
            putGradientPoint(gradient, &vertices[i], x, y);
        }
    }

    // triangles 0 1 2 and 0 2 3
    indices[0] = first;
    indices[1] = first + 1;
    indices[2] = first + 2;
    indices[3] = first;
    indices[4] = first + 2;
    indices[5] = first + 3;
}

// ### Primitives ###############################################################

/**
 * A quad of 'image' (nullptr: white): the corners x[i], y[i] in order round
 * it, the texture rectangle (u0, v0)-(u1, v1) on them. Returns its 4
 * vertices (in the frame: valid until the next addition).
 */
static Vertex2D *quad(Painter *painter, Image *image, const float *x, const float *y, float u0, float v0, float u1,
                      float v1) {
    Vertex2D *vertices;
    uint32_t *indices;
    uint32_t first = addTriangles(painter->frame, image, 4, 6, &vertices, &indices);

    // the corners, with the corners of the texture rectangle
    const float u[4] = { u0, u1, u1, u0 };
    const float v[4] = { v0, v0, v1, v1 };

    for (int i = 0; i < 4; i++) {
        putVertex(painter, &vertices[i], x[i], y[i], u[i], v[i]);
    }

    // triangles 0 1 2 and 0 2 3
    indices[0] = first;
    indices[1] = first + 1;
    indices[2] = first + 2;
    indices[3] = first;
    indices[4] = first + 2;
    indices[5] = first + 3;
    return vertices;
}

/**
 * A filled rectangle: a box along the axes, its radius at most half its
 * smaller side.
 */
void fillRectangle(Painter *painter, float x, float y, float width, float height, float radius) {
    float halfWidth = fabsf(width) / 2.0f;
    float halfHeight = fabsf(height) / 2.0f;
    float largest = halfWidth < halfHeight ? halfWidth : halfHeight;
    float corner = radius < 0.0f ? 0.0f : (radius > largest ? largest : radius);

    Shape box = { x + width / 2.0f, y + height / 2.0f, 1.0f, 0.0f, halfWidth, halfHeight,
                  halfWidth, halfHeight, SHAPE_BOX, corner };
    shapeQuad(painter, &box);
}

/**
 * A filled disc.
 */
void fillCircle(Painter *painter, float x, float y, float radius) {
    Shape disc = { x, y, 1.0f, 0.0f, radius, radius, radius, radius, SHAPE_DISC, 0.0f };
    shapeQuad(painter, &disc);
}

/**
 * An arc around (x, y): its band 'width' wide centered on 'radius', from the
 * angle 'from' to 'to' (radians, either order; a turn or more: a ring).
 */
void drawArc(Painter *painter, float x, float y, float radius, float from, float to, float width) {
    // its half angle (pi: a whole ring), and the direction of its middle,
    // the x axis of its frame
    const float pi = 3.14159265f;
    float halfAngle = fabsf(to - from) / 2.0f;
    if (halfAngle > pi) {
        halfAngle = pi;
    }

    float middle = (from + to) / 2.0f;
    float halfWidth = fabsf(width) / 2.0f;
    if (radius <= 0.0f || halfWidth <= 0.0f || halfAngle <= 0.0f) {
        return;
    }

    // a square that holds the whole ring round its center
    float extent = radius + halfWidth;
    Shape arc = { x, y, cosf(middle), sinf(middle), extent, extent, radius, halfWidth, SHAPE_ARC, halfAngle };
    shapeQuad(painter, &arc);
}

/**
 * A line: a box along it, as long as it and 'width' wide (square ends).
 */
void drawLine(Painter *painter, float x1, float y1, float x2, float y2, float width) {
    // its direction
    float dx = x2 - x1;
    float dy = y2 - y1;
    float length = sqrtf(dx * dx + dy * dy);
    if (length <= 0.0f) {
        return;
    }

    // a box centered on its middle, its x axis along it
    float halfLength = length / 2.0f;
    float halfWidth = width / 2.0f;
    Shape box = { (x1 + x2) / 2.0f, (y1 + y2) / 2.0f, dx / length, dy / length, halfLength, halfWidth,
                  halfLength, halfWidth, SHAPE_BOX, 0.0f };
    shapeQuad(painter, &box);
}

/**
 * The vertex of 'mesh' that its index number 'i' names (the vertices three
 * by three without indices).
 */
static uint32_t meshIndex(const TriangleMesh *mesh, int i) {
    if (mesh->shortIndices != nullptr) {
        return mesh->shortIndices[i];
    }

    if (mesh->longIndices != nullptr) {
        return mesh->longIndices[i];
    }

    return (uint32_t)i;
}

/**
 * Triangles of the program's vertices.
 */
void drawTriangles(Painter *painter, const TriangleMesh *mesh) {
    // nothing to draw without vertices or without triangles
    bool hasIndices = mesh->shortIndices != nullptr || mesh->longIndices != nullptr;
    int indexCount = hasIndices ? mesh->indexCount : mesh->vertexCount;
    if (mesh->vertexCount == 0 || indexCount == 0) {
        return;
    }

    Vertex2D *vertices;
    uint32_t *indices;
    uint32_t first = addTriangles(painter->frame, nullptr, (uint32_t)mesh->vertexCount, (uint32_t)indexCount,
                                  &vertices, &indices);

    // the vertices through the transform, on the white pixel, each of its
    // color times the current one
    const float *tint = painter->tint;

    for (int i = 0; i < mesh->vertexCount; i++) {
        putVertex(painter, &vertices[i], mesh->positions[2 * i], mesh->positions[2 * i + 1], 0.5f, 0.5f);
        if (mesh->colors != nullptr) {
            const float *rgba = &mesh->colors[4 * i];
            vertices[i].color = premultipliedColor(rgba[0] * tint[0], rgba[1] * tint[1], rgba[2] * tint[2],
                                                   rgba[3] * tint[3]);
        }
    }

    // the triangles, numbered from the first vertex
    for (int i = 0; i < indexCount; i++) {
        indices[i] = first + meshIndex(mesh, i);
    }
}

/**
 * An image turned around its center.
 */
void drawImage(Painter *painter, Image *image, float x, float y, float angle, float factor) {
    // the half sides, turned
    float cosine = cosf(angle);
    float sine = sinf(angle);
    float halfWidth = (float)image->width * factor / 2.0f;
    float halfHeight = (float)image->height * factor / 2.0f;

    // the corners: top left, top right, bottom right, bottom left before turning
    const float offsetX[4] = { -halfWidth, halfWidth, halfWidth, -halfWidth };
    const float offsetY[4] = { -halfHeight, -halfHeight, halfHeight, halfHeight };
    float cornerX[4];
    float cornerY[4];

    for (int i = 0; i < 4; i++) {
        cornerX[i] = x + offsetX[i] * cosine - offsetY[i] * sine;
        cornerY[i] = y + offsetX[i] * sine + offsetY[i] * cosine;
    }

    quad(painter, image, cornerX, cornerY, 0.0f, 0.0f, 1.0f, 1.0f);
}

// Text scaled or turned takes the shapes of its glyphs from their SDF
// (font.h; user, 2026-12-07: the UI at 150 %). false: back to the bitmaps,
// stretched by the transform (the user asked to be able to go back).
static const bool SDF_TEXT = true;

/**
 * True when 'transform' draws at the size of the font and upright (it only
 * moves): the bitmaps of the glyphs then fall on the pixels.
 */
static bool isUpright(const Transform *transform) {
    const float epsilon = 0.001f;
    bool unitX = fabsf(transform->a - 1.0f) < epsilon && fabsf(transform->b) < epsilon;
    bool unitY = fabsf(transform->d - 1.0f) < epsilon && fabsf(transform->c) < epsilon;
    return unitX && unitY;
}

/**
 * The SDF glyph of 'codepoint' at the pen (pen, baseline) of the painter's
 * coordinates, its SDF pixels scaled to the font's size; the shader makes
 * its coverage from the distance (SHAPE_GLYPH_SDF). Nothing for a glyph
 * without an outline (a space).
 */
static void drawSdfGlyph(Painter *painter, Font *font, uint32_t codepoint, float pen, float baseline) {
    const Glyph *sdf = sdfGlyphOf(font, codepoint, painter->frame);
    if (sdf == nullptr || sdf->width <= 0) {
        return;
    }

    // its rectangle: SDF pixels times the font's pixels per SDF pixel
    float toFont = (float)font->pixelSize / (float)SDF_SIZE;
    float left = pen + (float)sdf->left * toFont;
    float top = baseline - (float)sdf->top * toFont;
    float right = left + (float)sdf->width * toFont;
    float bottom = top + (float)sdf->height * toFont;
    const float cornerX[4] = { left, right, right, left };
    const float cornerY[4] = { top, top, bottom, bottom };
    Vertex2D *vertices = quad(painter, sdf->page, cornerX, cornerY, sdf->u0, sdf->v0, sdf->u1, sdf->v1);

    // read as distances, the page's side to measure them in its pixels
    for (int i = 0; i < 4; i++) {
        vertices[i].shape = SHAPE_GLYPH_SDF;
        vertices[i].shapeA = (float)sdf->page->width;
    }
}

/**
 * A line of text: a quad per glyph from its page, the pen moved by the
 * advances and the kerning, the glyphs on whole pixels of the text's space.
 */
void drawText(Painter *painter, const char *text, float x, float y) {
    Font *font = painter->font;
    if (font == nullptr) {
        return;
    }

    // scaled or turned: the shapes of the glyphs from their SDF
    bool usesSdf = SDF_TEXT && !isUpright(&painter->transform);
    float pen = x;
    float baseline = floorf(y + font->ascent + 0.5f);
    uint32_t previousIndex = 0;
    const char *p = text;

    while (*p != '\0') {
        uint32_t codepoint = nextCodepoint(&p);

        // its advance and index: only measured for the SDF (no bitmap made
        // for nothing), else from its bitmap glyph
        uint32_t index = 0;
        float advance = 0.0f;
        const Glyph *glyph = nullptr;
        if (usesSdf) {
            advance = glyphAdvance(font, codepoint, &index);
        } else {
            glyph = glyphOf(font, codepoint, painter->frame);
            if (glyph == nullptr) {
                continue;
            }

            advance = glyph->advance;
            index = glyph->index;
        }

        // kerning with the previous glyph
        if (previousIndex != 0) {
            pen += kerningOf(font, previousIndex, index);
        }

        // its SDF, scaled to the font's size, at the pen as it is
        if (usesSdf) {
            drawSdfGlyph(painter, font, codepoint, pen, baseline);
        }

        // its bitmap
        if (!usesSdf && glyph->width > 0) {
            float left = floorf(pen + 0.5f) + (float)glyph->left;
            float top = baseline - (float)glyph->top;
            float right = left + (float)glyph->width;
            float bottom = top + (float)glyph->height;
            const float cornerX[4] = { left, right, right, left };
            const float cornerY[4] = { top, top, bottom, bottom };
            quad(painter, glyph->page, cornerX, cornerY, glyph->u0, glyph->v0, glyph->u1, glyph->v1);
        }

        pen += advance;
        previousIndex = index;
    }
}
