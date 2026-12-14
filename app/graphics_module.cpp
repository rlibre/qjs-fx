/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "graphics_module.h"

#include <math.h>
#include <string.h>

#include "float_array.h"
#include "gradient.h"
#include "jsbind.h"
#include "matrix.h"
#include "memory.h"
#include "model.h"
#include "modules.h"
#include "ndarray_module.h"
#include "png_image.h"
#include "shader.h"

namespace {

// What the module works with (setGraphicsContext).
GraphicsContext context = {};

// The ambient part of g.light() when not given (as defaultScene()).
constexpr double DEFAULT_AMBIENT = 0.35;

// A replacement of pixels (image.replacePixels) waiting for the next frame
// built: asked at any time (load(), an event, after an await), when the
// frame the JS thread would write may still be drawn; buildFrame() hands the
// waiting ones to the frame it begins (flushImageReplacements).
struct PendingReplacement {
    ::Image           *image;          // borrowed: its JS object drops its replacements before retiring it
    int                x;              // the rectangle replaced, pixels
    int                y;
    int                width;
    int                height;
    uint32_t          *pixels;         // width x height, RGBA8 premultiplied; memory::allocate'd, owned
};

// The replacements waiting, in the order they were asked (JS thread).
PendingReplacement *pendingReplacements = nullptr;   // memory::allocate'd; pendingRoom of them
int                 pendingCount = 0;
int                 pendingRoom = 0;

} // namespace

/**
 * Adds a replacement to those waiting for the next frame (owns 'pixels').
 */
static void addPendingReplacement(::Image *image, int x, int y, int width, int height, uint32_t *pixels) {
    if (pendingCount == pendingRoom) {
        pendingRoom = pendingRoom == 0 ? 8 : pendingRoom * 2;
        size_t bytes = (size_t)pendingRoom * sizeof(PendingReplacement);
        pendingReplacements = (PendingReplacement *)memory::reallocate(pendingReplacements, bytes);
    }

    pendingReplacements[pendingCount] = { image, x, y, width, height, pixels };
    pendingCount++;
}

/**
 * Drops the replacements of 'image' still waiting (its JS object goes: the
 * image is retired, no later frame may copy to it).
 */
static void dropPendingReplacements(::Image *image) {
    int kept = 0;

    for (int i = 0; i < pendingCount; i++) {
        PendingReplacement *pending = &pendingReplacements[i];
        if (pending->image == image) {
            memory::release(pending->pixels);
            continue;
        }

        pendingReplacements[kept] = *pending;
        kept++;
    }

    pendingCount = kept;
}

/**
 * 'count' pixels of RGBA bytes (not premultiplied) into 'out', premultiplied
 * by their alpha (the pixels of an Image).
 */
static void premultiplyPixels(const uint8_t *rgba, size_t count, uint32_t *out) {
    for (size_t i = 0; i < count; i++) {
        const uint8_t *pixel = rgba + i * 4;
        out[i] = premultipliedBytes(pixel[0], pixel[1], pixel[2], pixel[3]);
    }
}

/**
 * The pixels of an image array of uint8 ('view': [height, width] or
 * [height, width, 1 | 3 | 4], any strides) into 'out' (height x width,
 * RGBA8 premultiplied), in one pass: gray gives the three colors, a missing
 * alpha is opaque.
 */
static void premultiplyArrayPixels(const nd::View *view, uint32_t *out) {
    int64_t channels = view->ndim == 3 ? view->shape[2] : 1;
    int64_t channelStride = view->ndim == 3 ? view->strides[2] : 0;
    bool isGray = channels == 1;
    bool hasAlpha = channels == 4;
    const uint8_t *first = nd::firstNumber(view);

    // rows of RGBA bytes one after the other (a whole image, or a region of
    // one): each row as bytes are (measured: twice faster than below)
    bool hasPackedRows = hasAlpha && channelStride == 1 && view->strides[1] == 4;
    if (hasPackedRows) {
        for (int64_t y = 0; y < view->shape[0]; y++) {
            const uint8_t *row = first + y * view->strides[0];
            premultiplyPixels(row, (size_t)view->shape[1], out + y * view->shape[1]);
        }

        return;
    }

    // any other layout: number by number
    for (int64_t y = 0; y < view->shape[0]; y++) {
        const uint8_t *row = first + y * view->strides[0];

        for (int64_t x = 0; x < view->shape[1]; x++) {
            // its numbers: one, three or four, as many bytes apart as the
            // array says
            const uint8_t *pixel = row + x * view->strides[1];
            uint8_t red = pixel[0];
            uint8_t green = isGray ? red : pixel[channelStride];
            uint8_t blue = isGray ? red : pixel[2 * channelStride];
            uint8_t alpha = hasAlpha ? pixel[3 * channelStride] : 255;
            *out = premultipliedBytes(red, green, blue, alpha);
            out++;
        }
    }
}

/**
 * True when 'view' is an image array replacePixels draws (uint8, of shape
 * [height, width] or [height, width, 1 | 3 | 4]) of 'width' x 'height'
 * pixels; else false after a TypeError or a RangeError.
 */
static bool isDrawableArray(const nd::View *view, int width, int height) {
    // not disposed, of uint8
    if (view->block == nullptr) {
        return js::fail("replacePixels: the NDArray is disposed");
    }

    if (view->dtype != nd::DType::Uint8) {
        return js::fail<js::TypeError>("replacePixels: an NDArray of uint8, not %s", nd::dtypeName(view->dtype));
    }

    // the shape of an image
    bool isGrayShape = view->ndim == 2;
    int64_t channels = view->ndim == 3 ? view->shape[2] : 0;
    bool isColorShape = view->ndim == 3 && (channels == 1 || channels == 3 || channels == 4);
    if (!isGrayShape && !isColorShape) {
        return js::fail<js::TypeError>("replacePixels: an NDArray of shape [height, width] or [height, width, 1, 3 "
                                       "or 4]");
    }

    // of the size replaced
    bool sameSize = view->shape[0] == height && view->shape[1] == width;
    if (!sameSize) {
        return js::fail<js::RangeError>("replacePixels: the NDArray has %lld x %lld pixels, the rect %d x %d",
                                        (long long)view->shape[1], (long long)view->shape[0], width, height);
    }

    return true;
}

