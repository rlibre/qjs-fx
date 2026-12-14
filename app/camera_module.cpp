/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The native module "qjsfx/camera" (see camera_module.h).
#include "camera_module.h"
#include "jsbind.h"
#include "memory.h"
#include "modules.h"
#include "ndarray_module.h"
#include "permissions.h"
#include "system.h"

#include <SDL3/SDL.h>

#if defined(_WIN32)
#include <objbase.h>
#endif

#include <math.h>
#include <string.h>

namespace {

// The prefix of SDL's names of pixel formats, left out of a mode's format.
const char *const FORMAT_PREFIX = "SDL_PIXELFORMAT_";

// The message of a refusal: how to grant the cameras.
const char *const NOT_GRANTED = "the cameras are not granted: allow them with \"desktop.permissions.camera\": true "
                                "in qjsfx.json, or --allow-camera of qjsfx-run";

// The cameras unplugged, by id (SDL gives a new id to a camera plugged
// again): written by the render thread, read by the JS thread, under
// 'removedLock'. The oldest are forgotten past MAX_REMOVED.
constexpr int MAX_REMOVED = 32;
sys::Mutex *removedLock = nullptr;     // made by registerCameraModule
uint32_t    removed[MAX_REMOVED];      // ids, a ring
int         removedCount = 0;          // ids written since the start

// SDL's camera subsystem (JS thread): started at first use; restarted by
// listCameras when no camera is open, to see the cameras plugged in since
// (Media Foundation tells none).
bool started = false;
int  openCameras = 0;                  // cameras open in this process

// The cameras the program knows, by the id it was given (JS thread). SDL's
// ids change each time its subsystem restarts: a camera keeps its id from one
// listing to the next, recognized by SDL's id when it is the same, else by
// its name (two cameras of one name by their order). A camera unplugged
// (cameraRemoved) or missing from a listing gives up its id, and gets a new
// one when it comes back.
constexpr int MAX_KNOWN = 32;

struct KnownCamera {
    uint32_t           id;             // the program's id, from 1
    SDL_CameraID       sdlId;          // SDL's id now
    char              *name;           // memory::copyText'd, owned
    bool               present;        // in the last listing, not unplugged since
};

KnownCamera known[MAX_KNOWN];          // knownCount of them
int         knownCount = 0;
uint32_t    nextId = 1;                // the id of the next camera seen

// The frames whose times the measured rate counts.
constexpr int RATE_FRAMES = 64;

// The options of openCamera; a size or a rate left out is the camera's
// first mode's.
struct CameraOptions {
    int                width = -1;     // pixels
    int                height = -1;
    double             fps = -1;       // frames a second asked
    js::Str            format;         // "rgba" or "rgb"
};
JS_STRUCT(CameraOptions, width, height, fps, format);

/**
 * True when the camera 'id' was unplugged. Any thread.
 */
bool wasRemoved(uint32_t id) {
    removedLock->lock();
    int kept = removedCount < MAX_REMOVED ? removedCount : MAX_REMOVED;
    bool found = false;

    for (int i = 0; i < kept && !found; i++) {
        found = removed[i] == id;
    }

    removedLock->unlock();
    return found;
}

/**
 * A slot for a camera seen for the first time, named 'name', with a new id:
 * the slot of a camera gone, else a new one. -1 when MAX_KNOWN cameras are
 * present.
 */
int newKnownCamera(const char *name) {
    // the slot of a camera gone, else a new one
    int slot = -1;

    for (int k = 0; k < knownCount && slot < 0; k++) {
        if (!known[k].present) {
            slot = k;
        }
    }

    if (slot < 0 && knownCount < MAX_KNOWN) {
        slot = knownCount;
        knownCount++;
        known[slot].name = nullptr;
    }

    if (slot < 0) {
        return -1;
    }

    // a new id
    memory::release(known[slot].name);
    known[slot].name = memory::copyText(name, strlen(name));
    known[slot].id = nextId;
    known[slot].present = true;
    nextId++;
    return slot;
}

/**
 * 1. the cameras unplugged since the last listing: gone;
 * 2. each camera of SDL's list ('sdlIds', 'count'), matched with a camera
 *    known by SDL's id, else by its name, else known from now with a new id;
 * 3. the cameras known but not listed: gone.
 * The program's ids of the cameras of the list go to 'ids' (0: more than
 * MAX_KNOWN cameras).
 */
void matchCameras(const SDL_CameraID *sdlIds, int count, uint32_t *ids) {
    // unplugged since the last listing
    for (int k = 0; k < knownCount; k++) {
        if (known[k].present && wasRemoved(known[k].sdlId)) {
            known[k].present = false;
        }
    }

    // at most MAX_KNOWN cameras: the others get no id
    int listed = count < MAX_KNOWN ? count : MAX_KNOWN;
    for (int i = listed; i < count; i++) {
        ids[i] = 0;
    }

    bool matched[MAX_KNOWN] = {};
    int slots[MAX_KNOWN];

    // by SDL's id: no restart since
    for (int i = 0; i < listed; i++) {
        slots[i] = -1;

        for (int k = 0; k < knownCount && slots[i] < 0; k++) {
            bool sameCamera = known[k].present && !matched[k] && known[k].sdlId == sdlIds[i];
            if (sameCamera) {
                slots[i] = k;
                matched[k] = true;
            }
        }
    }

    // else by name (SDL numbered them again), else new
    for (int i = 0; i < listed; i++) {
        const char *name = SDL_GetCameraName(sdlIds[i]);
        name = name != nullptr ? name : "";

        for (int k = 0; k < knownCount && slots[i] < 0; k++) {
            bool sameName = known[k].present && !matched[k] && strcmp(known[k].name, name) == 0;
            if (sameName) {
                slots[i] = k;
                matched[k] = true;
            }
        }

        if (slots[i] < 0) {
            slots[i] = newKnownCamera(name);
            if (slots[i] >= 0) {
                matched[slots[i]] = true;
            }
        }

        bool isKnown = slots[i] >= 0;
        ids[i] = isKnown ? known[slots[i]].id : 0;
        if (isKnown) {
            known[slots[i]].sdlId = sdlIds[i];
        }
    }

    // not listed: gone
    for (int k = 0; k < knownCount; k++) {
        if (!matched[k]) {
            known[k].present = false;
        }
    }
}

/**
 * SDL's id of the camera the program knows as 'id' into *sdlId. False when
 * no camera present has that id.
 */
bool sdlIdOf(uint32_t id, SDL_CameraID *sdlId) {
    for (int k = 0; k < knownCount; k++) {
        bool isIt = known[k].present && known[k].id == id && !wasRemoved(known[k].sdlId);
        if (isIt) {
            *sdlId = known[k].sdlId;
            return true;
        }
    }

    return false;
}

/**
 * False after an Error when the program may not use the cameras ('function'
 * names the call).
 */
bool mayUseCameras(const char *function) {
    const rt::Permissions *permissions = rt::permissions();
    bool granted = permissions == nullptr || permissions->mayUseCamera();
    if (!granted) {
        return js::fail("%s: %s", function, NOT_GRANTED);
    }

    return true;
}

/**
 * Starts SDL's camera subsystem if it is not. False after an Error.
 */
bool startCameras(const char *function) {
    if (started) {
        return true;
    }

    // Windows: COM on this thread first, multithreaded. Media Foundation
    // (SDL's camera driver) needs it on the thread that calls it, and SDL
    // initializes it only on the main thread; its camera threads then join
    // the same apartment. Once per thread, kept until the thread ends.
#if defined(_WIN32)
    static thread_local bool comStarted = false;
    if (!comStarted) {
        CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        comStarted = true;
    }
#endif

    if (!SDL_InitSubSystem(SDL_INIT_CAMERA)) {
        return js::fail("%s: the cameras cannot be used: %s", function, SDL_GetError());
    }

    started = true;
    return true;
}

/**
 * The name of a pixel format without SDL's prefix ("NV12"); a static text.
 */
const char *formatName(SDL_PixelFormat format) {
    const char *name = SDL_GetPixelFormatName(format);
    size_t prefixLength = strlen(FORMAT_PREFIX);
    bool hasPrefix = strncmp(name, FORMAT_PREFIX, prefixLength) == 0;
    return hasPrefix ? name + prefixLength : name;
}

/**
 * The frames a second of a spec.
 */
double framesPerSecond(const SDL_CameraSpec *spec) {
    if (spec->framerate_denominator == 0) {
        return 0;
    }

    return (double)spec->framerate_numerator / (double)spec->framerate_denominator;
}

/**
 * The position of a camera, as the program names it.
 */
const char *positionName(SDL_CameraPosition position) {
    switch (position) {
        case SDL_CAMERA_POSITION_FRONT_FACING: {
            return "front";
        }
        case SDL_CAMERA_POSITION_BACK_FACING: {
            return "back";
        }
        default: {
            return "unknown";
        }
    }
}

/**
 * The modes of the camera 'id': a JS array of { width, height, fps, format }.
 */
JSValue modesOf(JSContext *ctx, SDL_CameraID id) {
    JSValue modes = JS_NewArray(ctx);
    int count = 0;
    SDL_CameraSpec **specs = SDL_GetCameraSupportedFormats(id, &count);

    for (int i = 0; i < count; i++) {
        const SDL_CameraSpec *spec = specs[i];
        JSValue mode = JS_NewObject(ctx);
        JS_SetPropertyStr(ctx, mode, "width", JS_NewInt32(ctx, spec->width));
        JS_SetPropertyStr(ctx, mode, "height", JS_NewInt32(ctx, spec->height));
        JS_SetPropertyStr(ctx, mode, "fps", JS_NewFloat64(ctx, framesPerSecond(spec)));
        JS_SetPropertyStr(ctx, mode, "format", JS_NewString(ctx, formatName(spec->format)));
        JS_SetPropertyUint32(ctx, modes, (uint32_t)i, mode);
    }

    SDL_free(specs);
    return modes;
}

/**
 * True when the camera 'id' is among those present.
 */
bool isPresent(SDL_CameraID id) {
    int count = 0;
    SDL_CameraID *ids = SDL_GetCameras(&count);
    bool found = false;

    for (int i = 0; i < count && !found; i++) {
        found = ids[i] == id;
    }

    SDL_free(ids);
    return found;
}

/**
 * The first mode of the camera 'id' into *spec. False when it has none.
 */
bool firstMode(SDL_CameraID id, SDL_CameraSpec *spec) {
    int count = 0;
    SDL_CameraSpec **specs = SDL_GetCameraSupportedFormats(id, &count);
    bool hasMode = specs != nullptr && count > 0;
    if (hasMode) {
        *spec = *specs[0];
    }

    SDL_free(specs);
    return hasMode;
}

/**
 * The NDArray a frame of 'width' x 'height' pixels of 'channels' goes into:
 * 'into' when it is one of that shape (uint8, contiguous, not disposed),
 * else a new one. Its C++ object into *array; undefined on failure.
 */
js::Value frameArray(js::Value into, int width, int height, int channels, api::NDArray **array) {
    // 'into', when it fits
    api::NDArray *given = js::objectOf<api::NDArray>(into.get());
    bool fits = given != nullptr && given->view.block != nullptr && given->view.dtype == nd::DType::Uint8
                && given->view.ndim == 3 && given->view.shape[0] == height && given->view.shape[1] == width
                && given->view.shape[2] == channels && nd::isContiguous(&given->view);
    if (fits) {
        *array = given;
        return into;
    }

    // else a new one
    js::Created<api::NDArray> created = js::create<api::NDArray>();
    if (created.object == nullptr) {
        return js::Value();
    }

    int64_t shape[3] = { height, width, channels };
    nd::makeArray(&created.object->view, nd::DType::Uint8, 3, shape);
    *array = created.object;
    return created.value;
}

} // namespace

