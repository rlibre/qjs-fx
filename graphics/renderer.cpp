/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "renderer.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include <webgpu/wgpu.h>

#include "bmp.h"
#include "memory.h"
#include "renderer3d.h"
#include "shader.h"
#include "system.h"

// The frames the GPU may hold between their drawing and their showing: 1,
// the least latency (user, 2026-12-07: with wgpu's default of 2, a list's
// hover lagged behind the mouse; --no-vsync felt "nettement mieux"). The
// CPU and the GPU then no longer work on two frames at once.
static const uint32_t MAX_FRAME_LATENCY = 1;


// Rows of a texture copied to a buffer must start on multiples of this.
static const uint32_t COPY_ROW_ALIGNMENT = 256;

// ### Helpers ##################################################################

/**
 * True when 'formats' (count of them) holds 'format'.
 */
static bool hasFormat(const WGPUTextureFormat *formats, size_t count, WGPUTextureFormat format) {
    for (size_t i = 0; i < count; i++) {
        if (formats[i] == format) {
            return true;
        }
    }

    return false;
}

/**
 * True when 'modes' (count of them) holds 'mode'.
 */
static bool hasPresentMode(const WGPUPresentMode *modes, size_t count, WGPUPresentMode mode) {
    for (size_t i = 0; i < count; i++) {
        if (modes[i] == mode) {
            return true;
        }
    }

    return false;
}

// ### Surface ##################################################################

/**
 * Chooses the surface's format (a non-sRGB one: colors are given as they look,
 * like LÖVE's), its present mode, and whether it can be copied (captures).
 */
static void chooseSurface(Renderer *renderer, RendererOptions options) {
    const Gpu *gpu = renderer->gpu;
    WGPUSurfaceCapabilities capabilities = WGPU_SURFACE_CAPABILITIES_INIT;
    wgpuSurfaceGetCapabilities(gpu->surface, gpu->adapter, &capabilities);

    // BGRA8 or RGBA8 without sRGB conversion, else what the surface prefers
    renderer->format = capabilities.formats[0];
    if (hasFormat(capabilities.formats, capabilities.formatCount, WGPUTextureFormat_BGRA8Unorm)) {
        renderer->format = WGPUTextureFormat_BGRA8Unorm;
    } else if (hasFormat(capabilities.formats, capabilities.formatCount, WGPUTextureFormat_RGBA8Unorm)) {
        renderer->format = WGPUTextureFormat_RGBA8Unorm;
    }

    // vsync: Fifo, always offered; else Immediate, else Mailbox
    const WGPUPresentMode *modes = capabilities.presentModes;
    size_t modeCount = capabilities.presentModeCount;
    renderer->presentMode = WGPUPresentMode_Fifo;

    if (!options.vsync) {
        if (hasPresentMode(modes, modeCount, WGPUPresentMode_Immediate)) {
            renderer->presentMode = WGPUPresentMode_Immediate;
        } else if (hasPresentMode(modes, modeCount, WGPUPresentMode_Mailbox)) {
            renderer->presentMode = WGPUPresentMode_Mailbox;
        }
    }

    renderer->canCapture = (capabilities.usages & WGPUTextureUsage_CopySrc) != 0;
    wgpuSurfaceCapabilitiesFreeMembers(capabilities);
}

/**
 * The multisampled texture drawn into, at the renderer's size, made again;
 * none with 1 sample or at a size of 0.
 */
static void makeMsaaTexture(Renderer *renderer) {
    // the former one released
    if (renderer->msaaView != nullptr) {
        wgpuTextureViewRelease(renderer->msaaView);
        wgpuTextureRelease(renderer->msaaTexture);
        renderer->msaaView = nullptr;
        renderer->msaaTexture = nullptr;
    }

    // a new one when multisampled and not minimized
    bool isMinimized = renderer->width <= 0 || renderer->height <= 0;
    if (renderer->samples <= 1 || isMinimized) {
        return;
    }

    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;
    descriptor.usage = WGPUTextureUsage_RenderAttachment;
    descriptor.size.width = (uint32_t)renderer->width;
    descriptor.size.height = (uint32_t)renderer->height;
    descriptor.size.depthOrArrayLayers = 1;
    descriptor.format = renderer->format;
    descriptor.sampleCount = (uint32_t)renderer->samples;
    renderer->msaaTexture = wgpuDeviceCreateTexture(renderer->gpu->device, &descriptor);
    renderer->msaaView = wgpuTextureCreateView(renderer->msaaTexture, nullptr);
}

/**
 * Configures the surface at the renderer's size, and remakes the multisampled
 * texture of that size. Nothing at a size of 0.
 */
static void configureSurface(Renderer *renderer) {
    const Gpu *gpu = renderer->gpu;

    // a texture taken ahead is of the former configuration: given back
    if (renderer->acquired != nullptr) {
        wgpuTextureRelease(renderer->acquired);
        renderer->acquired = nullptr;
    }

    bool isMinimized = renderer->width <= 0 || renderer->height <= 0;
    if (isMinimized) {
        return;
    }

    // the surface; copyable when it can be, for the captures
    WGPUSurfaceConfiguration configuration = WGPU_SURFACE_CONFIGURATION_INIT;
    configuration.device = gpu->device;
    configuration.format = renderer->format;
    configuration.usage = WGPUTextureUsage_RenderAttachment;
    if (renderer->canCapture) {
        configuration.usage |= WGPUTextureUsage_CopySrc;
    }

    configuration.width = (uint32_t)renderer->width;
    configuration.height = (uint32_t)renderer->height;
    configuration.presentMode = renderer->presentMode;

    // the frames held at most (wgpu-native's extension; its sType is of
    // another enumeration than WGPUSType, hence the cast)
    WGPUSurfaceConfigurationExtras extras = {};
    extras.chain.sType = (WGPUSType)WGPUSType_SurfaceConfigurationExtras;
    extras.desiredMaximumFrameLatency = MAX_FRAME_LATENCY;
    configuration.nextInChain = &extras.chain;
    wgpuSurfaceConfigure(gpu->surface, &configuration);

    // the multisampled texture drawn into, resolved to the surface's, and
    // the depth of the models
    makeMsaaTexture(renderer);
    makeDepthTexture(renderer);
}