/**
 * The retirer of the pages of a closed font and of the ramps of gradients:
 * the render thread frees them once no frame draws them ('opaque': the
 * exchange).
 */
static void retireToRenderThread(void *opaque, ::Image *image) {
    retireImage((FrameExchange *)opaque, image);
}

/**
 * The color 'value' ([red, green, blue, alpha?], 0..1; alpha 1 when left
 * out) into 'color' (4 floats); false after a TypeError naming 'function'.
 */
static bool colorOf(const js::Value *value, float *color, const char *function) {
    JSContext *ctx = value->context();
    if (!JS_IsArray(ctx, value->get())) {
        (void)js::fail<js::TypeError>("%s: the color must be an array [red, green, blue, alpha?]", function);
        return false;
    }

    // its length: 3 or 4
    int64_t length = 0;
    JSValue lengthValue = JS_GetPropertyStr(ctx, value->get(), "length");
    JS_ToInt64(ctx, &length, lengthValue);
    JS_FreeValue(ctx, lengthValue);
    if (length != 3 && length != 4) {
        (void)js::fail<js::TypeError>("%s: the color must have 3 or 4 numbers", function);
        return false;
    }

    // each channel a number; alpha 1 when left out
    color[3] = 1.0f;
    for (int i = 0; i < (int)length; i++) {
        JSValue item = JS_GetPropertyUint32(ctx, value->get(), (uint32_t)i);
        double number = 0;
        bool isNumber = JS_IsNumber(item) && JS_ToFloat64(ctx, &number, item) == 0;
        JS_FreeValue(ctx, item);
        if (!isNumber) {
            (void)js::fail<js::TypeError>("%s: the channels of the color must be numbers", function);
            return false;
        }

        color[i] = (float)number;
    }

    return true;
}

/**
 * The indices of g.triangles from 'value' into 'mesh' (a Uint16Array or a
 * Uint32Array, three a triangle, each naming one of its vertices); false
 * after a TypeError or a RangeError.
 */
static bool meshIndicesOf(const js::Value *value, TriangleMesh *mesh) {
    // 16 or 32 bits
    void *data = nullptr;
    size_t count = 0;
    bool isShort = typedArrayOf(value, JS_TYPED_ARRAY_UINT16, &data, &count);
    bool isLong = !isShort && typedArrayOf(value, JS_TYPED_ARRAY_UINT32, &data, &count);
    if (!isShort && !isLong) {
        (void)js::fail<js::TypeError>("g.triangles: the indices must be a Uint16Array or a Uint32Array");
        return false;
    }

    if (count % 3 != 0) {
        (void)js::fail<js::RangeError>("g.triangles: the indices must be 3 a triangle (%lu given)", (unsigned long)count);
        return false;
    }

    mesh->shortIndices = isShort ? (const uint16_t *)data : nullptr;
    mesh->longIndices = isLong ? (const uint32_t *)data : nullptr;
    mesh->indexCount = (int)count;

    // each one names a vertex
    for (int i = 0; i < mesh->indexCount; i++) {
        uint32_t index = isShort ? mesh->shortIndices[i] : mesh->longIndices[i];
        if (index >= (uint32_t)mesh->vertexCount) {
            (void)js::fail<js::RangeError>("g.triangles: index %lu names no vertex (%d of them)", (unsigned long)index,
                                           mesh->vertexCount);
            return false;
        }
    }

    return true;
}

/**
 * The mesh of g.triangles(positions, colors, indices) into 'mesh': the
 * positions a Float32Array (x, y a vertex); the colors, absent or null, or a
 * Float32Array (r, g, b, a a vertex); the indices, absent or null, or see
 * meshIndicesOf (without them: three vertices a triangle). False after a
 * TypeError or a RangeError.
 */
static bool meshOf(const js::Value *positions, const js::Optional<js::Value> *colors,
                   const js::Optional<js::Value> *indices, TriangleMesh *mesh) {
    memset(mesh, 0, sizeof(*mesh));

    // the positions, two numbers a vertex
    void *data = nullptr;
    size_t count = 0;
    if (!typedArrayOf(positions, JS_TYPED_ARRAY_FLOAT32, &data, &count)) {
        (void)js::fail<js::TypeError>("g.triangles: the positions must be a Float32Array");
        return false;
    }

    if (count % 2 != 0) {
        (void)js::fail<js::RangeError>("g.triangles: the positions must be x, y a vertex (%lu numbers given)",
                                       (unsigned long)count);
        return false;
    }

    mesh->positions = (const float *)data;
    mesh->vertexCount = (int)(count / 2);

    // the colors, four numbers a vertex, if given
    bool hasColors = colors->has() && !JS_IsNull(colors->value().get());
    if (hasColors) {
        if (!typedArrayOf(&colors->value(), JS_TYPED_ARRAY_FLOAT32, &data, &count)) {
            (void)js::fail<js::TypeError>("g.triangles: the colors must be a Float32Array");
            return false;
        }

        if (count != (size_t)mesh->vertexCount * 4) {
            (void)js::fail<js::RangeError>("g.triangles: %d vertices need %d colors' numbers (r, g, b, a), not %lu",
                                           mesh->vertexCount, mesh->vertexCount * 4, (unsigned long)count);
            return false;
        }

        mesh->colors = (const float *)data;
    }

    // the indices, if given; else the vertices three by three
    bool hasIndices = indices->has() && !JS_IsNull(indices->value().get());
    if (hasIndices) {
        return meshIndicesOf(&indices->value(), mesh);
    }

    if (mesh->vertexCount % 3 != 0) {
        (void)js::fail<js::RangeError>("g.triangles: without indices, the vertices go 3 a triangle (%d given)",
                                       mesh->vertexCount);
        return false;
    }

    return true;
}