namespace api {

// A camera opened by openCamera (JS class Camera).
class Camera {
    JS_CLASS(Camera);

public:
    SDL_Camera        *camera = nullptr;       // owned; nullptr once closed
    SDL_CameraID       id = 0;                 // SDL's id
    int                channels = 4;           // 4 ("rgba") or 3 ("rgb")
    int                frameWidth = 0;         // pixels of the frames
    int                frameHeight = 0;
    double             received = 0;           // frames taken from SDL
    double             skipped = 0;            // of them, replaced by a newer one before a read()
    uint64_t           frameTimes[RATE_FRAMES] = {};  // SDL's times of the last frames, ns, a ring
    int                frameCount = 0;         // times written in frameTimes

    /**
     * Closes the camera if it is open (its program ends, or it is dropped).
     */
    ~Camera() {
        closeCamera();
    }

    /**
     * Sets what openCamera gives.
     */
    void open(SDL_Camera *opened, SDL_CameraID cameraId, int openedWidth, int openedHeight, int frameChannels) {
        camera = opened;
        id = cameraId;
        channels = frameChannels;
        frameWidth = openedWidth;
        frameHeight = openedHeight;
        openCameras++;
    }

    /**
     * Closes it, once.
     */
    void closeCamera() {
        if (camera == nullptr) {
            return;
        }

        SDL_CloseCamera(camera);
        camera = nullptr;
        openCameras--;
    }