/**
 * The present mode for vsync or not, the surface configured with it.
 */
void setRendererVsync(Renderer *renderer, bool vsync) {
    RendererOptions options = { vsync, renderer->samples };
    chooseSurface(renderer, options);
    configureSurface(renderer);
}

static void createPipelines(Renderer *renderer);
static void releasePipelines(Renderer *renderer);

/**
 * A new sample count: the pipeline (its count is fixed when made) and the
 * multisampled texture made again; nothing when it is the same.
 */
void setRendererSamples(Renderer *renderer, int samples) {
    int count = samples > 1 ? 4 : 1;
    if (count == renderer->samples) {
        return;
    }

    // the pipelines of the new count (the frames submitted keep the former)
    renderer->samples = count;
    releasePipelines(renderer);
    createPipelines(renderer);
    remakePipeline3d(renderer);

    // the textures drawn into
    makeMsaaTexture(renderer);
    makeDepthTexture(renderer);
}

/**
 * The surface at a new size.
 */
void resizeRenderer(Renderer *renderer, int width, int height) {
    renderer->width = width;
    renderer->height = height;
    configureSurface(renderer);
}

// ### Pipeline #################################################################

/**
 * The bind group layouts: group 0 the uniforms (both stages), group 1 a
 * texture and its sampler (fragment stage), group 2 the params and the
 * images of a program's shader (fragment stage); the pipeline layout of a
 * program's shader (the three groups).
 */
static void createLayouts(Renderer *renderer) {
    WGPUDevice device = renderer->gpu->device;

    // group 0: one uniform buffer (the fragments read the window's size)
    WGPUBindGroupLayoutEntry uniformEntry = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    uniformEntry.binding = 0;
    uniformEntry.visibility = WGPUShaderStage_Vertex | WGPUShaderStage_Fragment;
    uniformEntry.buffer.type = WGPUBufferBindingType_Uniform;

    WGPUBindGroupLayoutDescriptor uniformDescriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    uniformDescriptor.entryCount = 1;
    uniformDescriptor.entries = &uniformEntry;
    renderer->uniformLayout = wgpuDeviceCreateBindGroupLayout(device, &uniformDescriptor);

    // group 1: a 2D float texture and a filtering sampler
    WGPUBindGroupLayoutEntry textureEntries[2] = { WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT,
                                                   WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT };
    textureEntries[0].binding = 0;
    textureEntries[0].visibility = WGPUShaderStage_Fragment;
    textureEntries[0].texture.sampleType = WGPUTextureSampleType_Float;
    textureEntries[0].texture.viewDimension = WGPUTextureViewDimension_2D;
    textureEntries[1].binding = 1;
    textureEntries[1].visibility = WGPUShaderStage_Fragment;
    textureEntries[1].sampler.type = WGPUSamplerBindingType_Filtering;

    WGPUBindGroupLayoutDescriptor textureDescriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    textureDescriptor.entryCount = 2;
    textureDescriptor.entries = textureEntries;
    renderer->textureLayout = wgpuDeviceCreateBindGroupLayout(device, &textureDescriptor);

    // group 2: a block of params (its offset given at each draw), then the
    // images
    WGPUBindGroupLayoutEntry shaderEntries[1 + SHADER_IMAGE_SLOTS];
    shaderEntries[0] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    shaderEntries[0].binding = 0;
    shaderEntries[0].visibility = WGPUShaderStage_Fragment;
    shaderEntries[0].buffer.type = WGPUBufferBindingType_Uniform;
    shaderEntries[0].buffer.hasDynamicOffset = true;
    shaderEntries[0].buffer.minBindingSize = SHADER_PARAMS_BYTES;

    for (int i = 1; i <= SHADER_IMAGE_SLOTS; i++) {
        shaderEntries[i] = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
        shaderEntries[i].binding = (uint32_t)i;
        shaderEntries[i].visibility = WGPUShaderStage_Fragment;
        shaderEntries[i].texture.sampleType = WGPUTextureSampleType_Float;
        shaderEntries[i].texture.viewDimension = WGPUTextureViewDimension_2D;
    }

    WGPUBindGroupLayoutDescriptor shaderDescriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    shaderDescriptor.entryCount = 1 + SHADER_IMAGE_SLOTS;
    shaderDescriptor.entries = shaderEntries;
    renderer->shaderLayout = wgpuDeviceCreateBindGroupLayout(device, &shaderDescriptor);

    // the pipeline layout of a program's shader
    WGPUBindGroupLayout groups[3] = { renderer->uniformLayout, renderer->textureLayout, renderer->shaderLayout };
    WGPUPipelineLayoutDescriptor layoutDescriptor = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    layoutDescriptor.bindGroupLayoutCount = 3;
    layoutDescriptor.bindGroupLayouts = groups;
    renderer->shaderPipelineLayout = wgpuDeviceCreatePipelineLayout(device, &layoutDescriptor);
}

/**
 * How a blend mode mixes a premultiplied color with what is under it. The
 * alpha of the surface is mixed "over" in every mode.
 */
static WGPUBlendState blendStateOf(BlendMode mode) {
    // "over": source + destination * (1 - source alpha)
    WGPUBlendComponent over;
    over.operation = WGPUBlendOperation_Add;
    over.srcFactor = WGPUBlendFactor_One;
    over.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;

    WGPUBlendState blend;
    blend.color = over;
    blend.alpha = over;

    switch (mode) {
        case BlendMode::Alpha: {
            break;
        }
        case BlendMode::Add: {
            // light: source + destination
            blend.color.dstFactor = WGPUBlendFactor_One;
            break;
        }
        case BlendMode::Multiply: {
            // a tinted glass: source * destination + destination * (1 -
            // source alpha), so that a transparent source leaves it as it is
            blend.color.srcFactor = WGPUBlendFactor_Dst;
            break;
        }
    }

    return blend;
}

