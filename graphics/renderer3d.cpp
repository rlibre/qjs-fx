/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "renderer3d.h"

#include <string.h>

#include "matrix.h"
#include "memory.h"

// The shader of the models. The light: 'scene.light.xyz' the direction it
// travels (length 1), 'scene.light.w' the ambient part; a face gets
// ambient + (1 - ambient) x its lit part.
static const char *const SHADER_3D = R"(
struct Scene {
    viewProjection: mat4x4f,
    light: vec4f,
};

struct Piece {
    model: mat4x4f,
    normals: mat3x3f,
    color: vec4f,
};

@group(0) @binding(0) var<uniform> scene: Scene;
@group(1) @binding(0) var<uniform> piece: Piece;

struct VertexOut {
    @builtin(position) position: vec4f,
    @location(0) normal: vec3f,
};

@vertex
fn vs_main(@location(0) position: vec3f, @location(1) normal: vec3f, @location(2) uv: vec2f) -> VertexOut {
    var out: VertexOut;
    out.position = scene.viewProjection * (piece.model * vec4f(position, 1.0));
    out.normal = piece.normals * normal;
    return out;
}

@fragment
fn fs_main(input: VertexOut) -> @location(0) vec4f {
    let normal = normalize(input.normal);
    let ambient = scene.light.w;
    let lit = max(dot(normal, -scene.light.xyz), 0.0);
    let shade = ambient + (1.0 - ambient) * lit;
    return vec4f(piece.color.rgb * shade, 1.0);
}
)";

// The uniforms: the scene (a mat4x4f and a vec4f), a piece (a mat4x4f, a
// mat3x3f as three vec4f, a vec4f), each piece at a multiple of the dynamic
// offset alignment every device allows.
static const uint64_t SCENE_SIZE = 80;
static const uint64_t PIECE_SIZE = 128;
static const uint32_t PIECE_STRIDE = 256;
static const uint32_t FIRST_PIECE_ROOM = 256;

// The depth format.
static const WGPUTextureFormat DEPTH_FORMAT = WGPUTextureFormat_Depth24Plus;

// ### Layouts and pipeline #####################################################

/**
 * The two bind group layouts: the scene (group 0), a piece by dynamic offset
 * (group 1); both read by both stages.
 */
static void createLayouts3d(Renderer *renderer) {
    WGPUDevice device = renderer->gpu->device;

    WGPUBindGroupLayoutEntry sceneEntry = WGPU_BIND_GROUP_LAYOUT_ENTRY_INIT;
    sceneEntry.binding = 0;
    sceneEntry.visibility = WGPUShaderStage_Vertex | WGPUShaderStage_Fragment;
    sceneEntry.buffer.type = WGPUBufferBindingType_Uniform;
    sceneEntry.buffer.minBindingSize = SCENE_SIZE;

    WGPUBindGroupLayoutDescriptor sceneDescriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    sceneDescriptor.entryCount = 1;
    sceneDescriptor.entries = &sceneEntry;
    renderer->sceneLayout = wgpuDeviceCreateBindGroupLayout(device, &sceneDescriptor);

    WGPUBindGroupLayoutEntry pieceEntry = sceneEntry;
    pieceEntry.buffer.hasDynamicOffset = true;
    pieceEntry.buffer.minBindingSize = PIECE_SIZE;

    WGPUBindGroupLayoutDescriptor pieceDescriptor = WGPU_BIND_GROUP_LAYOUT_DESCRIPTOR_INIT;
    pieceDescriptor.entryCount = 1;
    pieceDescriptor.entries = &pieceEntry;
    renderer->pieceLayout = wgpuDeviceCreateBindGroupLayout(device, &pieceDescriptor);
}

/**
 * The pipeline of the models: Vertex3D, triangle lists whose front is
 * counter-clockwise (glTF's), back faces left out, depth tested and
 * written, opaque, the renderer's sample count.
 */
