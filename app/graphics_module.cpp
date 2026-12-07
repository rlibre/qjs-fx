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
#include "model.h"
#include "modules.h"
#include "png_image.h"

namespace {

// What the module works with (setGraphicsContext).
GraphicsContext context = {};

// The ambient part of g.light() when not given (as defaultScene()).
constexpr double DEFAULT_AMBIENT = 0.35;

} // namespace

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

// The JS classes, in their own namespace: their JS names (Image, Font,
// Model) are those of the C++ classes, which would clash with graphics/'s.
namespace api {

// An image of the program (JS class Image).
class Image {
    JS_CLASS(Image);

public:
    ::Image           *image = nullptr;  // owned until retired by the destructor

    JS_EXPORT(width) int width = 0;    // pixels
    JS_EXPORT(height) int height = 0;  // pixels

    /**
     * Retires the image: the render thread frees it once no frame can draw it.
     */
    ~Image() {
        if (image != nullptr) {
            retireImage(context.exchange, image);
        }
    }
};

// A font of the program at one size (JS class Font).
class Font {
    JS_CLASS(Font);

public:
    ::Font            *font = nullptr;   // owned
    js::Value          file;             // the bytes of the font file, read in place by FreeType: kept alive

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

// The drawing object given to draw(g) (JS class Graphics).
class Graphics {
    JS_CLASS(Graphics);

public:
    JS_EXPORT(width) int width = 0;    // the window this frame, pixels
    JS_EXPORT(height) int height = 0;
    JS_EXPORT(devicePixelRatio) double devicePixelRatio = 1;  // its display scale (1.5 at 150 %)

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
     * g.push(): saves the transform.
     */
    JS_EXPORT(push) void push() {
        if (!pushTransform(context.painter)) {
            return (void)js::fail<js::RangeError>("push: more than %d transforms saved", TRANSFORM_STACK);
        }
    }

    /**
     * g.pop(): restores the last transform saved.
     */
    JS_EXPORT(pop) void pop() {
        if (!popTransform(context.painter)) {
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
        const uint8_t *bytes = pixels.value().data();

        for (size_t i = 0; i < (size_t)width * (size_t)height; i++) {
            const uint8_t *rgba = bytes + i * 4;
            float alpha = (float)rgba[3] / 255.0f;
            image->pixels[i] = premultipliedColor(rgba[0] / 255.0f, rgba[1] / 255.0f, rgba[2] / 255.0f, alpha);
        }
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
 * 'size' pixels per em. FreeType reads the bytes in place: the Font keeps
 * them alive.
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

    // the font, then its JS object, which keeps the bytes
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
    created.object->file = file;
    created.object->lineHeight = font->lineHeight;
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

} // namespace

/**
 * The "qjsfx/graphics" module: newImage, newFont, and its classes.
 */
JS_MODULE(graphics, module) {
    JS_FUNCTION_AS(module, newImageFunction, "newImage");
    JS_FUNCTION_AS(module, newFontFunction, "newFont");
    JS_FUNCTION_AS(module, newModelFunction, "newModel");
    JS_FUNCTION_AS(module, newLinearGradientFunction, "newLinearGradient");
    JS_FUNCTION_AS(module, newRadialGradientFunction, "newRadialGradient");
    JS_FUNCTION_AS(module, newConicGradientFunction, "newConicGradient");
    JS_ADD_CLASS(module, api::Image);
    JS_ADD_CLASS(module, api::Gradient);
    JS_ADD_CLASS(module, api::Font);
    JS_ADD_CLASS(module, api::Model);
    JS_ADD_CLASS(module, api::Graphics);
}

/**
 * Sets what the module works with.
 */
void setGraphicsContext(const GraphicsContext *graphicsContext) {
    context = *graphicsContext;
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