/**
 * A 2D render pipeline: the vertices of the shader module 'module' and its
 * fragments (Vertex2D, triangle lists, the renderer's sample count), the
 * bind groups of 'layout', blended in 'mode'.
 */
static WGPURenderPipeline createPipeline2D(Renderer *renderer, WGPUShaderModule module, WGPUPipelineLayout layout,
                                           BlendMode mode) {
    // the vertices: position, texture coordinates, color, the point in its
    // shape with the shape's sizes, the kind of shape, its corners, the point
    // in its gradient and the kind of gradient (Vertex2D)
    WGPUVertexAttribute attributes[8] = { WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT,
                                          WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT,
                                          WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT,
                                          WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT };
    attributes[0].format = WGPUVertexFormat_Float32x2;
    attributes[0].offset = 0;
    attributes[0].shaderLocation = 0;
    attributes[1].format = WGPUVertexFormat_Float32x2;
    attributes[1].offset = 8;
    attributes[1].shaderLocation = 1;
    attributes[2].format = WGPUVertexFormat_Unorm8x4;
    attributes[2].offset = 16;
    attributes[2].shaderLocation = 2;
    attributes[3].format = WGPUVertexFormat_Float32x4;
    attributes[3].offset = 20;
    attributes[3].shaderLocation = 3;
    attributes[4].format = WGPUVertexFormat_Float32;
    attributes[4].offset = 36;
    attributes[4].shaderLocation = 4;
    attributes[5].format = WGPUVertexFormat_Float32;
    attributes[5].offset = 40;
    attributes[5].shaderLocation = 5;
    attributes[6].format = WGPUVertexFormat_Float32x2;
    attributes[6].offset = 44;
    attributes[6].shaderLocation = 6;
    attributes[7].format = WGPUVertexFormat_Float32;
    attributes[7].offset = 52;
    attributes[7].shaderLocation = 7;

    WGPUVertexBufferLayout vertexLayout = WGPU_VERTEX_BUFFER_LAYOUT_INIT;
    vertexLayout.stepMode = WGPUVertexStepMode_Vertex;
    vertexLayout.arrayStride = sizeof(Vertex2D);
    vertexLayout.attributeCount = 8;
    vertexLayout.attributes = attributes;

    // the target, blended in the mode
    WGPUBlendState blend = blendStateOf(mode);
    WGPUColorTargetState target = WGPU_COLOR_TARGET_STATE_INIT;
    target.format = renderer->format;
    target.blend = &blend;

    WGPUFragmentState fragment = WGPU_FRAGMENT_STATE_INIT;
    fragment.module = module;
    fragment.entryPoint = viewOf("qx_fragment");
    fragment.targetCount = 1;
    fragment.targets = &target;

    // the pipeline
    WGPURenderPipelineDescriptor descriptor = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    descriptor.layout = layout;
    descriptor.vertex.module = module;
    descriptor.vertex.entryPoint = viewOf("qx_vertex");
    descriptor.vertex.bufferCount = 1;
    descriptor.vertex.buffers = &vertexLayout;
    descriptor.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    descriptor.multisample.count = (uint32_t)renderer->samples;
    descriptor.fragment = &fragment;
    return wgpuDeviceCreateRenderPipeline(renderer->gpu->device, &descriptor);
}

/**
 * The renderer's own render pipelines, one per blend mode (its shader with
 * the effect that changes nothing, groups 0 and 1); a new generation (the
 * program's shaders make theirs again).
 */
static void createPipelines(Renderer *renderer) {
    WGPUDevice device = renderer->gpu->device;

    // the shader module
    char *code = shaderSource(DEFAULT_EFFECT);
    WGPUShaderSourceWGSL source = WGPU_SHADER_SOURCE_WGSL_INIT;
    source.code = viewOf(code);
    WGPUShaderModuleDescriptor moduleDescriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    moduleDescriptor.nextInChain = &source.chain;
    WGPUShaderModule module = wgpuDeviceCreateShaderModule(device, &moduleDescriptor);
    memory::release(code);

    // the layout: the two groups
    WGPUBindGroupLayout groups[2] = { renderer->uniformLayout, renderer->textureLayout };
    WGPUPipelineLayoutDescriptor layoutDescriptor = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    layoutDescriptor.bindGroupLayoutCount = 2;
    layoutDescriptor.bindGroupLayouts = groups;
    WGPUPipelineLayout layout = wgpuDeviceCreatePipelineLayout(device, &layoutDescriptor);

    // one pipeline per blend mode
    for (int mode = 0; mode < BLEND_MODE_COUNT; mode++) {
        renderer->pipelines[mode] = createPipeline2D(renderer, module, layout, (BlendMode)mode);
    }

    renderer->pipelineGeneration++;

    // the pipelines keep what they need
    wgpuPipelineLayoutRelease(layout);
    wgpuShaderModuleRelease(module);
}

/**
 * The pipeline of a program's shader for blend mode 'mode', made the first
 * time a frame needs it (again after a new generation: another sample
 * count).
 */
static WGPURenderPipeline shaderPipeline(Renderer *renderer, Shader *shader, BlendMode mode) {
    // made for an older generation: made again
    if (shader->generation != renderer->pipelineGeneration) {
        releaseShaderPipelines(shader);
        shader->generation = renderer->pipelineGeneration;
    }

    int index = (int)mode;
    if (shader->pipelines[index] == nullptr) {
        shader->pipelines[index] = createPipeline2D(renderer, shader->module, renderer->shaderPipelineLayout, mode);
    }

    return shader->pipelines[index];
}

