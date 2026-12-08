/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "shader.h"

#include <stdio.h>
#include <string.h>

#include <webgpu/wgpu.h>

#include "memory.h"

// The renderer's effect: the color as it is.
const char *const DEFAULT_EFFECT = R"(
fn effect(color: vec4f, uv: vec2f, pixel: vec2f) -> vec4f {
    return color;
}
)";

// The 2D drawing: positions in pixels turned into clip space by two uniforms
// (scale and offset), the texture sample multiplied by the vertex color (both
// premultiplied), then by how much of the pixel the shape covers (user,
// 2026-12-07: smooth edges without MSAA's steps). A shape's vertices carry
// where they are in its own frame (frame.h, Vertex2D); the size of a pixel in
// those units comes from the derivatives, so a transform (scale, rotation)
// changes nothing. A box: the overlap of the pixel with it along each of its
// axes (a 1-pixel box filter: exact for a line thinner than a pixel too);
// with rounded corners, its signed distance to the edge. A disc: its
// distance to the edge. Then the effect.
//
// It comes after the effect's code. Groups: 0 the uniforms (pixels ->
// clip space, the window's size), 1 the texture drawn and its sampler, 2 a
// program's shader's params and images (declared always, bound only for a
// program's shader: unused, the renderer's own effect needs no group 2).
// Vertices: Vertex2D (frame.h).
static const char *const TEMPLATE = R"(
struct QxUniforms {
    scale: vec2f,
    offset: vec2f,
    screen: vec2f,
};

@group(0) @binding(0) var<uniform> qxUniforms: QxUniforms;
@group(1) @binding(0) var qxColorTexture: texture_2d<f32>;
@group(1) @binding(1) var qxSampler: sampler;
@group(2) @binding(0) var<uniform> params: array<vec4f, 16>;
@group(2) @binding(1) var qxImage0: texture_2d<f32>;
@group(2) @binding(2) var qxImage1: texture_2d<f32>;
@group(2) @binding(3) var qxImage2: texture_2d<f32>;

// The window's size, pixels, for the effect (set by the fragment stage).
var<private> screen: vec2f;

// The image being drawn, and the program's images, read at 'uv' (0..1);
// level 0, allowed anywhere (textureSample needs uniform control flow).
fn texel(uv: vec2f) -> vec4f {
    return textureSampleLevel(qxColorTexture, qxSampler, uv, 0.0);
}

fn image0(uv: vec2f) -> vec4f {
    return textureSampleLevel(qxImage0, qxSampler, uv, 0.0);
}

fn image1(uv: vec2f) -> vec4f {
    return textureSampleLevel(qxImage1, qxSampler, uv, 0.0);
}

fn image2(uv: vec2f) -> vec4f {
    return textureSampleLevel(qxImage2, qxSampler, uv, 0.0);
}

const QX_SHAPE_BOX: f32 = 1.0;
const QX_SHAPE_DISC: f32 = 2.0;
const QX_SHAPE_ARC: f32 = 3.0;
const QX_SHAPE_GLYPH_SDF: f32 = 4.0;
const QX_SDF_SPREAD: f32 = 8.0;
const QX_PI: f32 = 3.14159265;
const QX_GRADIENT_LINEAR: f32 = 1.0;
const QX_GRADIENT_RADIAL: f32 = 2.0;
const QX_GRADIENT_CONIC: f32 = 3.0;
const QX_RAMP_WIDTH: f32 = 256.0;

struct QxVertexOut {
    @builtin(position) position: vec4f,
    @location(0) uv: vec2f,
    @location(1) color: vec4f,
    @location(2) shape: vec4f,
    @location(3) @interpolate(flat) kind: f32,
    @location(4) @interpolate(flat) radius: f32,
    @location(5) gradientPoint: vec2f,
    @location(6) @interpolate(flat) gradientKind: f32,
};

@vertex
fn qx_vertex(@location(0) position: vec2f, @location(1) uv: vec2f, @location(2) color: vec4f,
             @location(3) shape: vec4f, @location(4) kind: f32, @location(5) radius: f32,
             @location(6) gradientPoint: vec2f, @location(7) gradientKind: f32) -> QxVertexOut {
    var out: QxVertexOut;
    out.position = vec4f(position * qxUniforms.scale + qxUniforms.offset, 0.0, 1.0);
    out.uv = uv;
    out.color = color;
    out.shape = shape;
    out.kind = kind;
    out.radius = radius;
    out.gradientPoint = gradientPoint;
    out.gradientKind = gradientKind;
    return out;
}