    /**
     * camera.width: the width of its frames, pixels.
     */
    JS_GETTER(width) js::Value width() {
        JSContext *ctx = js::context();
        return js::Value(ctx, JS_NewInt32(ctx, frameWidth));
    }

    /**
     * camera.height: the height of its frames, pixels.
     */
    JS_GETTER(height) js::Value height() {
        JSContext *ctx = js::context();
        return js::Value(ctx, JS_NewInt32(ctx, frameHeight));
    }

    /**
     * camera.fps: the rate the camera works at (the nearest to the one
     * asked).
     */
    JS_GETTER(fps) js::Value fps() {
        JSContext *ctx = js::context();
        SDL_CameraSpec spec = {};
        bool known = camera != nullptr && SDL_GetCameraFormat(camera, &spec);
        return js::Value(ctx, JS_NewFloat64(ctx, known ? framesPerSecond(&spec) : 0));
    }

    /**
     * camera.state: "closed", "lost" (unplugged), else the user's answer:
     * "pending", "denied", "open".
     */
    JS_GETTER(state) js::Value state() {
        JSContext *ctx = js::context();
        return js::Value(ctx, JS_NewString(ctx, stateName()));
    }

    /**
     * camera.stats: { received, skipped, fps } (fps: the rate of the
     * frames received, over the last second).
     */
    JS_GETTER(stats) js::Value stats() {
        JSContext *ctx = js::context();
        JSValue result = JS_NewObject(ctx);
        JS_SetPropertyStr(ctx, result, "received", JS_NewFloat64(ctx, received));
        JS_SetPropertyStr(ctx, result, "skipped", JS_NewFloat64(ctx, skipped));
        JS_SetPropertyStr(ctx, result, "fps", JS_NewFloat64(ctx, measuredRate()));
        return js::Value(ctx, result);
    }