static void createPipeline3d(Renderer *renderer) {
    WGPUDevice device = renderer->gpu->device;

    // the shader module and the layout of its two groups
    WGPUShaderSourceWGSL source = WGPU_SHADER_SOURCE_WGSL_INIT;
    source.code = viewOf(SHADER_3D);
    WGPUShaderModuleDescriptor moduleDescriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
    moduleDescriptor.nextInChain = &source.chain;
    WGPUShaderModule module = wgpuDeviceCreateShaderModule(device, &moduleDescriptor);

    WGPUBindGroupLayout groups[2] = { renderer->sceneLayout, renderer->pieceLayout };
    WGPUPipelineLayoutDescriptor layoutDescriptor = WGPU_PIPELINE_LAYOUT_DESCRIPTOR_INIT;
    layoutDescriptor.bindGroupLayoutCount = 2;
    layoutDescriptor.bindGroupLayouts = groups;
    WGPUPipelineLayout layout = wgpuDeviceCreatePipelineLayout(device, &layoutDescriptor);

    // the vertices: position, normal, texture coordinates (Vertex3D)
    WGPUVertexAttribute attributes[3] = { WGPU_VERTEX_ATTRIBUTE_INIT, WGPU_VERTEX_ATTRIBUTE_INIT,
                                          WGPU_VERTEX_ATTRIBUTE_INIT };
    attributes[0].format = WGPUVertexFormat_Float32x3;
    attributes[0].offset = 0;
    attributes[0].shaderLocation = 0;
    attributes[1].format = WGPUVertexFormat_Float32x3;
    attributes[1].offset = 12;
    attributes[1].shaderLocation = 1;
    attributes[2].format = WGPUVertexFormat_Float32x2;
    attributes[2].offset = 24;
    attributes[2].shaderLocation = 2;

    WGPUVertexBufferLayout vertexLayout = WGPU_VERTEX_BUFFER_LAYOUT_INIT;
    vertexLayout.stepMode = WGPUVertexStepMode_Vertex;
    vertexLayout.arrayStride = sizeof(Vertex3D);
    vertexLayout.attributeCount = 3;
    vertexLayout.attributes = attributes;

    // opaque color, depth tested and written
    WGPUColorTargetState target = WGPU_COLOR_TARGET_STATE_INIT;
    target.format = renderer->format;

    WGPUFragmentState fragment = WGPU_FRAGMENT_STATE_INIT;
    fragment.module = module;
    fragment.entryPoint = viewOf("fs_main");
    fragment.targetCount = 1;
    fragment.targets = &target;

    WGPUDepthStencilState depth = WGPU_DEPTH_STENCIL_STATE_INIT;
    depth.format = DEPTH_FORMAT;
    depth.depthWriteEnabled = WGPUOptionalBool_True;
    depth.depthCompare = WGPUCompareFunction_Less;

    // the pipeline
    WGPURenderPipelineDescriptor descriptor = WGPU_RENDER_PIPELINE_DESCRIPTOR_INIT;
    descriptor.layout = layout;
    descriptor.vertex.module = module;
    descriptor.vertex.entryPoint = viewOf("vs_main");
    descriptor.vertex.bufferCount = 1;
    descriptor.vertex.buffers = &vertexLayout;
    descriptor.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    descriptor.primitive.frontFace = WGPUFrontFace_CCW;
    descriptor.primitive.cullMode = WGPUCullMode_Back;
    descriptor.depthStencil = &depth;
    descriptor.multisample.count = (uint32_t)renderer->samples;
    descriptor.fragment = &fragment;
    renderer->pipeline3d = wgpuDeviceCreateRenderPipeline(device, &descriptor);

    // the pipeline keeps what it needs
    wgpuPipelineLayoutRelease(layout);
    wgpuShaderModuleRelease(module);
}

/**
 * The pieces' buffer, its bind group and its CPU copy, for 'room' pieces
 * (the former ones released).
 */
static void makePieceBuffer(Renderer *renderer, uint32_t room) {
    const Gpu *gpu = renderer->gpu;

    if (renderer->pieceBuffer != nullptr) {
        wgpuBindGroupRelease(renderer->pieceGroup);
        wgpuBufferRelease(renderer->pieceBuffer);
    }

    renderer->pieceRoom = room;
    uint64_t size = (uint64_t)room * PIECE_STRIDE;
    renderer->pieceBuffer = createBuffer(gpu, WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst, size);
    renderer->pieceData = (uint8_t *)memory::reallocate(renderer->pieceData, (size_t)size);

    // the group sees one piece; the dynamic offset picks which
    WGPUBindGroupEntry entry = WGPU_BIND_GROUP_ENTRY_INIT;
    entry.binding = 0;
    entry.buffer = renderer->pieceBuffer;
    entry.size = PIECE_SIZE;

    WGPUBindGroupDescriptor descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    descriptor.layout = renderer->pieceLayout;
    descriptor.entryCount = 1;
    descriptor.entries = &entry;
    renderer->pieceGroup = wgpuDeviceCreateBindGroup(gpu->device, &descriptor);
}