// The texture coordinates of a pixel: its own, or, painted with a gradient,
// the point of the ramp at t (linear: along it; radial: its distance; conic:
// its angle over a turn), the centers of the ramp's end pixels at t = 0, 1.
fn qxColorPoint(input: QxVertexOut) -> vec2f {
    let point = input.gradientPoint;
    var t = point.x;
    if (input.gradientKind == QX_GRADIENT_RADIAL) {
        t = length(point);
    } else if (input.gradientKind == QX_GRADIENT_CONIC) {
        t = fract(atan2(point.y, point.x) / (2.0 * QX_PI));
    }

    let ramp = vec2f((clamp(t, 0.0, 1.0) * (QX_RAMP_WIDTH - 1.0) + 0.5) / QX_RAMP_WIDTH, 0.5);
    return select(input.uv, ramp, input.gradientKind >= QX_GRADIENT_LINEAR);
}

// The part of a pixel centered at 'p' (pixels) inside [-half, half].
fn qxOverlap(p: f32, half: f32) -> f32 {
    return clamp(min(p + 0.5, half) - max(p - 0.5, -half), 0.0, 1.0);
}

// The color of a pixel: the texture times the vertices' color, the edge of
// its shape smoothed.
fn qxBaseColor(input: QxVertexOut) -> vec4f {
    // the texture, and the size of a pixel in the shape's units along its
    // two axes, and in the pixels of an SDF page (derivatives: taken before
    // any branch)
    let sampled = textureSample(qxColorTexture, qxSampler, qxColorPoint(input));
    let color = sampled * input.color;
    let point = input.shape.xy;
    let unitX = length(vec2f(dpdx(point.x), dpdy(point.x)));
    let unitY = length(vec2f(dpdx(point.y), dpdy(point.y)));
    let pagePoint = input.uv * input.shape.z;
    let pageUnitX = length(vec2f(dpdx(pagePoint.x), dpdy(pagePoint.x)));
    let pageUnitY = length(vec2f(dpdx(pagePoint.y), dpdy(pagePoint.y)));

    // a glyph from its SDF: its distance to the outline (the red of its
    // one-channel page, 0.5 on it, more inside, QX_SDF_SPREAD SDF pixels at
    // the ends), in screen pixels
    if (input.kind == QX_SHAPE_GLYPH_SDF) {
        let distance = (sampled.r * 255.0 - 128.0) / 128.0 * QX_SDF_SPREAD;
        let unit = (pageUnitX + pageUnitY) * 0.5;
        return input.color * clamp(distance / unit + 0.5, 0.0, 1.0);
    }

    // a box with rounded corners: its signed distance to the edge, in pixels
    if (input.kind == QX_SHAPE_BOX && input.radius > 0.0) {
        let unit = (unitX + unitY) * 0.5;
        let inner = abs(point) - input.shape.zw + vec2f(input.radius);
        let outside = length(max(inner, vec2f(0.0))) + min(max(inner.x, inner.y), 0.0) - input.radius;
        return color * clamp(0.5 - outside / unit, 0.0, 1.0);
    }

    // a box: its overlap with the pixel along each axis
    if (input.kind == QX_SHAPE_BOX) {
        let coverX = qxOverlap(point.x / unitX, input.shape.z / unitX);
        let coverY = qxOverlap(point.y / unitY, input.shape.w / unitY);
        return color * (coverX * coverY);
    }

    // a disc: its distance to the edge, in pixels
    if (input.kind == QX_SHAPE_DISC) {
        let unit = (unitX + unitY) * 0.5;
        let inside = (input.shape.z - length(point)) / unit;
        return color * clamp(inside + 0.5, 0.0, 1.0);
    }

    // an arc, symmetric around the x axis (radius z, half width w, half
    // angle 'radius'): its signed distance to the edge, butt ends
    if (input.kind == QX_SHAPE_ARC) {
        let unit = (unitX + unitY) * 0.5;
        let middle = input.shape.z;
        let halfWidth = input.shape.w;
        let halfAngle = input.radius;

        // folded on the upper half; the band's distance (a whole ring)
        let folded = vec2f(point.x, abs(point.y));
        let band = abs(length(folded) - middle) - halfWidth;
        var distance = band;

        // an arc: the direction of its end; the side of it the point is on
        // (negative within the arc's angle)
        if (halfAngle < QX_PI) {
            let end = vec2f(cos(halfAngle), sin(halfAngle));
            let side = end.x * folded.y - end.y * folded.x;

            // within the angle: the band, cut by the end's line; beyond it:
            // the distance to the end, a segment across the band
            if (side <= 0.0) {
                distance = max(band, side);
            } else {
                let along = clamp(dot(folded, end), middle - halfWidth, middle + halfWidth);
                distance = length(folded - end * along);
            }
        }

        return color * clamp(0.5 - distance / unit, 0.0, 1.0);
    }

    // an image, a glyph: as they are
    return color;
}