/**
 * True once the pipelines are made.
 */
bool isRendererStarted(const Renderer *renderer) {
    return renderer->pipelines[(int)BlendMode::Alpha] != nullptr;
}

/**
 * Releases the render pipelines.
 */
static void releasePipelines(Renderer *renderer) {
    for (int mode = 0; mode < BLEND_MODE_COUNT; mode++) {
        wgpuRenderPipelineRelease(renderer->pipelines[mode]);
        renderer->pipelines[mode] = nullptr;
    }
}

/**
 * The uniform buffer and its bind group, the sampler.
 */
static void createUniformsAndSampler(Renderer *renderer) {
    const Gpu *gpu = renderer->gpu;

    // three vec2f: scale, offset, the window's size (32 bytes: the size of a
    // uniform struct is a multiple of its alignment, 8)
    renderer->uniformBuffer = createBuffer(gpu, WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst, 32);

    WGPUBindGroupEntry entry = WGPU_BIND_GROUP_ENTRY_INIT;
    entry.binding = 0;
    entry.buffer = renderer->uniformBuffer;
    entry.size = 32;

    WGPUBindGroupDescriptor descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    descriptor.layout = renderer->uniformLayout;
    descriptor.entryCount = 1;
    descriptor.entries = &entry;
    renderer->uniformGroup = wgpuDeviceCreateBindGroup(gpu->device, &descriptor);

    // linear filtering, clamped at the edges
    WGPUSamplerDescriptor samplerDescriptor = WGPU_SAMPLER_DESCRIPTOR_INIT;
    samplerDescriptor.magFilter = WGPUFilterMode_Linear;
    samplerDescriptor.minFilter = WGPUFilterMode_Linear;
    renderer->sampler = wgpuDeviceCreateSampler(gpu->device, &samplerDescriptor);
}

// ### Textures of the images ###################################################

/**
 * Makes the texture of 'image' from all its pixels, its view and its bind
 * group (group 1: texture + sampler).
 */
/**
 * The bytes of a pixel of 'image': 4 (RGBA), 1 (one channel).
 */
static int bytesPerPixel(const Image *image) {
    return image->channel != nullptr ? 1 : 4;
}

/**
 * The first byte of the pixels of 'image', whatever its format.
 */
static const uint8_t *pixelBytes(const Image *image) {
    return image->channel != nullptr ? image->channel : (const uint8_t *)image->pixels;
}

static void makeImageTexture(Renderer *renderer, Image *image) {
    const Gpu *gpu = renderer->gpu;

    // the texture, sampled and written to: RGBA, or one channel
    bool isChannel = image->channel != nullptr;
    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;
    descriptor.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst;
    descriptor.size.width = (uint32_t)image->width;
    descriptor.size.height = (uint32_t)image->height;
    descriptor.size.depthOrArrayLayers = 1;
    descriptor.format = isChannel ? WGPUTextureFormat_R8Unorm : WGPUTextureFormat_RGBA8Unorm;
    image->gpu.texture = wgpuDeviceCreateTexture(gpu->device, &descriptor);

    // all its pixels
    WGPUTexelCopyTextureInfo destination = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    destination.texture = image->gpu.texture;

    int pixelSize = bytesPerPixel(image);
    WGPUTexelCopyBufferLayout layout = WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
    layout.bytesPerRow = (uint32_t)(image->width * pixelSize);
    layout.rowsPerImage = (uint32_t)image->height;

    size_t size = (size_t)image->width * (size_t)image->height * (size_t)pixelSize;
    wgpuQueueWriteTexture(gpu->queue, &destination, pixelBytes(image), size, &layout, &descriptor.size);

    // its view and its bind group
    image->gpu.view = wgpuTextureCreateView(image->gpu.texture, nullptr);

    WGPUBindGroupEntry entries[2] = { WGPU_BIND_GROUP_ENTRY_INIT, WGPU_BIND_GROUP_ENTRY_INIT };
    entries[0].binding = 0;
    entries[0].textureView = image->gpu.view;
    entries[1].binding = 1;
    entries[1].sampler = renderer->sampler;

    WGPUBindGroupDescriptor groupDescriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    groupDescriptor.layout = renderer->textureLayout;
    groupDescriptor.entryCount = 2;
    groupDescriptor.entries = entries;
    image->gpu.bindGroup = wgpuDeviceCreateBindGroup(gpu->device, &groupDescriptor);
}

/**
 * Copies the rectangle (x, y, width, height) of the texture of 'image' from
 * the bytes at 'first': its first pixel, its rows 'rowBytes' apart.
 */
static void writeTextureRectangle(Renderer *renderer, Image *image, int x, int y, int width, int height,
                                  const uint8_t *first, uint32_t rowBytes) {
    WGPUTexelCopyTextureInfo destination = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    destination.texture = image->gpu.texture;
    destination.origin.x = (uint32_t)x;
    destination.origin.y = (uint32_t)y;

    // the rows; the last one needs only its own width
    int pixelSize = bytesPerPixel(image);
    size_t size = (size_t)(height - 1) * rowBytes + (size_t)(width * pixelSize);

    WGPUTexelCopyBufferLayout layout = WGPU_TEXEL_COPY_BUFFER_LAYOUT_INIT;
    layout.bytesPerRow = rowBytes;
    layout.rowsPerImage = (uint32_t)height;

    WGPUExtent3D extent = { (uint32_t)width, (uint32_t)height, 1 };
    wgpuQueueWriteTexture(renderer->gpu->queue, &destination, first, size, &layout, &extent);
}

/**
 * Copies a changed rectangle of an image to its texture: from the copy the
 * upload owns (its rows one after the other), else from the image's pixels
 * in place ('image->width' pixels apart).
 */