// The JS classes, in their own namespace: their JS names (Image, Font,
// Model) are those of the C++ classes, which would clash with graphics/'s.
namespace api {

// The modes of g.blend(mode), by their JS names.
JS_ENUM(Blend, alpha, add, multiply);

/**
 * The renderer's blend mode of a mode of g.blend().
 */
static BlendMode blendModeOf(Blend blend) {
    switch (blend) {
        case Blend::alpha: {
            return BlendMode::Alpha;
        }
        case Blend::add: {
            return BlendMode::Add;
        }
        case Blend::multiply: {
            return BlendMode::Multiply;
        }
    }

    return BlendMode::Alpha;
}

// The rectangle of image.replacePixels(pixels, rect), pixels; a width or
// a height left out stays -1 (refused: the four are needed).
struct PixelRect {
    int                x = 0;
    int                y = 0;
    int                width = -1;
    int                height = -1;
};
JS_STRUCT(PixelRect, x, y, width, height);

// An image of the program (JS class Image).
class Image {
    JS_CLASS(Image);

public:
    ::Image           *image = nullptr;  // owned until retired by the destructor

    JS_EXPORT(width) int width = 0;    // pixels
    JS_EXPORT(height) int height = 0;  // pixels

    /**
     * image.replacePixels(pixels, rect?): new pixels for the whole image, or
     * for its rectangle 'rect' ({ x, y, width, height }); drawn so from the
     * next frame built. 'pixels': RGBA bytes (not premultiplied, row by
     * row), or an NDArray of uint8 of the shape of an image (gray, RGB or
     * RGBA, any strides). Copied once, premultiplied, into the copy the frame
     * sends to the GPU: the program may change them at once.
     */
    JS_EXPORT(replacePixels) void replacePixels(js::Value pixels, js::Optional<PixelRect> rect) {
        // the rectangle: the whole image without one
        PixelRect area = rect.has() ? rect.value() : PixelRect{ 0, 0, width, height };
        bool hasSize = area.width > 0 && area.height > 0;
        bool inside = area.x >= 0 && area.y >= 0 && area.x + area.width <= width && area.y + area.height <= height;
        if (!hasSize || !inside) {
            return (void)js::fail<js::RangeError>("replacePixels: the rect must be { x, y, width, height } within the "
                                                  "image (%d x %d)", width, height);
        }

        size_t count = (size_t)area.width * (size_t)area.height;
        uint32_t *copy = nullptr;

        // an NDArray: of the shape of an image of that size, converted
        NDArray *array = js::objectOf<NDArray>(pixels.get());
        if (array != nullptr) {
            if (!isDrawableArray(&array->view, area.width, area.height)) {
                return;
            }

            copy = (uint32_t *)memory::allocate(count * sizeof(uint32_t));
            premultiplyArrayPixels(&array->view, copy);
        }

        // else bytes, enough of them
        if (array == nullptr) {
            js::Bytes bytes;
            js::detail::Where where = { "Image.replacePixels", 1, nullptr };
            if (!js::Convert<js::Bytes>::from(pixels.context(), pixels.get(), bytes, where)) {
                return;
            }

            if (bytes.size() < count * 4) {
                return (void)js::fail<js::RangeError>("replacePixels: %d x %d pixels need %lu bytes", area.width,
                                                      area.height, (unsigned long)(count * 4));
            }

            copy = (uint32_t *)memory::allocate(count * sizeof(uint32_t));
            premultiplyPixels(bytes.data(), count, copy);
        }

        // waiting for the next frame, which takes the copy to the texture
        // (the image's own pixels are only the start of its texture)
        addPendingReplacement(image, area.x, area.y, area.width, area.height, copy);
    }

    /**
     * Retires the image (its replacements still waiting dropped): the render
     * thread frees it once no frame can draw it.
     */
    ~Image() {
        if (image != nullptr) {
            dropPendingReplacements(image);
            retireImage(context.exchange, image);
        }
    }
};

// A font of the program at one size (JS class Font).
class Font {
    JS_CLASS(Font);

public:
    ::Font            *font = nullptr;   // owned (with its own copy of the file)

    JS_EXPORT(lineHeight) double lineHeight = 0;  // from one line to the next, pixels

    /**
     * font.width(text): the width of 'text' in pixels, as g.print() draws it.
     */
    JS_EXPORT(width) double width(js::Str text) {
        return textWidth(font, text.data());
    }

    /**
     * Closes the font: its pages go to the render thread, which frees them
     * once no frame draws them.
     */
    ~Font() {
        if (font != nullptr) {
            closeFont(font, &retireToRenderThread, context.exchange);
        }
    }
};

// A gradient of the program (JS class Gradient): newLinearGradient,
// newRadialGradient, newConicGradient; g.gradient(gradient) paints with it.
class Gradient {
    JS_CLASS(Gradient);

public:
    ::Gradient        *gradient = nullptr;  // owned

    /**
     * gradient.addColorStop(offset, color): a stop at 'offset' (0..1, else a
     * RangeError) of 'color' ([red, green, blue, alpha?], 0..1).
     */
    JS_EXPORT(addColorStop) void addColorStop(double offset, js::Value color) {
        bool offsetValid = offset >= 0.0 && offset <= 1.0;
        if (!offsetValid) {
            return (void)js::fail<js::RangeError>("addColorStop: the offset must be 0 to 1");
        }

        float channels[4];
        if (!colorOf(&color, channels, "addColorStop")) {
            return;
        }

        addGradientStop(gradient, (float)offset, channels, &retireToRenderThread, context.exchange);
    }

