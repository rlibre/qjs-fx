/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "gpu_device.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <webgpu/wgpu.h>

// An asynchronous request of WebGPU (adapter or device), answered by a callback.
struct Request {
    bool  done;                 // the callback ran
    void *object;               // the adapter or the device; nullptr on failure
};

// ### Printing #################################################################

/**
 * A WebGPU string on a C string.
 */
WGPUStringView viewOf(const char *text) {
    WGPUStringView view = { text, WGPU_STRLEN };
    return view;
}

/**
 * A GPU buffer of 'size' bytes for 'usage'.
 */
WGPUBuffer createBuffer(const Gpu *gpu, WGPUBufferUsage usage, uint64_t size) {
    WGPUBufferDescriptor descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;
    descriptor.usage = usage;
    descriptor.size = size;
    return wgpuDeviceCreateBuffer(gpu->device, &descriptor);
}

/**
 * Prints a WebGPU string after 'label'.
 */
void printView(const char *label, WGPUStringView view) {
    // a null text is empty; WGPU_STRLEN: the text ends with a null byte
    const char *text = "";
    size_t length = 0;

    if (view.data != nullptr) {
        text = view.data;
        bool isTerminated = view.length == WGPU_STRLEN;
        length = isTerminated ? strlen(text) : view.length;
    }

    printf("%s%.*s\n", label, (int)length, text);
}

/**
 * The name of a WebGPU back end.
 */
static const char *backendName(WGPUBackendType backend) {
    switch (backend) {
        case WGPUBackendType_D3D11: {
            return "Direct3D 11";
        }
        case WGPUBackendType_D3D12: {
            return "Direct3D 12";
        }
        case WGPUBackendType_Vulkan: {
            return "Vulkan";
        }
        case WGPUBackendType_OpenGL: {
            return "OpenGL";
        }
        default: {
            return "other";
        }
    }
}

/**
 * Prints the GPU WebGPU chose and the back end it goes through.
 */
static void printAdapter(WGPUAdapter adapter) {
    WGPUAdapterInfo info = WGPU_ADAPTER_INFO_INIT;
    wgpuAdapterGetInfo(adapter, &info);

    printView("GPU: ", info.device);
    printf("back end: %s\n", backendName(info.backendType));

    wgpuAdapterInfoFreeMembers(info);
}

// ### Callbacks of wgpu-native ##################################################

/**
 * Messages of wgpu-native itself (warnings and errors).
 */
static void onLog(WGPULogLevel level, WGPUStringView message, void *userdata) {
    (void)userdata;

    char label[32];
    snprintf(label, sizeof(label), "wgpu log %d: ", (int)level);
    printView(label, message);
}

/**
 * An error of the device that no call reported (any thread: prints only).
 */
static void onUncapturedError(const WGPUDevice *device, WGPUErrorType type, WGPUStringView message,
                              void *userdata1, void *userdata2) {
    (void)device;
    (void)userdata1;
    (void)userdata2;

    char label[48];
    snprintf(label, sizeof(label), "WebGPU error %d: ", (int)type);
    printView(label, message);
}

/**
 * Answer of wgpuInstanceRequestAdapter: the adapter goes into the Request of
 * 'userdata1'.
 */
static void onAdapter(WGPURequestAdapterStatus status, WGPUAdapter adapter, WGPUStringView message,
                      void *userdata1, void *userdata2) {
    (void)userdata2;
    Request *request = (Request *)userdata1;

    // keep the adapter; on failure say why
    bool succeeded = status == WGPURequestAdapterStatus_Success;
    if (succeeded) {
        request->object = adapter;
    } else {
        printView("no adapter: ", message);
    }

    request->done = true;
}

/**
 * Answer of wgpuAdapterRequestDevice: the device goes into the Request of
 * 'userdata1'.
 */
static void onDevice(WGPURequestDeviceStatus status, WGPUDevice device, WGPUStringView message,
                     void *userdata1, void *userdata2) {
    (void)userdata2;
    Request *request = (Request *)userdata1;

    // keep the device; on failure say why
    bool succeeded = status == WGPURequestDeviceStatus_Success;
    if (succeeded) {
        request->object = device;
    } else {
        printView("no device: ", message);
    }

    request->done = true;
}

/**
 * Lets wgpu-native run its callbacks until 'request' is answered.
 */
static void waitFor(WGPUInstance instance, Request *request) {
    while (!request->done) {
        wgpuInstanceProcessEvents(instance);
    }
}

// ### Set-up ###################################################################

/**
 * A WebGPU surface on the native window of 'window' (Windows only).
 */