static void uploadImageRectangle(Renderer *renderer, const ImageUpload *upload) {
    Image *image = upload->image;
    int pixelSize = bytesPerPixel(image);

    // a copy of its own (RGBA): its rows are the rectangle's width apart
    if (upload->copy != nullptr) {
        const uint8_t *first = (const uint8_t *)upload->copy;
        uint32_t rowBytes = (uint32_t)(upload->width * pixelSize);
        writeTextureRectangle(renderer, image, upload->x, upload->y, upload->width, upload->height, first, rowBytes);
        return;
    }

    // in place: from the rectangle's first pixel in the image
    size_t firstPixel = (size_t)upload->y * (size_t)image->width + (size_t)upload->x;
    const uint8_t *first = pixelBytes(image) + firstPixel * (size_t)pixelSize;
    uint32_t rowBytes = (uint32_t)(image->width * pixelSize);
    writeTextureRectangle(renderer, image, upload->x, upload->y, upload->width, upload->height, first, rowBytes);
}

/**
 * Releases the texture of an image.
 */
void releaseImageTexture(ImageTexture *texture) {
    if (texture->bindGroup != nullptr) {
        wgpuBindGroupRelease(texture->bindGroup);
    }

    if (texture->view != nullptr) {
        wgpuTextureViewRelease(texture->view);
    }

    if (texture->texture != nullptr) {
        wgpuTextureRelease(texture->texture);
    }

    memset(texture, 0, sizeof(*texture));
}

/**
 * Prepares the images of 'frame': the rectangles that changed copied to the
 * textures, then the missing textures made (from all their pixels). A change
 * read in place (a page of glyphs) is in the image's pixels already: an
 * image without a texture gets it with them. A change of its own (a
 * replacement of pixels, not written in the image's pixels) needs the
 * texture now: it is made, from the image's first pixels, then the change
 * is copied over them.
 */
static void prepareImages(Renderer *renderer, const Frame *frame) {
    // the changes, in the order they were made
    for (int i = 0; i < frame->uploadCount; i++) {
        const ImageUpload *upload = &frame->uploads[i];
        bool hasTexture = upload->image->gpu.texture != nullptr;
        bool carriesCopy = upload->copy != nullptr;
        if (!hasTexture && carriesCopy) {
            makeImageTexture(renderer, upload->image);
            hasTexture = true;
        }

        if (hasTexture) {
            uploadImageRectangle(renderer, upload);
        }
    }

    // the white pixel's (the image of untextured shapes, and of a shader's
    // images not given), then the textures the batches need, and their
    // shaders' images
    if (renderer->white->gpu.texture == nullptr) {
        makeImageTexture(renderer, renderer->white);
    }

    for (int i = 0; i < frame->batchCount; i++) {
        const Batch2D *batch = &frame->batches[i];
        Image *image = batch->image != nullptr ? batch->image : renderer->white;
        if (image->gpu.texture == nullptr) {
            makeImageTexture(renderer, image);
        }

        for (int slot = 0; slot < SHADER_IMAGE_SLOTS; slot++) {
            Image *shaderImage = batch->shader.images[slot];
            bool needsTexture = shaderImage != nullptr && shaderImage->gpu.texture == nullptr;
            if (needsTexture) {
                makeImageTexture(renderer, shaderImage);
            }
        }
    }
}

// ### Start and stop ###########################################################

/**
 * Makes everything and configures the surface.
 */
bool startRenderer(const Gpu *gpu, RendererOptions options, int width, int height, Renderer *renderer) {
    memset(renderer, 0, sizeof(*renderer));
    renderer->gpu = gpu;
    renderer->samples = options.samples > 1 ? 4 : 1;
    renderer->width = width;
    renderer->height = height;

    // the surface first: the pipeline needs its format
    chooseSurface(renderer, options);
    configureSurface(renderer);

    // the pipeline and what it binds
    createLayouts(renderer);
    createPipelines(renderer);
    createUniformsAndSampler(renderer);
    start3d(renderer);

    // the white pixel of untextured shapes (its texture made at first use)
    renderer->white = newImage(1, 1);
    renderer->white->pixels[0] = 0xffffffff;

    const char *modeName = renderer->presentMode == WGPUPresentMode_Fifo ? "Fifo (vsync)" : "Immediate/Mailbox";
    printf("surface format %d, present %s, %d sample(s)\n", (int)renderer->format, modeName, renderer->samples);
    return isRendererStarted(renderer);
}

/**
 * Releases everything.
 */
void stopRenderer(Renderer *renderer) {
    if (renderer->acquired != nullptr) {
        wgpuTextureRelease(renderer->acquired);
        renderer->acquired = nullptr;
    }

    releaseImageTexture(&renderer->white->gpu);
    freeImage(renderer->white);

    if (renderer->vertexBuffer != nullptr) {
        wgpuBufferRelease(renderer->vertexBuffer);
    }

    if (renderer->indexBuffer != nullptr) {
        wgpuBufferRelease(renderer->indexBuffer);
    }

    if (renderer->msaaView != nullptr) {
        wgpuTextureViewRelease(renderer->msaaView);
        wgpuTextureRelease(renderer->msaaTexture);
    }

    stop3d(renderer);
    wgpuSamplerRelease(renderer->sampler);
    wgpuBindGroupRelease(renderer->uniformGroup);
    wgpuBufferRelease(renderer->uniformBuffer);
    releasePipelines(renderer);
    if (renderer->paramsBuffer != nullptr) {
        wgpuBufferRelease(renderer->paramsBuffer);
    }

    wgpuPipelineLayoutRelease(renderer->shaderPipelineLayout);
    wgpuBindGroupLayoutRelease(renderer->shaderLayout);
    wgpuBindGroupLayoutRelease(renderer->textureLayout);
    wgpuBindGroupLayoutRelease(renderer->uniformLayout);
}

// ### Drawing a frame ##########################################################