    /**
     * 1. nothing from a camera closed, lost, not allowed yet;
     * 2. every frame SDL holds taken, the latest kept, the others given back
     *    at once (counted as skipped);
     * 3. the latest copied into an NDArray ('into' when it fits), then
     *    given back to SDL;
     * 4. { pixels, timestamp }, the time on the clock of performance.now().
     */
    JS_EXPORT(read) js::Value read(js::Optional<js::Value> into) {
        JSContext *ctx = js::context();
        if (camera == nullptr) {
            return js::fail("Camera.read: the camera is closed");
        }

        // nothing to read
        const char *now = stateName();
        bool isOpen = strcmp(now, "open") == 0;
        if (!isOpen) {
            return js::Value(ctx, JS_NULL);
        }

        // the latest frame SDL holds
        SDL_Surface *latest = nullptr;
        uint64_t latestTime = 0;
        uint64_t time = 0;

        for (SDL_Surface *frame = SDL_AcquireCameraFrame(camera, &time); frame != nullptr;
             frame = SDL_AcquireCameraFrame(camera, &time)) {
            if (latest != nullptr) {
                SDL_ReleaseCameraFrame(camera, latest);
                skipped++;
            }

            latest = frame;
            latestTime = time;
            countFrame(time);
        }

        if (latest == nullptr) {
            return js::Value(ctx, JS_NULL);
        }

        // copied, row by row, then given back
        NDArray *array = nullptr;
        js::Value given = into.has() ? into.value() : js::Value();
        js::Value pixels = frameArray(given, frameWidth, frameHeight, channels, &array);
        if (array != nullptr) {
            copyFrame(latest, array);
        }

        SDL_ReleaseCameraFrame(camera, latest);
        if (pixels.isUndefined()) {
            return js::Value();
        }

        // the frame
        JSValue frame = JS_NewObject(ctx);
        JS_SetPropertyStr(ctx, frame, "pixels", pixels.dup());
        JS_SetPropertyStr(ctx, frame, "timestamp", JS_NewFloat64(ctx, rt::performanceTime(latestTime)));
        return js::Value(ctx, frame);
    }

