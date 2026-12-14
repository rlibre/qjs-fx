/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "info_module.h"

#include <stdio.h>
#include <string.h>

#include <SDL3/SDL.h>

#if defined(_WIN32)
#include <windows.h>
#else
#include <sys/utsname.h>
#endif

#if defined(__x86_64__) || defined(__i386__)
#include <cpuid.h>
#endif

#include "jsbind.h"
#include "memory.h"
#include "modules.h"
#include "version.h"

namespace {

// What the adapter told of the GPU (readGpuInfo), kept until the end.
struct GpuInfo {
    bool               known;          // an adapter was read
    char              *device;         // memory::allocate'd; nullptr: not given
    char              *vendor;         // memory::allocate'd; nullptr: not given
    char              *architecture;   // memory::allocate'd; nullptr: not given
    char              *driver;         // the adapter's description, memory::allocate'd; nullptr: not given
    uint32_t           vendorId;       // PCI ids; 0: not given
    uint32_t           deviceId;
    WGPUAdapterType    adapterType;
    WGPUBackendType    backendType;
};

GpuInfo gpuInfo = {};

// Where the render thread says how the frames are shown; borrowed.
FrameExchange *infoExchange = nullptr;

// The configuration qjsfx was built in (premake5.lua), its compiler and the
// processor it was built for; nullptr: unknown.
#if defined(QJSFX_BUILD_CONFIG)
const char *const BUILD_CONFIG = QJSFX_BUILD_CONFIG;
#else
const char *const BUILD_CONFIG = nullptr;
#endif

#if defined(__clang__)
const char *const COMPILER = "clang " __clang_version__;
#elif defined(__GNUC__)
const char *const COMPILER = "gcc " __VERSION__;
#else
const char *const COMPILER = nullptr;
#endif

#if defined(__x86_64__)
const char *const ARCHITECTURE = "x86_64";
#elif defined(__i386__)
const char *const ARCHITECTURE = "x86";
#elif defined(__aarch64__)
const char *const ARCHITECTURE = "arm64";
#else
const char *const ARCHITECTURE = nullptr;
#endif

/**
 * A copy of a WebGPU string (memory::allocate'd); nullptr when null or empty.
 */
char *copyView(WGPUStringView view) {
    if (view.data == nullptr) {
        return nullptr;
    }

    // WGPU_STRLEN: the text ends with a null byte
    bool isTerminated = view.length == WGPU_STRLEN;
    size_t length = isTerminated ? strlen(view.data) : view.length;
    if (length == 0) {
        return nullptr;
    }

    return memory::copyText(view.data, length);
}

/**
 * Sets object.name to 'text', or to null when it is nullptr.
 */
void setText(JSContext *ctx, JSValueConst object, const char *name, const char *text) {
    JSValue value = text != nullptr ? JS_NewString(ctx, text) : JS_NULL;
    JS_SetPropertyStr(ctx, object, name, value);
}

/**
 * Sets object.name to 'number', or to null when it is not known.
 */
void setNumber(JSContext *ctx, JSValueConst object, const char *name, double number, bool isKnown) {
    JSValue value = isKnown ? JS_NewFloat64(ctx, number) : JS_NULL;
    JS_SetPropertyStr(ctx, object, name, value);
}

/**
 * The version of the system into 'out' ('size' bytes), as "major.minor.build"
 * on Windows (RtlGetVersion: GetVersionEx answers for an older Windows to a
 * program without a manifest), the kernel's release elsewhere (uname). False
 * when the system does not tell.
 */
bool readSystemVersion(char *out, size_t size) {
#if defined(_WIN32)
    // RtlGetVersion is in ntdll, without an import library: looked up
    typedef LONG(WINAPI * RtlGetVersionFunction)(PRTL_OSVERSIONINFOW);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    if (ntdll == nullptr) {
        return false;
    }

    RtlGetVersionFunction getVersion = (RtlGetVersionFunction)(void *)GetProcAddress(ntdll, "RtlGetVersion");
    if (getVersion == nullptr) {
        return false;
    }

    // 0 (STATUS_SUCCESS): filled
    RTL_OSVERSIONINFOW version = {};
    version.dwOSVersionInfoSize = sizeof(version);
    if (getVersion(&version) != 0) {
        return false;
    }

    snprintf(out, size, "%lu.%lu.%lu", version.dwMajorVersion, version.dwMinorVersion, version.dwBuildNumber);
    return true;
#else
    struct utsname names;
    if (uname(&names) != 0) {
        return false;
    }

    snprintf(out, size, "%s", names.release);
    return true;
#endif
}

/**
 * The processor's name into 'out' (49 bytes at least), as the processor
 * itself gives it (cpuid's brand string, x86 only), spaces around removed.
 * False when it does not tell.
 */
bool readProcessorName(char *out) {
#if defined(__x86_64__) || defined(__i386__)
    // the brand string is in the extended leaves 0x80000002..4, when the
    // highest extended leaf (leaf 0x80000000's eax) reaches them
    unsigned int registers[4] = {};
    bool hasExtended = __get_cpuid(0x80000000, &registers[0], &registers[1], &registers[2], &registers[3]);
    if (!hasExtended || registers[0] < 0x80000004) {
        return false;
    }

    // 16 bytes a leaf, in the order eax, ebx, ecx, edx
    char brand[49] = {};

    for (unsigned int leaf = 0; leaf < 3; leaf++) {
        __get_cpuid(0x80000002 + leaf, &registers[0], &registers[1], &registers[2], &registers[3]);
        memcpy(brand + leaf * 16, registers, 16);
    }

    // the spaces around removed (some processors pad the front)
    const char *start = brand;
    while (*start == ' ') {
        start++;
    }

    size_t length = strlen(start);
    while (length > 0 && start[length - 1] == ' ') {
        length--;
    }

    if (length == 0) {
        return false;
    }

    memcpy(out, start, length);
    out[length] = '\0';
    return true;
#else
    (void)out;
    return false;
#endif
}

/**
 * The name of a WebGPU back end; nullptr when unknown.
 */
const char *backendName(WGPUBackendType backend) {
    switch (backend) {
        case WGPUBackendType_D3D11: {
            return "d3d11";
        }
        case WGPUBackendType_D3D12: {
            return "d3d12";
        }
        case WGPUBackendType_Vulkan: {
            return "vulkan";
        }
        case WGPUBackendType_Metal: {
            return "metal";
        }
        case WGPUBackendType_OpenGL: {
            return "opengl";
        }
        case WGPUBackendType_OpenGLES: {
            return "opengles";
        }
        default: {
            return nullptr;
        }
    }
}

/**
 * The name of a kind of adapter; nullptr when unknown.
 */
const char *adapterTypeName(WGPUAdapterType type) {
    switch (type) {
        case WGPUAdapterType_DiscreteGPU: {
            return "discrete";
        }
        case WGPUAdapterType_IntegratedGPU: {
            return "integrated";
        }
        case WGPUAdapterType_CPU: {
            return "cpu";
        }
        default: {
            return nullptr;
        }
    }
}

/**
 * The name of a present mode; nullptr when not known yet.
 */
const char *presentModeName(int mode) {
    switch (mode) {
        case WGPUPresentMode_Fifo: {
            return "fifo";
        }
        case WGPUPresentMode_FifoRelaxed: {
            return "fifo-relaxed";
        }
        case WGPUPresentMode_Immediate: {
            return "immediate";
        }
        case WGPUPresentMode_Mailbox: {
            return "mailbox";
        }
        default: {
            return nullptr;
        }
    }
}

/**
 * Adds 'os', 'cpu' and 'memory' to 'info'.
 */
void addMachine(JSContext *ctx, JSValueConst info) {
    // the system: its name (SDL's), its version
    char version[64];
    bool hasVersion = readSystemVersion(version, sizeof(version));
    JSValue os = JS_NewObject(ctx);
    setText(ctx, os, "name", SDL_GetPlatform());
    setText(ctx, os, "version", hasVersion ? version : nullptr);
    JS_SetPropertyStr(ctx, info, "os", os);

    // the processor: its name, its logical cores (SDL's)
    char name[49];
    bool hasName = readProcessorName(name);
    int cores = SDL_GetNumLogicalCPUCores();
    JSValue cpu = JS_NewObject(ctx);
    setText(ctx, cpu, "name", hasName ? name : nullptr);
    setNumber(ctx, cpu, "logicalCores", cores, cores > 0);
    JS_SetPropertyStr(ctx, info, "cpu", cpu);

    // the memory (SDL's, MiB; 0: unknown)
    int memoryMB = SDL_GetSystemRAM();
    JSValue memory = JS_NewObject(ctx);
    setNumber(ctx, memory, "totalMB", memoryMB, memoryMB > 0);
    JS_SetPropertyStr(ctx, info, "memory", memory);
}

/**
 * Adds 'gpu' (null without an adapter) and 'display' to 'info'.
 */
void addGraphics(JSContext *ctx, JSValueConst info) {
    // the GPU, as the adapter told it
    JSValue gpu = JS_NULL;
    if (gpuInfo.known) {
        gpu = JS_NewObject(ctx);
        setText(ctx, gpu, "device", gpuInfo.device);
        setText(ctx, gpu, "vendor", gpuInfo.vendor);
        setText(ctx, gpu, "architecture", gpuInfo.architecture);
        setText(ctx, gpu, "driver", gpuInfo.driver);
        setNumber(ctx, gpu, "vendorId", gpuInfo.vendorId, gpuInfo.vendorId != 0);
        setNumber(ctx, gpu, "deviceId", gpuInfo.deviceId, gpuInfo.deviceId != 0);
        setText(ctx, gpu, "adapterType", adapterTypeName(gpuInfo.adapterType));
        setText(ctx, gpu, "backend", backendName(gpuInfo.backendType));
    }

    JS_SetPropertyStr(ctx, info, "gpu", gpu);

    // how the frames are shown now (the render thread tells it)
    int presentMode = 0;
    float refreshRate = 0;
    if (infoExchange != nullptr) {
        displayShown(infoExchange, &presentMode, &refreshRate);
    }

    JSValue display = JS_NewObject(ctx);
    setText(ctx, display, "presentMode", presentModeName(presentMode));
    setNumber(ctx, display, "refreshRate", refreshRate, refreshRate > 0);
    JS_SetPropertyStr(ctx, info, "display", display);
}

/**
 * Adds 'build': how this qjsfx was built.
 */
void addBuild(JSContext *ctx, JSValueConst info) {
    JSValue build = JS_NewObject(ctx);
    setText(ctx, build, "config", BUILD_CONFIG);
    setText(ctx, build, "compiler", COMPILER);
    setText(ctx, build, "architecture", ARCHITECTURE);
    setText(ctx, build, "qjsfx", QJSFX_VERSION);
    setText(ctx, build, "quickjs", CONFIG_VERSION);
    JS_SetPropertyStr(ctx, info, "build", build);
}

/**
 * systemInfo(): { os, cpu, memory, gpu, display, build }, read now; what the
 * system does not tell is null.
 */
js::Value systemInfoFunction() {
    JSContext *ctx = js::context();
    JSValue info = JS_NewObject(ctx);
    addMachine(ctx, info);
    addGraphics(ctx, info);
    addBuild(ctx, info);
    return js::Value(ctx, info);
}

} // namespace

/**
 * The "sys/info" module.
 */
JS_MODULE(info, module) {
    JS_FUNCTION_AS(module, systemInfoFunction, "systemInfo");
}

/**
 * Reads what the adapter tells of the GPU.
 */
void readGpuInfo(WGPUAdapter adapter) {
    if (adapter == nullptr) {
        return;
    }

    // the adapter's information, its texts copied before it frees them
    WGPUAdapterInfo info = WGPU_ADAPTER_INFO_INIT;
    wgpuAdapterGetInfo(adapter, &info);
    gpuInfo.known = true;
    gpuInfo.device = copyView(info.device);
    gpuInfo.vendor = copyView(info.vendor);
    gpuInfo.architecture = copyView(info.architecture);
    gpuInfo.driver = copyView(info.description);
    gpuInfo.vendorId = info.vendorID;
    gpuInfo.deviceId = info.deviceID;
    gpuInfo.adapterType = info.adapterType;
    gpuInfo.backendType = info.backendType;
    wgpuAdapterInfoFreeMembers(info);
}

/**
 * Registers the module.
 */
void registerInfoModule(FrameExchange *exchange) {
    infoExchange = exchange;
    rt::registerNativeModule("sys/info", &jsNewModule_info);
}