/**
 * Binds group 2 of a program's shader in 'pass': its block of params (an
 * offset in paramsBuffer) and its images (white when not given). The bind
 * group is made for the draw and let go at once (the pass keeps it).
 */
static void bindShaderInputs(Renderer *renderer, WGPURenderPassEncoder pass, const ShaderUse *use) {
    // the params, then the images' views
    WGPUBindGroupEntry entries[1 + SHADER_IMAGE_SLOTS];
    entries[0] = WGPU_BIND_GROUP_ENTRY_INIT;
    entries[0].binding = 0;
    entries[0].buffer = renderer->paramsBuffer;
    entries[0].size = SHADER_PARAMS_BYTES;

    for (int slot = 0; slot < SHADER_IMAGE_SLOTS; slot++) {
        const Image *image = use->images[slot] != nullptr ? use->images[slot] : renderer->white;
        entries[1 + slot] = WGPU_BIND_GROUP_ENTRY_INIT;
        entries[1 + slot].binding = (uint32_t)(1 + slot);
        entries[1 + slot].textureView = image->gpu.view;
    }

    WGPUBindGroupDescriptor descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    descriptor.layout = renderer->shaderLayout;
    descriptor.entryCount = 1 + SHADER_IMAGE_SLOTS;
    descriptor.entries = entries;
    WGPUBindGroup group = wgpuDeviceCreateBindGroup(renderer->gpu->device, &descriptor);

    // set at the offset of its block
    uint32_t offset = (uint32_t)use->params * SHADER_PARAMS_BYTES;
    wgpuRenderPassEncoderSetBindGroup(pass, 2, group, 1, &offset);
    wgpuBindGroupRelease(group);
}

/**
 * Makes the GPU buffers hold the frame's vertices and indices (room doubled
 * until enough).
 */
static void growGpuBuffers(Renderer *renderer, const Frame *frame) {
    const Gpu *gpu = renderer->gpu;

    if (frame->vertexCount > renderer->vertexBufferRoom) {
        if (renderer->vertexBuffer != nullptr) {
            wgpuBufferRelease(renderer->vertexBuffer);
        }

        renderer->vertexBufferRoom = renderer->vertexBufferRoom == 0 ? 4096 : renderer->vertexBufferRoom;
        while (renderer->vertexBufferRoom < frame->vertexCount) {
            renderer->vertexBufferRoom *= 2;
        }

        uint64_t size = (uint64_t)renderer->vertexBufferRoom * sizeof(Vertex2D);
        renderer->vertexBuffer = createBuffer(gpu, WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst, size);
    }

    if (frame->indexCount > renderer->indexBufferRoom) {
        if (renderer->indexBuffer != nullptr) {
            wgpuBufferRelease(renderer->indexBuffer);
        }

        renderer->indexBufferRoom = renderer->indexBufferRoom == 0 ? 6144 : renderer->indexBufferRoom;
        while (renderer->indexBufferRoom < frame->indexCount) {
            renderer->indexBufferRoom *= 2;
        }

        uint64_t size = (uint64_t)renderer->indexBufferRoom * sizeof(uint32_t);
        renderer->indexBuffer = createBuffer(gpu, WGPUBufferUsage_Index | WGPUBufferUsage_CopyDst, size);
    }

    // the params of the shaders: at least one block (bound even unused)
    uint32_t paramsNeeded = frame->paramsCount > 0 ? (uint32_t)frame->paramsCount : 1;
    if (paramsNeeded > renderer->paramsRoom) {
        if (renderer->paramsBuffer != nullptr) {
            wgpuBufferRelease(renderer->paramsBuffer);
        }

        renderer->paramsRoom = renderer->paramsRoom == 0 ? 16 : renderer->paramsRoom;
        while (renderer->paramsRoom < paramsNeeded) {
            renderer->paramsRoom *= 2;
        }

        uint64_t size = (uint64_t)renderer->paramsRoom * SHADER_PARAMS_BYTES;
        renderer->paramsBuffer = createBuffer(gpu, WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst, size);
    }
}

/**
 * Answer of wgpuBufferMapAsync: 1 mapped, -1 failed, into the int of 'userdata1'.
 */
static void onMapped(WGPUMapAsyncStatus status, WGPUStringView message, void *userdata1, void *userdata2) {
    (void)message;
    (void)userdata2;
    *(int *)userdata1 = status == WGPUMapAsyncStatus_Success ? 1 : -1;
}

/**
 * Copies 'texture' (the surface's, just drawn) to a buffer, waits for it, and
 * writes it to 'path'.
 */