    /**
     * Frees it; its ramp goes to the render thread.
     */
    ~Gradient() {
        if (gradient != nullptr) {
            freeGradient(gradient, &retireToRenderThread, context.exchange);
        }
    }
};

// A 3D model of the program (JS class Model).
class Model {
    JS_CLASS(Model);

public:
    ::Model           *model = nullptr;  // owned until retired by the destructor

    JS_EXPORT(minX) double minX = 0;   // the bounds of its vertices, in its own units
    JS_EXPORT(minY) double minY = 0;
    JS_EXPORT(minZ) double minZ = 0;
    JS_EXPORT(maxX) double maxX = 0;
    JS_EXPORT(maxY) double maxY = 0;
    JS_EXPORT(maxZ) double maxZ = 0;

    /**
     * Retires the model: the render thread frees it once no frame can draw it.
     */
    ~Model() {
        if (model != nullptr) {
            retireModel(context.exchange, model);
        }
    }
};

// A shader of the program (JS class Shader): newShader.
class Shader {
    JS_CLASS(Shader);

public:
    ::Shader          *shader = nullptr; // owned until retired by the destructor

    /**
     * Retires the shader: the render thread frees it once no frame draws
     * with it.
     */
    ~Shader() {
        if (shader != nullptr) {
            retireShader(context.exchange, shader);
        }
    }
};

/**
 * The params of g.shader from 'value' (a Float32Array of SHADER_PARAMS_SIZE
 * numbers at most; absent or null: none) into a new block of the frame
 * being built, its index in *block; false after a TypeError or a RangeError.
 */
static bool shaderParamsOf(const js::Optional<js::Value> *value, int *block) {
    // none: a block of zeros
    bool hasParams = value->has() && !JS_IsNull(value->value().get());
    if (!hasParams) {
        *block = addShaderParams(context.painter->frame, nullptr, 0);
        return true;
    }

    // a Float32Array, not too long
    void *data = nullptr;
    size_t count = 0;
    if (!typedArrayOf(&value->value(), JS_TYPED_ARRAY_FLOAT32, &data, &count)) {
        (void)js::fail<js::TypeError>("g.shader: the params must be a Float32Array");
        return false;
    }

    if (count > (size_t)SHADER_PARAMS_SIZE) {
        (void)js::fail<js::RangeError>("g.shader: %d params at most (%lu given)", SHADER_PARAMS_SIZE,
                                       (unsigned long)count);
        return false;
    }

    *block = addShaderParams(context.painter->frame, (const float *)data, (int)count);
    return true;
}

/**
 * The images of g.shader from 'value' (an array of SHADER_IMAGE_SLOTS
 * Images at most, each one or null; absent or null: none) into 'images'
 * (nullptr where none: white); false after a TypeError or a RangeError.
 */
static bool shaderImagesOf(const js::Optional<js::Value> *value, ::Image **images) {
    for (int slot = 0; slot < SHADER_IMAGE_SLOTS; slot++) {
        images[slot] = nullptr;
    }

    // none
    bool hasImages = value->has() && !JS_IsNull(value->value().get());
    if (!hasImages) {
        return true;
    }

    // an array, not too long
    JSContext *ctx = value->value().context();
    JSValueConst array = value->value().get();
    if (!JS_IsArray(ctx, array)) {
        (void)js::fail<js::TypeError>("g.shader: the images must be an array of Images");
        return false;
    }

    int64_t length = 0;
    JSValue lengthValue = JS_GetPropertyStr(ctx, array, "length");
    JS_ToInt64(ctx, &length, lengthValue);
    JS_FreeValue(ctx, lengthValue);
    if (length > SHADER_IMAGE_SLOTS) {
        (void)js::fail<js::RangeError>("g.shader: %d images at most (%lld given)", SHADER_IMAGE_SLOTS,
                                       (long long)length);
        return false;
    }

    // each one an Image, or null for white
    for (int slot = 0; slot < (int)length; slot++) {
        JSValue item = JS_GetPropertyUint32(ctx, array, (uint32_t)slot);
        bool isEmpty = JS_IsNull(item) || JS_IsUndefined(item);
        Image *image = nullptr;
        js::detail::Where where = { "g.shader", 3, nullptr };
        bool converted = isEmpty || js::Convert<Image *>::from(ctx, item, image, where);
        JS_FreeValue(ctx, item);
        if (!converted) {
            return false;
        }

        images[slot] = image != nullptr ? image->image : nullptr;
    }

    return true;
}

// The drawing object given to draw(g) (JS class Graphics).
class Graphics {
    JS_CLASS(Graphics);

public:
    JS_EXPORT(width) int width = 0;    // the window this frame, pixels
    JS_EXPORT(height) int height = 0;
    JS_EXPORT(devicePixelRatio) double devicePixelRatio = 1;  // its display scale (1.5 at 150 %)
    JS_EXPORT(frameNumber) double frameNumber = 0;            // the number of the frame being built (frameTimes())

    js::Value          currentFont;    // the Font of print(), kept alive while the painter draws with it
    js::Value          currentGradient; // the Gradient of the shapes, kept alive while the painter paints with it

    /**
     * g.clear(r, g, b): the background of the frame (0..1).
     */
    JS_EXPORT(clear) void clear(double red, double green, double blue) {
        Frame *frame = context.painter->frame;
        frame->clearRed = (float)red;
        frame->clearGreen = (float)green;
        frame->clearBlue = (float)blue;
    }

    /**
     * g.color(r, g, b, a = 1): the color of what follows (0..1).
     */
    JS_EXPORT(color) void color(double red, double green, double blue, js::Optional<double> alpha) {
        double opacity = alpha.has() ? alpha.value() : 1.0;
        setColor(context.painter, (float)red, (float)green, (float)blue, (float)opacity);
    }