    /**
     * camera.close(): stops the camera; read() then throws.
     */
    JS_EXPORT(close) void close() {
        closeCamera();
    }

private:
    /**
     * The state's name (see state()).
     */
    const char *stateName() {
        if (camera == nullptr) {
            return "closed";
        }

        if (wasRemoved(id)) {
            return "lost";
        }

        // the user's answer: -1 refused, 0 not given yet, 1 allowed
        int answer = SDL_GetCameraPermissionState(camera);
        if (answer < 0) {
            return "denied";
        }

        return answer == 0 ? "pending" : "open";
    }

    /**
     * Counts a frame received at SDL's time 'time' (ns).
     */
    void countFrame(uint64_t time) {
        received++;
        frameTimes[frameCount % RATE_FRAMES] = time;
        frameCount++;
    }

    /**
     * The frames received during the last second (of SDL's clock, now).
     */
    double measuredRate() {
        uint64_t now = SDL_GetTicksNS();
        int kept = frameCount < RATE_FRAMES ? frameCount : RATE_FRAMES;
        int recent = 0;

        for (int i = 0; i < kept; i++) {
            bool isRecent = now - frameTimes[i] <= 1000000000;
            if (isRecent) {
                recent++;
            }
        }

        return recent;
    }

    /**
     * Copies the frame 'frame' (frameWidth x frameHeight pixels of 'channels' bytes,
     * rows 'pitch' apart) into the contiguous array 'array'.
     */
    void copyFrame(const SDL_Surface *frame, NDArray *array) {
        size_t rowBytes = (size_t)frameWidth * (size_t)channels;
        uint8_t *target = nd::firstNumber(&array->view);
        const uint8_t *source = (const uint8_t *)frame->pixels;

        for (int y = 0; y < frameHeight; y++) {
            memcpy(target + (size_t)y * rowBytes, source + (size_t)y * (size_t)frame->pitch, rowBytes);
        }
    }
};

} // namespace api

