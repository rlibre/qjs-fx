/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// WebGPU (wgpu-native) on the native window of an SDL3 window: the instance,
// the surface, the adapter, the device and its queue. Windows only for now
// (the surface is made on the window's HWND).
#pragma once

#include <stdint.h>

#include <SDL3/SDL.h>
#include <webgpu/webgpu.h>

// What a trial holds of WebGPU.
struct Gpu {
    WGPUInstance instance;      // owned
    WGPUSurface  surface;       // owned; made on the SDL window, not configured
    WGPUAdapter  adapter;       // owned
    WGPUDevice   device;        // owned
    WGPUQueue    queue;         // owned
};

/**
 * Prints a WebGPU string after 'label'.
 */
void        printView(const char *label, WGPUStringView view);

/**
 * A WebGPU string on a C string (which must outlive the call).
 */
WGPUStringView viewOf(const char *text);

/**
 * A GPU buffer of 'size' bytes for 'usage'.
 */
WGPUBuffer  createBuffer(const Gpu *gpu, WGPUBufferUsage usage, uint64_t size);

/**
 * Makes the instance, a surface on 'window' (not configured), the adapter that
 * can present on it, the device and its queue into 'gpu'. False after printing
 * why. Prints the GPU and the back end chosen.
 */
bool        startGpu(SDL_Window *window, Gpu *gpu);

/**
 * Releases what startGpu() made.
 */
void        stopGpu(Gpu *gpu);