    /**
     * g.rectangle(x, y, width, height, radius = 0): a filled rectangle, its
     * corners rounded by 'radius'.
     */
    JS_EXPORT(rectangle) void rectangle(double x, double y, double width, double height,
                                        js::Optional<double> radius) {
        double corner = radius.has() ? radius.value() : 0.0;
        fillRectangle(context.painter, (float)x, (float)y, (float)width, (float)height, (float)corner);
    }

    /**
     * g.clip(x, y, width, height): what follows is drawn only in that
     * rectangle of the window (pixels, the transform not applied); g.clip():
     * in the whole window again. The 2D only; back to the whole window at
     * each frame.
     */
    JS_EXPORT(clip) void clip(js::Optional<double> x, js::Optional<double> y, js::Optional<double> width,
                              js::Optional<double> height) {
        // no argument: the whole window
        ClipRect area = {};
        if (!x.has()) {
            setFrameClip(context.painter->frame, area);
            return;
        }

        // else the four, rounded to whole pixels
        bool complete = y.has() && width.has() && height.has();
        if (!complete) {
            return (void)js::fail<js::TypeError>("g.clip: x, y, width and height, or nothing");
        }

        area.on = true;
        area.x = (int)floor(x.value());
        area.y = (int)floor(y.value());
        area.width = (int)ceil(width.value());
        area.height = (int)ceil(height.value());
        setFrameClip(context.painter->frame, area);
    }

    /**
     * g.circle(x, y, radius): a filled disc.
     */
    JS_EXPORT(circle) void circle(double x, double y, double radius) {
        fillCircle(context.painter, (float)x, (float)y, (float)radius);
    }

    /**
     * g.arc(x, y, radius, from, to, width = 1): an arc around (x, y), its
     * band centered on 'radius', from the angle 'from' to 'to' (radians).
     */
    JS_EXPORT(arc) void arc(double x, double y, double radius, double from, double to,
                            js::Optional<double> width) {
        double thickness = width.has() ? width.value() : 1.0;
        drawArc(context.painter, (float)x, (float)y, (float)radius, (float)from, (float)to, (float)thickness);
    }

    /**
     * g.line(x1, y1, x2, y2, width = 1): a line.
     */
    JS_EXPORT(line) void line(double x1, double y1, double x2, double y2, js::Optional<double> width) {
        double thickness = width.has() ? width.value() : 1.0;
        drawLine(context.painter, (float)x1, (float)y1, (float)x2, (float)y2, (float)thickness);
    }

    /**
     * g.draw(image, x, y, angle = 0, scale = 1): the image centered on (x, y).
     */
    JS_EXPORT(draw) void draw(Image *image, double x, double y, js::Optional<double> angle,
                              js::Optional<double> factor) {
        double turn = angle.has() ? angle.value() : 0.0;
        double size = factor.has() ? factor.value() : 1.0;
        drawImage(context.painter, image->image, (float)x, (float)y, (float)turn, (float)size);
    }

    /**
     * g.triangles(positions, colors?, indices?): triangles of the program's
     * vertices (user, 2026-12-08), see meshOf; each vertex of its color
     * times the current one.
     */
    JS_EXPORT(triangles) void triangles(js::Value positions, js::Optional<js::Value> colors,
                                        js::Optional<js::Value> indices) {
        TriangleMesh mesh;
        if (meshOf(&positions, &colors, &indices, &mesh)) {
            drawTriangles(context.painter, &mesh);
        }
    }

    /**
     * g.print(text, x, y): a line of text in the current font, (x, y) the top
     * left of the line.
     */
    JS_EXPORT(print) void print(js::Str text, double x, double y) {
        drawText(context.painter, text.data(), (float)x, (float)y);
    }

    /**
     * g.gradient(gradient): the shapes that follow (rectangles, discs,
     * lines, arcs) painted with 'gradient', until g.color(); text and images
     * keep the color.
     */
    JS_EXPORT(gradient) void gradient(js::Value gradient) {
        // a Gradient of the module
        Gradient *chosen = nullptr;
        js::detail::Where where = { "g.gradient", 1, nullptr };
        if (!js::Convert<Gradient *>::from(gradient.context(), gradient.get(), chosen, where)) {
            return;
        }

        // kept here as long as the painter paints with it
        currentGradient = gradient;
        setGradient(context.painter, chosen->gradient);
    }

    /**
     * g.font(font): the font of what print() draws next.
     */
    JS_EXPORT(font) void font(js::Value font) {
        // a Font of the module
        Font *chosen = nullptr;
        js::detail::Where where = { "g.font", 1, nullptr };
        if (!js::Convert<Font *>::from(font.context(), font.get(), chosen, where)) {
            return;
        }

        // kept here as long as the painter uses it: a font the program drops
        // stays open while it is the current one
        currentFont = font;
        context.painter->font = chosen->font;
    }

    /**
     * g.camera(view, projection): the camera of the models, two matrices
     * (Float32Arrays of 16, column-major: qjsfx/math3d's lookAt and
     * perspective), kept from frame to frame.
     */
    JS_EXPORT(camera) void camera(js::Value view, js::Value projection) {
        const float *viewFloats = floatsOf(&view, MATRIX_FLOATS);
        const float *projectionFloats = floatsOf(&projection, MATRIX_FLOATS);
        bool valid = viewFloats != nullptr && projectionFloats != nullptr;
        if (!valid) {
            return (void)js::fail<js::TypeError>("g.camera: view and projection must be Float32Arrays of 16");
        }

        // kept by the painter, and in the frame being built
        Scene3D *scene = &context.painter->scene;
        memcpy(scene->view, viewFloats, sizeof(scene->view));
        memcpy(scene->projection, projectionFloats, sizeof(scene->projection));
        context.painter->frame->scene = *scene;
    }