/**
 * The scene's buffer and its bind group.
 */
static void makeSceneBuffer(Renderer *renderer) {
    const Gpu *gpu = renderer->gpu;
    renderer->sceneBuffer = createBuffer(gpu, WGPUBufferUsage_Uniform | WGPUBufferUsage_CopyDst, SCENE_SIZE);

    WGPUBindGroupEntry entry = WGPU_BIND_GROUP_ENTRY_INIT;
    entry.binding = 0;
    entry.buffer = renderer->sceneBuffer;
    entry.size = SCENE_SIZE;

    WGPUBindGroupDescriptor descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
    descriptor.layout = renderer->sceneLayout;
    descriptor.entryCount = 1;
    descriptor.entries = &entry;
    renderer->sceneGroup = wgpuDeviceCreateBindGroup(gpu->device, &descriptor);
}

// ### Start and stop ###########################################################

/**
 * Makes the 3D part.
 */
void start3d(Renderer *renderer) {
    createLayouts3d(renderer);
    createPipeline3d(renderer);
    makeSceneBuffer(renderer);
    makePieceBuffer(renderer, FIRST_PIECE_ROOM);
}

/**
 * Releases the 3D part.
 */
void stop3d(Renderer *renderer) {
    if (renderer->depthView != nullptr) {
        wgpuTextureViewRelease(renderer->depthView);
        wgpuTextureRelease(renderer->depthTexture);
    }

    wgpuBindGroupRelease(renderer->pieceGroup);
    wgpuBufferRelease(renderer->pieceBuffer);
    memory::release(renderer->pieceData);
    wgpuBindGroupRelease(renderer->sceneGroup);
    wgpuBufferRelease(renderer->sceneBuffer);
    wgpuRenderPipelineRelease(renderer->pipeline3d);
    wgpuBindGroupLayoutRelease(renderer->pieceLayout);
    wgpuBindGroupLayoutRelease(renderer->sceneLayout);
}

/**
 * The pipeline again, for a new sample count.
 */
void remakePipeline3d(Renderer *renderer) {
    wgpuRenderPipelineRelease(renderer->pipeline3d);
    createPipeline3d(renderer);
}

/**
 * The depth texture at the surface's size and sample count.
 */
void makeDepthTexture(Renderer *renderer) {
    // the former one released
    if (renderer->depthView != nullptr) {
        wgpuTextureViewRelease(renderer->depthView);
        wgpuTextureRelease(renderer->depthTexture);
        renderer->depthView = nullptr;
        renderer->depthTexture = nullptr;
    }

    // none while minimized
    bool isMinimized = renderer->width <= 0 || renderer->height <= 0;
    if (isMinimized) {
        return;
    }

    WGPUTextureDescriptor descriptor = WGPU_TEXTURE_DESCRIPTOR_INIT;
    descriptor.usage = WGPUTextureUsage_RenderAttachment;
    descriptor.size.width = (uint32_t)renderer->width;
    descriptor.size.height = (uint32_t)renderer->height;
    descriptor.size.depthOrArrayLayers = 1;
    descriptor.format = DEPTH_FORMAT;
    descriptor.sampleCount = (uint32_t)renderer->samples;
    renderer->depthTexture = wgpuDeviceCreateTexture(renderer->gpu->device, &descriptor);
    renderer->depthView = wgpuTextureCreateView(renderer->depthTexture, nullptr);
}

/**
 * Releases a model's buffers.
 */
void releaseModelBuffers(ModelBuffers *buffers) {
    if (buffers->vertices != nullptr) {
        wgpuBufferRelease(buffers->vertices);
        wgpuBufferRelease(buffers->indices);
        buffers->vertices = nullptr;
        buffers->indices = nullptr;
    }
}

// ### A frame ##################################################################

/**
 * A model's buffers, made and filled the first time it is drawn.
 */