static void capture(Renderer *renderer, WGPUTexture texture, const char *path) {
    const Gpu *gpu = renderer->gpu;

    // a buffer whose rows start on COPY_ROW_ALIGNMENT bytes
    uint32_t stride = ((uint32_t)renderer->width * 4 + COPY_ROW_ALIGNMENT - 1) / COPY_ROW_ALIGNMENT * COPY_ROW_ALIGNMENT;
    uint64_t size = (uint64_t)stride * (uint32_t)renderer->height;
    WGPUBuffer buffer = createBuffer(gpu, WGPUBufferUsage_MapRead | WGPUBufferUsage_CopyDst, size);

    // the copy
    WGPUTexelCopyTextureInfo source = WGPU_TEXEL_COPY_TEXTURE_INFO_INIT;
    source.texture = texture;

    WGPUTexelCopyBufferInfo destination = WGPU_TEXEL_COPY_BUFFER_INFO_INIT;
    destination.buffer = buffer;
    destination.layout.bytesPerRow = stride;
    destination.layout.rowsPerImage = (uint32_t)renderer->height;

    WGPUExtent3D extent = { (uint32_t)renderer->width, (uint32_t)renderer->height, 1 };
    WGPUCommandEncoder encoder = wgpuDeviceCreateCommandEncoder(gpu->device, nullptr);
    wgpuCommandEncoderCopyTextureToBuffer(encoder, &source, &destination, &extent);
    WGPUCommandBuffer commands = wgpuCommandEncoderFinish(encoder, nullptr);
    wgpuQueueSubmit(gpu->queue, 1, &commands);
    wgpuCommandBufferRelease(commands);
    wgpuCommandEncoderRelease(encoder);

    // map it, waiting for the GPU
    int mapped = 0;
    WGPUBufferMapCallbackInfo callback = WGPU_BUFFER_MAP_CALLBACK_INFO_INIT;
    callback.mode = WGPUCallbackMode_AllowProcessEvents;
    callback.callback = onMapped;
    callback.userdata1 = &mapped;
    wgpuBufferMapAsync(buffer, WGPUMapMode_Read, 0, size, callback);

    while (mapped == 0) {
        wgpuDevicePoll(gpu->device, true, nullptr);
        wgpuInstanceProcessEvents(gpu->instance);
    }

    // the file
    if (mapped > 0) {
        const uint8_t *pixels = (const uint8_t *)wgpuBufferGetConstMappedRange(buffer, 0, size);
        bool isRgba = renderer->format == WGPUTextureFormat_RGBA8Unorm;
        writeBmp(path, pixels, renderer->width, renderer->height, stride, isRgba);
        wgpuBufferUnmap(buffer);
    }

    wgpuBufferRelease(buffer);
}

/**
 * The scissor of the pass for a batch's clip, within the surface (the whole
 * surface without clip). False when nothing of the clip is on the surface.
 */
static bool setScissor(const Renderer *renderer, WGPURenderPassEncoder pass, const ClipRect *clip) {
    // the whole surface, or the clip cut by it
    int left = 0;
    int top = 0;
    int right = renderer->width;
    int bottom = renderer->height;
    if (clip->on) {
        left = clip->x > 0 ? clip->x : 0;
        top = clip->y > 0 ? clip->y : 0;
        right = clip->x + clip->width < right ? clip->x + clip->width : right;
        bottom = clip->y + clip->height < bottom ? clip->y + clip->height : bottom;
    }

    if (right <= left || bottom <= top) {
        return false;
    }

    wgpuRenderPassEncoderSetScissorRect(pass, (uint32_t)left, (uint32_t)top, (uint32_t)(right - left),
                                        (uint32_t)(bottom - top));
    return true;
}

/**
 * The surface's texture taken ahead (it waits for the screen with vsync).
 */
bool acquireSurface(Renderer *renderer) {
    if (renderer->acquired != nullptr) {
        return true;
    }

    // the texture of the next frame; an outdated or lost surface is
    // configured again
    WGPUSurfaceTexture surfaceTexture = WGPU_SURFACE_TEXTURE_INIT;
    wgpuSurfaceGetCurrentTexture(renderer->gpu->surface, &surfaceTexture);

    bool isUsable = surfaceTexture.status == WGPUSurfaceGetCurrentTextureStatus_SuccessOptimal
                    || surfaceTexture.status == WGPUSurfaceGetCurrentTextureStatus_SuccessSuboptimal;
    if (!isUsable) {
        if (surfaceTexture.texture != nullptr) {
            wgpuTextureRelease(surfaceTexture.texture);
        }

        configureSurface(renderer);
        return false;
    }

    renderer->acquired = surfaceTexture.texture;
    return true;
}

/**
 * Milliseconds from 'from' to 'to' (sys::monotonicNs).
 */
static double millisecondsBetween(uint64_t from, uint64_t to) {
    return (double)(to - from) / 1e6;
}

/**
 * Draws and shows a frame, the times of its parts into *times (when given).
 */