    /**
     * g.light(x, y, z, ambient = 0.35): the direction the light travels and
     * the part of light every face gets (0..1), kept from frame to frame.
     */
    JS_EXPORT(light) void light(double x, double y, double z, js::Optional<double> ambient) {
        // a direction, made of length 1
        double length = sqrt(x * x + y * y + z * z);
        if (!(length > 0.0)) {
            return (void)js::fail<js::RangeError>("g.light: the direction must not be 0, 0, 0");
        }

        double part = ambient.has() ? ambient.value() : DEFAULT_AMBIENT;
        bool partValid = part >= 0.0 && part <= 1.0;
        if (!partValid) {
            return (void)js::fail<js::RangeError>("g.light: the ambient part must be 0 to 1");
        }

        // kept by the painter, and in the frame being built
        Scene3D *scene = &context.painter->scene;
        scene->light[0] = (float)(x / length);
        scene->light[1] = (float)(y / length);
        scene->light[2] = (float)(z / length);
        scene->ambient = (float)part;
        context.painter->frame->scene = *scene;
    }

    /**
     * g.model(model, matrix?): draws the model placed by 'matrix' (a
     * Float32Array of 16; else where it was made), under the 2D.
     */
    JS_EXPORT(model) void model(Model *drawn, js::Optional<js::Value> matrix) {
        // its matrix, or the identity
        float placed[MATRIX_FLOATS];
        if (matrix.has()) {
            const float *floats = floatsOf(&matrix.value(), MATRIX_FLOATS);
            if (floats == nullptr) {
                return (void)js::fail<js::TypeError>("g.model: the matrix must be a Float32Array of 16");
            }

            memcpy(placed, floats, sizeof(placed));
        } else {
            matrixIdentity(placed);
        }

        addModelDraw(context.painter->frame, drawn->model, placed);
    }

    /**
     * g.blend(mode): how what follows mixes with what is under it: "alpha"
     * (it covers it, the mode of each frame at its start), "add" (it adds
     * to it: light), "multiply" (it multiplies it: a tinted glass).
     */
    JS_EXPORT(blend) void blend(Blend mode) {
        setBlend(context.painter, blendModeOf(mode));
    }

    /**
     * g.shader(shader, params?, images?): draws what follows with a shader
     * of the program (null: the renderer's own), given 'params' (a
     * Float32Array of 64 numbers at most) and 'images' (an array of 3
     * Images at most), until the next call, a pop() or the next frame.
     */
    JS_EXPORT(shader) void shader(js::Value shader, js::Optional<js::Value> params,
                                  js::Optional<js::Value> images) {
        // null: the renderer's own shader
        if (JS_IsNull(shader.get()) || JS_IsUndefined(shader.get())) {
            setShader(context.painter, ShaderUse{ nullptr, -1, {} });
            return;
        }

        // a Shader of the module, its images and its params
        Shader *chosen = nullptr;
        js::detail::Where where = { "g.shader", 1, nullptr };
        if (!js::Convert<Shader *>::from(shader.context(), shader.get(), chosen, where)) {
            return;
        }

        ShaderUse use = { chosen->shader, -1, {} };
        if (!shaderImagesOf(&images, use.images)) {
            return;
        }

        if (!shaderParamsOf(&params, &use.params)) {
            return;
        }

        setShader(context.painter, use);
    }

    /**
     * g.push(): saves the transform, the blend mode and the shader.
     */
    JS_EXPORT(push) void push() {
        if (!pushState(context.painter)) {
            return (void)js::fail<js::RangeError>("push: more than %d transforms saved", TRANSFORM_STACK);
        }
    }

    /**
     * g.pop(): restores the last transform, blend mode and shader saved.
     */
    JS_EXPORT(pop) void pop() {
        if (!popState(context.painter)) {
            return (void)js::fail<js::RangeError>("pop: no transform saved");
        }
    }

    /**
     * g.translate(x, y): moves what follows.
     */
    JS_EXPORT(translate) void translate(double x, double y) {
        ::translate(context.painter, (float)x, (float)y);
    }

    /**
     * g.rotate(angle): turns what follows (radians, clockwise on the screen).
     */
    JS_EXPORT(rotate) void rotate(double angle) {
        ::rotate(context.painter, (float)angle);
    }

    /**
     * g.scale(sx, sy = sx): scales what follows.
     */
    JS_EXPORT(scale) void scale(double sx, js::Optional<double> sy) {
        double vertical = sy.has() ? sy.value() : sx;
        ::scale(context.painter, (float)sx, (float)vertical);
    }
};

} // namespace api