static void makeModelBuffers(Renderer *renderer, Model *model) {
    const Gpu *gpu = renderer->gpu;
    if (model->gpu.vertices != nullptr) {
        return;
    }

    // never empty: a buffer of 0 bytes cannot be bound
    uint64_t vertexBytes = (uint64_t)model->vertexCount * sizeof(Vertex3D);
    uint64_t indexBytes = (uint64_t)model->indexCount * sizeof(uint32_t);
    uint64_t vertexSize = vertexBytes > 0 ? vertexBytes : sizeof(Vertex3D);
    uint64_t indexSize = indexBytes > 0 ? indexBytes : sizeof(uint32_t);

    model->gpu.vertices = createBuffer(gpu, WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst, vertexSize);
    model->gpu.indices = createBuffer(gpu, WGPUBufferUsage_Index | WGPUBufferUsage_CopyDst, indexSize);
    if (vertexBytes > 0) {
        wgpuQueueWriteBuffer(gpu->queue, model->gpu.vertices, 0, model->vertices, vertexBytes);
    }

    if (indexBytes > 0) {
        wgpuQueueWriteBuffer(gpu->queue, model->gpu.indices, 0, model->indices, indexBytes);
    }
}

/**
 * The buffers, the scene and the pieces of a frame.
 */
void prepareModels(Renderer *renderer, const Frame *frame) {
    const Gpu *gpu = renderer->gpu;
    const Scene3D *scene = &frame->scene;

    // the models' buffers, and how many pieces there are
    uint32_t pieceCount = 0;

    for (int i = 0; i < frame->modelCount; i++) {
        Model *model = frame->models[i].model;
        makeModelBuffers(renderer, model);
        pieceCount += model->pieceCount;
    }

    // the scene: projection x view, then the light
    float sceneData[SCENE_SIZE / sizeof(float)];
    matrixMultiply(sceneData, scene->projection, scene->view);
    memcpy(&sceneData[16], scene->light, sizeof(scene->light));
    sceneData[19] = scene->ambient;
    wgpuQueueWriteBuffer(gpu->queue, renderer->sceneBuffer, 0, sceneData, SCENE_SIZE);

    // room for every piece (doubled until enough)
    if (pieceCount > renderer->pieceRoom) {
        uint32_t room = renderer->pieceRoom;
        while (room < pieceCount) {
            room *= 2;
        }

        makePieceBuffer(renderer, room);
    }

    // each piece: its model's matrix and normal matrix, its color
    uint32_t piece = 0;

    for (int i = 0; i < frame->modelCount; i++) {
        const ModelDraw *draw = &frame->models[i];
        float normals[12];
        matrixNormals(normals, draw->matrix);

        for (uint32_t k = 0; k < draw->model->pieceCount; k++) {
            float *entry = (float *)(renderer->pieceData + (size_t)piece * PIECE_STRIDE);
            memcpy(entry, draw->matrix, sizeof(draw->matrix));
            memcpy(entry + 16, normals, sizeof(normals));
            memcpy(entry + 28, draw->model->pieces[k].color, 4 * sizeof(float));
            piece++;
        }
    }

    if (pieceCount > 0) {
        wgpuQueueWriteBuffer(gpu->queue, renderer->pieceBuffer, 0, renderer->pieceData,
                             (size_t)pieceCount * PIECE_STRIDE);
    }
}

/**
 * The models, each piece a draw call with its entry.
 */
void drawModels(Renderer *renderer, WGPURenderPassEncoder pass, const Frame *frame) {
    wgpuRenderPassEncoderSetPipeline(pass, renderer->pipeline3d);
    wgpuRenderPassEncoderSetBindGroup(pass, 0, renderer->sceneGroup, 0, nullptr);
    uint32_t piece = 0;

    for (int i = 0; i < frame->modelCount; i++) {
        const Model *model = frame->models[i].model;
        uint64_t vertexBytes = (uint64_t)model->vertexCount * sizeof(Vertex3D);
        uint64_t indexBytes = (uint64_t)model->indexCount * sizeof(uint32_t);
        wgpuRenderPassEncoderSetVertexBuffer(pass, 0, model->gpu.vertices, 0, vertexBytes);
        wgpuRenderPassEncoderSetIndexBuffer(pass, model->gpu.indices, WGPUIndexFormat_Uint32, 0, indexBytes);

        for (uint32_t k = 0; k < model->pieceCount; k++) {
            const ModelPiece *modelPiece = &model->pieces[k];
            uint32_t offset = piece * PIECE_STRIDE;
            wgpuRenderPassEncoderSetBindGroup(pass, 1, renderer->pieceGroup, 1, &offset);
            if (modelPiece->indexCount > 0) {
                wgpuRenderPassEncoderDrawIndexed(pass, modelPiece->indexCount, 1, modelPiece->firstIndex, 0, 0);
            }

            piece++;
        }
    }
}