static WGPUSurface createSurface(WGPUInstance instance, SDL_Window *window) {
    // the native window and its module, as SDL gives them
    SDL_PropertiesID properties = SDL_GetWindowProperties(window);
    void *hwnd = SDL_GetPointerProperty(properties, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
    void *hinstance = SDL_GetPointerProperty(properties, SDL_PROP_WINDOW_WIN32_INSTANCE_POINTER, nullptr);

    // a surface on that window
    WGPUSurfaceSourceWindowsHWND source = WGPU_SURFACE_SOURCE_WINDOWS_HWND_INIT;
    source.hinstance = hinstance;
    source.hwnd = hwnd;

    WGPUSurfaceDescriptor descriptor = WGPU_SURFACE_DESCRIPTOR_INIT;
    descriptor.nextInChain = &source.chain;
    return wgpuInstanceCreateSurface(instance, &descriptor);
}

/**
 * The back ends the instance may use: the one the environment variable
 * WGPU_BACKEND names ("vulkan" or "dx12", to try it: user, 2026-12-08),
 * else all of them (wgpu chooses).
 */
static WGPUInstanceBackend chosenBackends() {
    const char *name = getenv("WGPU_BACKEND");
    if (name == nullptr) {
        return WGPUInstanceBackend_All;
    }

    if (strcmp(name, "vulkan") == 0) {
        return WGPUInstanceBackend_Vulkan;
    }

    if (strcmp(name, "dx12") == 0) {
        return WGPUInstanceBackend_DX12;
    }

    printf("WGPU_BACKEND: '%s' is not a back end (vulkan or dx12): all of them\n", name);
    return WGPUInstanceBackend_All;
}

/**
 * Makes the instance, the surface, the adapter, the device and its queue.
 */
bool startGpu(SDL_Window *window, Gpu *gpu) {
    // wgpu-native's own warnings and errors on the console
    wgpuSetLogCallback(onLog, nullptr);
    wgpuSetLogLevel(WGPULogLevel_Warn);

    // the instance, on the back ends chosen (wgpu-native's extension of its
    // descriptor; zero: its defaults)
    WGPUInstanceExtras extras;
    memset(&extras, 0, sizeof(extras));
    extras.chain.sType = (WGPUSType)WGPUSType_InstanceExtras;
    extras.backends = chosenBackends();

    WGPUInstanceDescriptor instanceDescriptor = WGPU_INSTANCE_DESCRIPTOR_INIT;
    instanceDescriptor.nextInChain = &extras.chain;
    gpu->instance = wgpuCreateInstance(&instanceDescriptor);

    // the surface on the window
    gpu->surface = createSurface(gpu->instance, window);
    if (gpu->surface == nullptr) {
        printf("no surface on the window\n");
        return false;
    }

    // an adapter that can present on that surface, the fastest one
    WGPURequestAdapterOptions adapterOptions = WGPU_REQUEST_ADAPTER_OPTIONS_INIT;
    adapterOptions.compatibleSurface = gpu->surface;
    adapterOptions.powerPreference = WGPUPowerPreference_HighPerformance;

    Request adapterRequest = { false, nullptr };
    WGPURequestAdapterCallbackInfo adapterCallback = WGPU_REQUEST_ADAPTER_CALLBACK_INFO_INIT;
    adapterCallback.mode = WGPUCallbackMode_AllowProcessEvents;
    adapterCallback.callback = onAdapter;
    adapterCallback.userdata1 = &adapterRequest;
    wgpuInstanceRequestAdapter(gpu->instance, &adapterOptions, adapterCallback);
    waitFor(gpu->instance, &adapterRequest);

    gpu->adapter = (WGPUAdapter)adapterRequest.object;
    if (gpu->adapter == nullptr) {
        return false;
    }

    printAdapter(gpu->adapter);

    // the device, its errors printed, and its queue
    WGPUDeviceDescriptor deviceDescriptor = WGPU_DEVICE_DESCRIPTOR_INIT;
    deviceDescriptor.uncapturedErrorCallbackInfo.callback = onUncapturedError;

    Request deviceRequest = { false, nullptr };
    WGPURequestDeviceCallbackInfo deviceCallback = WGPU_REQUEST_DEVICE_CALLBACK_INFO_INIT;
    deviceCallback.mode = WGPUCallbackMode_AllowProcessEvents;
    deviceCallback.callback = onDevice;
    deviceCallback.userdata1 = &deviceRequest;
    wgpuAdapterRequestDevice(gpu->adapter, &deviceDescriptor, deviceCallback);
    waitFor(gpu->instance, &deviceRequest);

    gpu->device = (WGPUDevice)deviceRequest.object;
    if (gpu->device == nullptr) {
        return false;
    }

    gpu->queue = wgpuDeviceGetQueue(gpu->device);
    return true;
}

/**
 * Releases what startGpu() made, in the reverse order.
 */
void stopGpu(Gpu *gpu) {
    if (gpu->queue != nullptr) {
        wgpuQueueRelease(gpu->queue);
    }

    if (gpu->device != nullptr) {
        wgpuDeviceRelease(gpu->device);
    }

    if (gpu->adapter != nullptr) {
        wgpuAdapterRelease(gpu->adapter);
    }

    if (gpu->surface != nullptr) {
        wgpuSurfaceRelease(gpu->surface);
    }

    if (gpu->instance != nullptr) {
        wgpuInstanceRelease(gpu->instance);
    }
}