namespace {

// The drawing object made by newGraphicsObject() (one per run).
api::Graphics *mainGraphics = nullptr;

/**
 * newImage(png): the image of a PNG file given as its bytes (graphics/png_image.cpp).
 */
js::Value newImageFromPng(const js::Bytes *png) {
    // the image decoded from the bytes
    char error[512];
    ::Image *image = decodePngImage(png->data(), png->size(), error, sizeof(error));
    if (image == nullptr) {
        return js::fail("newImage: %s", error);
    }

    // its JS object
    js::Created<api::Image> created = js::create<api::Image>();
    if (created.object == nullptr) {
        freeImage(image);
        return js::Value();
    }

    created.object->image = image;
    created.object->width = image->width;
    created.object->height = image->height;
    return created.value;
}

/**
 * newImage(width, height, pixels?): an image of width x height pixels, from
 * RGBA bytes (not premultiplied, row by row), else transparent.
 */
js::Value newImageFromPixels(int width, int height, js::Optional<js::Bytes> pixels) {
    // its size, then its bytes if given
    bool sizeValid = width > 0 && height > 0 && width <= IMAGE_MAX_SIDE && height <= IMAGE_MAX_SIDE;
    if (!sizeValid) {
        return js::fail<js::RangeError>("newImage: the size must be 1 to %d pixels a side", IMAGE_MAX_SIDE);
    }

    size_t needed = (size_t)width * (size_t)height * 4;
    bool pixelsTooShort = pixels.has() && pixels.value().size() < needed;
    if (pixelsTooShort) {
        return js::fail<js::RangeError>("newImage: %d x %d pixels need %lu bytes", width, height, (unsigned long)needed);
    }

    // the JS object, then its image
    js::Created<api::Image> created = js::create<api::Image>();
    if (created.object == nullptr) {
        return js::Value();
    }

    ::Image *image = newImage(width, height);

    // the bytes premultiplied by their alpha
    if (pixels.has()) {
        premultiplyPixels(pixels.value().data(), (size_t)width * (size_t)height, image->pixels);
    }

    created.object->image = image;
    created.object->width = width;
    created.object->height = height;
    return created.value;
}

/**
 * newImage(png) or newImage(width, height, pixels?): the first argument
 * tells which (a number: a width; else the bytes of a PNG file, as an import
 * with { type: "bytes" } gives them). Returns the JS object as a js::Value:
 * that reference is the one given to JS (a pointer returned instead would be
 * to an object freed with the Created).
 */
js::Value newImageFunction(js::Value first, js::Optional<js::Value> second, js::Optional<js::Bytes> pixels) {
    JSContext *ctx = first.context();

    // the bytes of a PNG file: nothing else may follow
    bool isNumber = JS_IsNumber(first.get());
    if (!isNumber) {
        bool moreArguments = second.has() || pixels.has();
        if (moreArguments) {
            return js::fail<js::TypeError>("newImage(png) takes no other argument");
        }

        js::Bytes png;
        js::detail::Where where = { "newImage", 1, nullptr };
        if (!js::Convert<js::Bytes>::from(ctx, first.get(), png, where)) {
            return js::Value();
        }

        return newImageFromPng(&png);
    }

    // else a width and a height
    int width = 0;
    js::detail::Where widthWhere = { "newImage", 1, nullptr };
    if (!js::Convert<int>::from(ctx, first.get(), width, widthWhere)) {
        return js::Value();
    }

    if (!second.has()) {
        return js::fail<js::TypeError>("newImage: a height must follow the width");
    }

    int height = 0;
    js::detail::Where heightWhere = { "newImage", 2, nullptr };
    if (!js::Convert<int>::from(ctx, second.value().get(), height, heightWhere)) {
        return js::Value();
    }

    return newImageFromPixels(width, height, js::meta::move(pixels));
}

/**
 * newModel(bytes): the 3D model of a glTF file imported with { type:
 * "model" } ('qjsfx build' converted it: graphics/model.h). Its vertices are
 * copied: the bytes are not kept.
 */
js::Value newModelFunction(js::Value file) {
    // the bytes
    js::Bytes bytes;
    js::detail::Where where = { "newModel", 1, nullptr };
    if (!js::Convert<js::Bytes>::from(file.context(), file.get(), bytes, where)) {
        return js::Value();
    }

    // the model, then its JS object
    char error[256];
    ::Model *model = readModel(bytes.data(), bytes.size(), error, sizeof(error));
    if (model == nullptr) {
        return js::fail("newModel: %s", error);
    }

    js::Created<api::Model> created = js::create<api::Model>();
    if (created.object == nullptr) {
        freeModel(model);
        return js::Value();
    }

    api::Model *object = created.object;
    object->model = model;
    object->minX = model->min[0];
    object->minY = model->min[1];
    object->minZ = model->min[2];
    object->maxX = model->max[0];
    object->maxY = model->max[1];
    object->maxZ = model->max[2];
    return created.value;
}

/**
 * newFont(bytes, size): the font of a TTF / OTF file given as its bytes, at
 * 'size' pixels per em. The font keeps a copy of the bytes (FreeType reads
 * them as long as it lives): the program's buffer may change or go.
 */
js::Value newFontFunction(js::Value file, int size) {
    // the bytes of the file
    js::Bytes bytes;
    js::detail::Where where = { "newFont", 1, nullptr };
    if (!js::Convert<js::Bytes>::from(file.context(), file.get(), bytes, where)) {
        return js::Value();
    }

    bool sizeValid = size >= 1 && size <= 1000;
    if (!sizeValid) {
        return js::fail<js::RangeError>("newFont: the size must be 1 to 1000 pixels");
    }

    // the font (a copy of the bytes), then its JS object
    char error[256];
    ::Font *font = openFont(context.library, bytes.data(), bytes.size(), size, error, sizeof(error));
    if (font == nullptr) {
        return js::fail("newFont: %s", error);
    }

    js::Created<api::Font> created = js::create<api::Font>();
    if (created.object == nullptr) {
        closeFont(font, &retireToRenderThread, context.exchange);
        return js::Value();
    }

    created.object->font = font;
    created.object->lineHeight = font->lineHeight;
    return created.value;
}

/**
 * newShader(code): a shader of the program, its WGSL 'code' with an
 * effect(color, uv, pixel) function (graphics/shader.h); a SyntaxError with
 * the compiler's message when it does not compile.
 */
js::Value newShaderFunction(js::Str code) {
    // compiled now (the message names the lines of 'code')
    char error[2048];
    ::Shader *shader = newShader(context.device, code.data(), error, sizeof(error));
    if (shader == nullptr) {
        return js::fail<js::SyntaxError>("newShader: %s", error);
    }

    // its JS object
    js::Created<api::Shader> created = js::create<api::Shader>();
    if (created.object == nullptr) {
        retireShader(context.exchange, shader);
        return js::Value();
    }

    created.object->shader = shader;
    return created.value;
}

/**
 * A new Gradient of 'kind' and its geometry (graphics/gradient.h), no stop.
 */
js::Value makeGradient(float kind, double x1, double y1, double x2, double y2) {
    js::Created<api::Gradient> created = js::create<api::Gradient>();
    if (created.object == nullptr) {
        return js::Value();
    }

    created.object->gradient = newGradient(kind, (float)x1, (float)y1, (float)x2, (float)y2);
    return created.value;
}

/**
 * newLinearGradient(x1, y1, x2, y2): from (x1, y1) (offset 0) to (x2, y2) (1).
 */
js::Value newLinearGradientFunction(double x1, double y1, double x2, double y2) {
    return makeGradient(GRADIENT_LINEAR, x1, y1, x2, y2);
}

/**
 * newRadialGradient(x, y, radius): from the center (0) to the radius (1).
 */
js::Value newRadialGradientFunction(double x, double y, double radius) {
    return makeGradient(GRADIENT_RADIAL, x, y, radius, 0.0);
}

/**
 * newConicGradient(x, y, startAngle): around (x, y), from 'startAngle'
 * (radians, the direction of rotate) (0) round a whole turn (1).
 */
js::Value newConicGradientFunction(double x, double y, double startAngle) {
    return makeGradient(GRADIENT_CONIC, x, y, startAngle, 0.0);
}

/**
 * frameTimes(): the times of the frames drawn since the last call, the
 * oldest first: { frames: [{ frame, intervalMs, jsMs, renderMs, acquireMs,
 * uploadMs, encodeMs, presentMs, batches }...], lost }.
 */
js::Value frameTimesFunction() {
    JSContext *ctx = js::context();

    // the frames drawn since the last call (a ring's worth at most)
    FrameTiming *timings = (FrameTiming *)memory::allocate(FRAME_TIMING_COUNT * sizeof(FrameTiming));
    uint64_t lost = 0;
    int count = takeFrameTimings(context.exchange, timings, &lost);

    // one plain object per frame
    JSValue frames = JS_NewArray(ctx);

    for (int i = 0; i < count; i++) {
        const FrameTiming *timing = &timings[i];
        JSValue entry = JS_NewObject(ctx);
        JS_SetPropertyStr(ctx, entry, "frame", JS_NewInt64(ctx, (int64_t)timing->number));
        JS_SetPropertyStr(ctx, entry, "intervalMs", JS_NewFloat64(ctx, timing->intervalMs));
        JS_SetPropertyStr(ctx, entry, "jsMs", JS_NewFloat64(ctx, timing->jsMs));
        JS_SetPropertyStr(ctx, entry, "renderMs", JS_NewFloat64(ctx, timing->renderMs));
        JS_SetPropertyStr(ctx, entry, "acquireMs", JS_NewFloat64(ctx, timing->acquireMs));
        JS_SetPropertyStr(ctx, entry, "uploadMs", JS_NewFloat64(ctx, timing->uploadMs));
        JS_SetPropertyStr(ctx, entry, "encodeMs", JS_NewFloat64(ctx, timing->encodeMs));
        JS_SetPropertyStr(ctx, entry, "presentMs", JS_NewFloat64(ctx, timing->presentMs));
        JS_SetPropertyStr(ctx, entry, "batches", JS_NewInt32(ctx, timing->batches));
        JS_SetPropertyUint32(ctx, frames, (uint32_t)i, entry);
    }

    memory::release(timings);

    // with how many were lost (not read in time)
    JSValue result = JS_NewObject(ctx);
    JS_SetPropertyStr(ctx, result, "frames", frames);
    JS_SetPropertyStr(ctx, result, "lost", JS_NewInt64(ctx, (int64_t)lost));
    return js::Value(ctx, result);
}

} // namespace