bool drawFrame(Renderer *renderer, const Frame *frame, const char *capturePath, DrawTimes *times) {
    const Gpu *gpu = renderer->gpu;

    // the times of its parts: 0 each until measured (nowhere to put them:
    // measured all the same, into a local)
    DrawTimes local = {};
    DrawTimes *measured = times != nullptr ? times : &local;
    *measured = DrawTimes{};
    uint64_t begin = sys::monotonicNs();

    // the texture of this frame: taken ahead, else now
    if (!acquireSurface(renderer)) {
        return false;
    }

    uint64_t acquired = sys::monotonicNs();
    measured->acquireMs = millisecondsBetween(begin, acquired);

    WGPUSurfaceTexture surfaceTexture = WGPU_SURFACE_TEXTURE_INIT;
    surfaceTexture.texture = renderer->acquired;
    renderer->acquired = nullptr;

    // the images' textures up to date, the models' buffers and uniforms
    prepareImages(renderer, frame);
    bool hasModels = frame->modelCount > 0 && renderer->depthView != nullptr;
    if (hasModels) {
        prepareModels(renderer, frame);
    }

    // pixels -> clip space: x * 2 / width - 1, 1 - y * 2 / height; the
    // window's size (the effect's 'screen')
    float width = (float)renderer->width;
    float height = (float)renderer->height;
    float uniforms[8] = { 2.0f / width, -2.0f / height, -1.0f, 1.0f, width, height, 0.0f, 0.0f };
    wgpuQueueWriteBuffer(gpu->queue, renderer->uniformBuffer, 0, uniforms, sizeof(uniforms));

    // the vertices and indices of the frame, in one write each; the params
    // of its shaders
    growGpuBuffers(renderer, frame);
    if (frame->vertexCount > 0) {
        wgpuQueueWriteBuffer(gpu->queue, renderer->vertexBuffer, 0, frame->vertices,
                             frame->vertexCount * sizeof(Vertex2D));
        wgpuQueueWriteBuffer(gpu->queue, renderer->indexBuffer, 0, frame->indices,
                             frame->indexCount * sizeof(uint32_t));
    }

    if (frame->paramsCount > 0) {
        wgpuQueueWriteBuffer(gpu->queue, renderer->paramsBuffer, 0, frame->shaderParams,
                             (size_t)frame->paramsCount * SHADER_PARAMS_BYTES);
    }

    uint64_t uploaded = sys::monotonicNs();
    measured->uploadMs = millisecondsBetween(acquired, uploaded);

    // where the passes draw: the surface's texture, or multisampled the
    // MSAA texture (resolved into the surface's by the last pass)
    WGPUTextureView surfaceView = wgpuTextureCreateView(surfaceTexture.texture, nullptr);
    WGPUTextureView drawnView = renderer->samples > 1 ? renderer->msaaView : surfaceView;
    WGPUColor background = { frame->clearRed, frame->clearGreen, frame->clearBlue, 1.0 };
    WGPUCommandEncoder encoder = wgpuDeviceCreateCommandEncoder(gpu->device, nullptr);

    // the models first, in a pass of their own that clears the color and
    // the depth
    if (hasModels) {
        WGPURenderPassColorAttachment color3d = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
        color3d.view = drawnView;
        color3d.loadOp = WGPULoadOp_Clear;
        color3d.storeOp = WGPUStoreOp_Store;
        color3d.clearValue = background;

        WGPURenderPassDepthStencilAttachment depth = WGPU_RENDER_PASS_DEPTH_STENCIL_ATTACHMENT_INIT;
        depth.view = renderer->depthView;
        depth.depthLoadOp = WGPULoadOp_Clear;
        depth.depthStoreOp = WGPUStoreOp_Discard;
        depth.depthClearValue = 1.0f;

        WGPURenderPassDescriptor pass3dDescriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
        pass3dDescriptor.colorAttachmentCount = 1;
        pass3dDescriptor.colorAttachments = &color3d;
        pass3dDescriptor.depthStencilAttachment = &depth;

        WGPURenderPassEncoder pass3d = wgpuCommandEncoderBeginRenderPass(encoder, &pass3dDescriptor);
        drawModels(renderer, pass3d, frame);
        wgpuRenderPassEncoderEnd(pass3d);
        wgpuRenderPassEncoderRelease(pass3d);
    }

    // then the 2D over them (or cleared to the background without models);
    // multisampled: resolved into the surface's texture
    WGPURenderPassColorAttachment attachment = WGPU_RENDER_PASS_COLOR_ATTACHMENT_INIT;
    attachment.view = drawnView;
    if (renderer->samples > 1) {
        attachment.resolveTarget = surfaceView;
    }

    attachment.loadOp = hasModels ? WGPULoadOp_Load : WGPULoadOp_Clear;
    attachment.storeOp = WGPUStoreOp_Store;
    attachment.clearValue = background;

    WGPURenderPassDescriptor passDescriptor = WGPU_RENDER_PASS_DESCRIPTOR_INIT;
    passDescriptor.colorAttachmentCount = 1;
    passDescriptor.colorAttachments = &attachment;

    WGPURenderPassEncoder pass = wgpuCommandEncoderBeginRenderPass(encoder, &passDescriptor);

    // the batches: one draw call each, with its image, through the pipeline
    // of its shader and its blend mode
    if (frame->indexCount > 0) {
        WGPURenderPipeline current = renderer->pipelines[(int)BlendMode::Alpha];
        wgpuRenderPassEncoderSetPipeline(pass, current);
        wgpuRenderPassEncoderSetBindGroup(pass, 0, renderer->uniformGroup, 0, nullptr);
        wgpuRenderPassEncoderSetVertexBuffer(pass, 0, renderer->vertexBuffer, 0, frame->vertexCount * sizeof(Vertex2D));
        wgpuRenderPassEncoderSetIndexBuffer(pass, renderer->indexBuffer, WGPUIndexFormat_Uint32, 0,
                                            frame->indexCount * sizeof(uint32_t));

        for (int i = 0; i < frame->batchCount; i++) {
            // its clip, within the surface; nothing to draw when empty
            const Batch2D *batch = &frame->batches[i];
            if (!setScissor(renderer, pass, &batch->clip)) {
                continue;
            }

            // its pipeline when it changes; a program's shader: its params and
            // images too
            Shader *shader = batch->shader.shader;
            WGPURenderPipeline pipeline = shader != nullptr ? shaderPipeline(renderer, shader, batch->blend)
                                                            : renderer->pipelines[(int)batch->blend];
            if (pipeline != current) {
                current = pipeline;
                wgpuRenderPassEncoderSetPipeline(pass, current);
            }

            if (shader != nullptr) {
                bindShaderInputs(renderer, pass, &batch->shader);
            }

            const Image *image = batch->image != nullptr ? batch->image : renderer->white;
            wgpuRenderPassEncoderSetBindGroup(pass, 1, image->gpu.bindGroup, 0, nullptr);
            wgpuRenderPassEncoderDrawIndexed(pass, batch->indexCount, 1, batch->firstIndex, 0, 0);
        }
    }

    wgpuRenderPassEncoderEnd(pass);
    WGPUCommandBuffer commands = wgpuCommandEncoderFinish(encoder, nullptr);
    wgpuQueueSubmit(gpu->queue, 1, &commands);

    wgpuCommandBufferRelease(commands);
    wgpuRenderPassEncoderRelease(pass);
    wgpuCommandEncoderRelease(encoder);
    wgpuTextureViewRelease(surfaceView);
    uint64_t submitted = sys::monotonicNs();
    measured->encodeMs = millisecondsBetween(uploaded, submitted);

    // the capture, when asked and possible
    if (capturePath != nullptr && renderer->canCapture) {
        capture(renderer, surfaceTexture.texture, capturePath);
    }

    // shown
    wgpuSurfacePresent(gpu->surface);
    wgpuTextureRelease(surfaceTexture.texture);
    measured->presentMs = millisecondsBetween(submitted, sys::monotonicNs());
    return true;
}