// The uv of the effect: 0..1 across a shape (its box, or the square around
// its disc or its ring), else the texture's coordinates (an image).
fn qxEffectUv(input: QxVertexOut) -> vec2f {
    var half = input.shape.zw;
    if (input.kind == QX_SHAPE_DISC) {
        half = vec2f(input.shape.z);
    } else if (input.kind == QX_SHAPE_ARC) {
        half = vec2f(input.shape.z + input.shape.w);
    }

    let isShape = input.kind == QX_SHAPE_BOX || input.kind == QX_SHAPE_DISC || input.kind == QX_SHAPE_ARC;
    let shapeUv = input.shape.xy / (2.0 * max(half, vec2f(0.000001))) + 0.5;
    return select(input.uv, shapeUv, isShape);
}

@fragment
fn qx_fragment(input: QxVertexOut) -> @location(0) vec4f {
    screen = qxUniforms.screen;
    return effect(qxBaseColor(input), qxEffectUv(input), input.position.xy);
}
)";

/**
 * The WGSL of the 2D drawing with the effect's code first.
 */
char *shaderSource(const char *effectCode) {
    size_t effectLength = strlen(effectCode);
    size_t templateLength = strlen(TEMPLATE);
    char *source = (char *)memory::allocate(effectLength + templateLength + 1);
    memcpy(source, effectCode, effectLength);
    memcpy(source + effectLength, TEMPLATE, templateLength + 1);
    return source;
}

namespace {

// Where the compiler's own message starts in wgpu's (the module has no
// label: its name is '').
const char *const NAGA_WORDS = "Shader '' ";

// What the error scope around a compilation found.
struct CompileError {
    bool               failed;         // an error was caught
    char              *message;        // where its message goes; borrowed
    size_t             size;           // bytes of 'message'
};

/**
 * Callback of wgpuDevicePopErrorScope (wgpu-native calls it at once): the
 * error caught, if any, into the CompileError 'userdata1'.
 */
void onErrorScope(WGPUPopErrorScopeStatus status, WGPUErrorType type, WGPUStringView message, void *userdata1,
                  void *userdata2) {
    (void)status;
    (void)userdata2;
    CompileError *error = (CompileError *)userdata1;
    if (type == WGPUErrorType_NoError) {
        return;
    }

    // its text (a string view: its length given, or ended by 0), from
    // naga's own words when there are ("Shader '' parsing error: ..."): what
    // wgpu puts before them names its own function, not the program's line
    size_t length = message.length == WGPU_STRLEN ? strlen(message.data) : message.length;
    const char *start = message.data;
    const char *end = message.data + length;
    const char *naga = strstr(start, NAGA_WORDS);
    if (naga != nullptr && naga < end) {
        start = naga + strlen(NAGA_WORDS);
    }

    snprintf(error->message, error->size, "%.*s", (int)(end - start), start);
    error->failed = true;
}

} // namespace

/**
 * Compiles a shader of the program; the compiler's error caught by an error
 * scope around it. The scope is the device's (one for all threads): an
 * error of the render thread at that moment would be caught too; it has
 * none in normal use.
 */
Shader *newShader(WGPUDevice device, const char *code, char *error, size_t errorSize) {
    // the program's code with the renderer's
    char *source = shaderSource(code);
    WGPUShaderSourceWGSL wgsl = WGPU_SHADER_SOURCE_WGSL_INIT;
    wgsl.code = WGPUStringView{ source, WGPU_STRLEN };
    WGPUShaderModuleDescriptor descriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    descriptor.nextInChain = &wgsl.chain;

    // compiled within an error scope
    wgpuDevicePushErrorScope(device, WGPUErrorFilter_Validation);
    WGPUShaderModule module = wgpuDeviceCreateShaderModule(device, &descriptor);
    memory::release(source);

    CompileError caught = { false, error, errorSize };
    WGPUPopErrorScopeCallbackInfo callback = WGPU_POP_ERROR_SCOPE_CALLBACK_INFO_INIT;
    callback.mode = WGPUCallbackMode_AllowSpontaneous;
    callback.callback = onErrorScope;
    callback.userdata1 = &caught;
    wgpuDevicePopErrorScope(device, callback);

    // refused: no shader
    if (caught.failed) {
        wgpuShaderModuleRelease(module);
        return nullptr;
    }

    Shader *shader = (Shader *)memory::allocate(sizeof(Shader));
    memset(shader, 0, sizeof(*shader));
    shader->module = module;
    return shader;
}

/**
 * Releases the pipelines of a shader.
 */
void releaseShaderPipelines(Shader *shader) {
    for (int mode = 0; mode < BLEND_MODE_COUNT; mode++) {
        if (shader->pipelines[mode] != nullptr) {
            wgpuRenderPipelineRelease(shader->pipelines[mode]);
            shader->pipelines[mode] = nullptr;
        }
    }
}

/**
 * Releases a shader.
 */
void freeShader(Shader *shader) {
    releaseShaderPipelines(shader);
    wgpuShaderModuleRelease(shader->module);
    memory::release(shader);
}