/**
 * The "qjsfx/graphics" module: newImage, newFont, frameTimes, and its classes.
 */
JS_MODULE(graphics, module) {
    JS_FUNCTION_AS(module, frameTimesFunction, "frameTimes");
    JS_FUNCTION_AS(module, newImageFunction, "newImage");
    JS_FUNCTION_AS(module, newFontFunction, "newFont");
    JS_FUNCTION_AS(module, newModelFunction, "newModel");
    JS_FUNCTION_AS(module, newShaderFunction, "newShader");
    JS_FUNCTION_AS(module, newLinearGradientFunction, "newLinearGradient");
    JS_FUNCTION_AS(module, newRadialGradientFunction, "newRadialGradient");
    JS_FUNCTION_AS(module, newConicGradientFunction, "newConicGradient");
    JS_ADD_CLASS(module, api::Image);
    JS_ADD_CLASS(module, api::Gradient);
    JS_ADD_CLASS(module, api::Font);
    JS_ADD_CLASS(module, api::Model);
    JS_ADD_CLASS(module, api::Shader);
    JS_ADD_CLASS(module, api::Graphics);
}

/**
 * Sets what the module works with.
 */
void setGraphicsContext(const GraphicsContext *graphicsContext) {
    context = *graphicsContext;
}

/**
 * Hands the replacements of pixels waiting to 'frame' (it owns their pixels
 * from now), in the order they were asked.
 */
void flushImageReplacements(Frame *frame) {
    for (int i = 0; i < pendingCount; i++) {
        PendingReplacement *pending = &pendingReplacements[i];
        addUploadCopy(frame, pending->image, pending->x, pending->y, pending->width, pending->height, pending->pixels);
    }

    pendingCount = 0;
}

/**
 * Registers the module.
 */
void registerGraphicsModule() {
    rt::registerNativeModule("qjsfx/graphics", &jsNewModule_graphics);
}

/**
 * A new drawing object.
 */
JSValue newGraphicsObject(JSContext *ctx) {
    js::Created<api::Graphics> created = js::create<api::Graphics>(ctx);
    mainGraphics = created.object;
    return created.value.dup();
}

/**
 * Sets the size and the display scale the drawing object shows.
 */
void setGraphicsSize(JSValueConst, int width, int height, float pixelRatio) {
    if (mainGraphics != nullptr) {
        mainGraphics->width = width;
        mainGraphics->height = height;
        mainGraphics->devicePixelRatio = pixelRatio;
    }
}

/**
 * Sets 'frameNumber' of the drawing object.
 */
void setGraphicsFrameNumber(uint64_t number) {
    if (mainGraphics != nullptr) {
        mainGraphics->frameNumber = (double)number;
    }
}