namespace {

/**
 * listCameras(): the cameras present, the subsystem restarted first when no
 * camera is open (to see those plugged in since), each with the id the
 * program knows it by (matchCameras).
 */
js::Value listCameras() {
    if (!mayUseCameras("listCameras")) {
        return js::Value();
    }

    // started, or started again
    bool mayRestart = started && openCameras == 0;
    if (mayRestart) {
        SDL_QuitSubSystem(SDL_INIT_CAMERA);
        started = false;
    }

    if (!startCameras("listCameras")) {
        return js::Value();
    }

    // SDL's list, each camera given its id
    int count = 0;
    SDL_CameraID *sdlIds = SDL_GetCameras(&count);
    uint32_t *ids = (uint32_t *)memory::allocate((size_t)(count > 0 ? count : 1) * sizeof(uint32_t));
    matchCameras(sdlIds, count, ids);

    // each camera that has an id
    JSContext *ctx = js::context();
    JSValue list = JS_NewArray(ctx);
    uint32_t listed = 0;

    for (int i = 0; i < count; i++) {
        if (ids[i] == 0) {
            continue;
        }

        SDL_CameraID sdlId = sdlIds[i];
        const char *name = SDL_GetCameraName(sdlId);
        JSValue camera = JS_NewObject(ctx);
        JS_SetPropertyStr(ctx, camera, "id", JS_NewInt64(ctx, ids[i]));
        JS_SetPropertyStr(ctx, camera, "name", JS_NewString(ctx, name != nullptr ? name : ""));
        JS_SetPropertyStr(ctx, camera, "position", JS_NewString(ctx, positionName(SDL_GetCameraPosition(sdlId))));
        JS_SetPropertyStr(ctx, camera, "modes", modesOf(ctx, sdlId));
        JS_SetPropertyUint32(ctx, list, listed, camera);
        listed++;
    }

    memory::release(ids);
    SDL_free(sdlIds);
    return js::Value(ctx, list);
}

/**
 * 1. granted, its format given ("rgba" or "rgb");
 * 2. the camera present, its spec: the options, else its first mode;
 * 3. opened (SDL converts and scales to the spec), its object made.
 */
js::Value openCamera(double idNumber, CameraOptions options) {
    if (!mayUseCameras("openCamera") || !startCameras("openCamera")) {
        return js::Value();
    }

    // the format, always given
    const char *format = options.format.data();
    bool isRgba = format != nullptr && strcmp(format, "rgba") == 0;
    bool isRgb = format != nullptr && strcmp(format, "rgb") == 0;
    if (!isRgba && !isRgb) {
        return js::fail<js::TypeError>("openCamera: the format must be given: \"rgba\" or \"rgb\"");
    }

    // the camera of that id, there: SDL's id of it
    SDL_CameraID id = 0;
    bool isId = idNumber == floor(idNumber) && idNumber > 0 && idNumber <= (double)UINT32_MAX;
    bool found = isId && sdlIdOf((uint32_t)idNumber, &id) && isPresent(id);
    if (!found) {
        return js::fail("openCamera: no camera %.0f (see listCameras())", idNumber);
    }

    // its spec: what the options ask, the rest from its first mode
    SDL_CameraSpec spec = {};
    if (!firstMode(id, &spec)) {
        spec.width = 640;
        spec.height = 480;
        spec.framerate_numerator = 30;
        spec.framerate_denominator = 1;
    }

    if (options.width > 0) {
        spec.width = options.width;
    }

    if (options.height > 0) {
        spec.height = options.height;
    }

    if (options.fps > 0) {
        spec.framerate_numerator = (int)lround(options.fps * 1000);
        spec.framerate_denominator = 1000;
    }

    spec.format = isRgba ? SDL_PIXELFORMAT_RGBA32 : SDL_PIXELFORMAT_RGB24;
    spec.colorspace = SDL_COLORSPACE_SRGB;

    // opened
    SDL_Camera *camera = SDL_OpenCamera(id, &spec);
    if (camera == nullptr) {
        return js::fail("openCamera: camera %.0f cannot be opened: %s", idNumber, SDL_GetError());
    }

    js::Created<api::Camera> created = js::create<api::Camera>();
    if (created.object == nullptr) {
        SDL_CloseCamera(camera);
        return js::Value();
    }

    created.object->open(camera, id, spec.width, spec.height, isRgba ? 4 : 3);
    return created.value;
}

} // namespace

/**
 * The "qjsfx/camera" module.
 */
JS_MODULE(camera, module) {
    JS_FUNCTION(module, listCameras);
    JS_FUNCTION(module, openCamera);
    JS_ADD_CLASS(module, api::Camera);
}

/**
 * Its lock, then the module.
 */
void registerCameraModule() {
    removedLock = new sys::Mutex();
    rt::registerNativeModule("qjsfx/camera", &jsNewModule_camera);
}

/**
 * Written in the ring of the removed ids.
 */
void cameraRemoved(uint32_t id) {
    if (removedLock == nullptr) {
        return;
    }

    removedLock->lock();
    removed[removedCount % MAX_REMOVED] = id;
    removedCount++;
    removedLock->unlock();
}
