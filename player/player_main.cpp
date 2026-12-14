/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// qjsfx-player: the player of a game delivered as ONE executable file
// (user, 2026-12-05). "qjsfx build --executable" copies it and appends the
// package of the game at the end of the copy, then a trailer:
//
//   [ the player ][ the package ][ "QJSFXPKG" | package size, 8 bytes LE ]
//
// At start the player reads the trailer at the end of its own file, then the
// package, and runs it once: closing the window, or the end of the program,
// ends it (its exit code). It is qjsfx-run without the agent and the
// debugger (nothing listens), without command line options: every argument
// goes to the program (process.argv = [executable, arguments...]). What the
// program may reach: the "desktop" section of its manifest only
// (${executableFolder}: the folder of the executable). Built with SDL3,
// SDL3_mixer and wgpu-native linked in (premake5.lua). A windowed
// application: no console of its own; launched from a terminal its output
// goes there (terminal_output.h).
#include <errno.h>
#include <stdio.h>
#include <string.h>

#include <SDL3/SDL.h>

#include "audio_module.h"
#include "desktop_permissions.h"
#include "executable_path.h"
#include "files.h"
#include "frame_exchange.h"
#include "game.h"
#include "gpu_device.h"
#include "graphics_module.h"
#include "info_module.h"
#include "input_module.h"
#include "math3d_module.h"
#include "ndarray_module.h"
#include "camera_module.h"
#include "memory.h"
#include "package.h"
#include "package_manifest.h"
#include "permissions.h"
#include "program_stop.h"
#include "render_loop.h"
#include "renderer.h"
#include "system.h"
#include "terminal_output.h"
#include "window_icon.h"

// The trailer at the end of the executable.
static const char TRAILER_MAGIC[8] = { 'Q', 'J', 'S', 'F', 'X', 'P', 'K', 'G' };
static const int TRAILER_SIZE = 16;

// Stack of the JS thread: QuickJS recurses on the native stack.
static const size_t JS_STACK_SIZE = 8 * 1024 * 1024;

/**
 * The package at the end of the file 'path' (see the top of the file), in
 * memory::allocate'd bytes; nullptr after printing why.
 */
static uint8_t *readAppendedPackage(const char *path, size_t *size) {
    FILE *file = files::open(path, "rb");
    if (file == nullptr) {
        fprintf(stderr, "qjsfx-player: cannot read %s: %s\n", path, strerror(errno));
        return nullptr;
    }

    // the trailer: the magic, then the size of the package
    uint8_t trailer[TRAILER_SIZE];
    bool readTrailer = fseek(file, -TRAILER_SIZE, SEEK_END) == 0 && fread(trailer, 1, TRAILER_SIZE, file) == TRAILER_SIZE;
    bool hasMagic = readTrailer && memcmp(trailer, TRAILER_MAGIC, sizeof(TRAILER_MAGIC)) == 0;
    if (!hasMagic) {
        fprintf(stderr, "qjsfx-player: no game in this executable (made by 'qjsfx build --executable')\n");
        fclose(file);
        return nullptr;
    }

    uint64_t packageSize = 0;
    for (int i = 0; i < 8; i++) {
        packageSize |= (uint64_t)trailer[8 + i] << (8 * i);
    }

    // the package, just before the trailer
    long offset = -(long)(TRAILER_SIZE + packageSize);
    uint8_t *package = (uint8_t *)memory::allocate(packageSize);
    bool readPackage = fseek(file, offset, SEEK_END) == 0 && fread(package, 1, packageSize, file) == packageSize;
    fclose(file);
    if (!readPackage) {
        fprintf(stderr, "qjsfx-player: the game in this executable is cut short\n");
        memory::release(package);
        return nullptr;
    }

    *size = (size_t)packageSize;
    return package;
}

// What the JS thread is given.
struct PlayerRun {
    Game              *game;           // borrowed
    const package::Reader *reader;     // the package; borrowed
    const rt::Permissions *permissions;  // from its manifest; borrowed
    int                argumentCount;  // process.argv
    char             **arguments;      // borrowed
    ProgramStop        stop;           // the window closed stops the program
};

/**
 * RunHooks::started of the run: the stop can end the loop.
 */
static void runStarted(void *opaque, rt::Loop *loop) {
    ((PlayerRun *)opaque)->stop.started(loop);
}

/**
 * RunHooks::finished of the run.
 */
static void runFinished(void *opaque) {
    ((PlayerRun *)opaque)->stop.finished();
}

/**
 * The interrupt handler of the run: the stop.
 */
static int runInterrupt(JSRuntime *, void *opaque) {
    return ((PlayerRun *)opaque)->stop.interrupt() ? 1 : 0;
}

/**
 * Quit of the render loop: the window was closed (opaque: the run).
 */
static void quitPlayer(void *opaque) {
    ((PlayerRun *)opaque)->stop.requestStop();
}

/**
 * Body of the JS thread: the program, once; then the render thread is told
 * (finishExchange: the window closes).
 */
static void runJsThread(void *argument) {
    PlayerRun *run = (PlayerRun *)argument;
    openGame(run->game);

    GameRunHooks extra = {};
    extra.opaque = run;
    extra.started = &runStarted;
    extra.finished = &runFinished;
    extra.interrupt = &runInterrupt;
    run->stop.beginRun();
    int exitCode = runGamePackage(run->game, run->reader, run->permissions, run->argumentCount, run->arguments,
                                  &extra);

    closeGame(run->game);
    finishExchange(run->game->exchange, exitCode);
}

int main(int argc, char **argv) {
    // its output to the terminal that started it, if any
    attachTerminalOutput();

    // the game: the package at the end of this executable, in memory until
    // the end (read in place)
    char *executable = sys::executablePath();
    if (executable == nullptr) {
        fprintf(stderr, "qjsfx-player: cannot tell where this executable is\n");
        return 1;
    }

    files::useSlashes(executable);
    size_t size = 0;
    uint8_t *data = readAppendedPackage(executable, &size);
    package::Reader reader;
    bool valid = data != nullptr && reader.open(data, size);
    if (data != nullptr && !valid) {
        fprintf(stderr, "qjsfx-player: the game in this executable is not a valid package: %s\n", reader.error());
    }

    // what it may reach: its manifest's "desktop" section, its folder
    // ${executableFolder}
    rt::Permissions permissions;
    char *folder = valid ? desktop::folderOf(executable) : nullptr;
    bool allowed = folder != nullptr && desktop::applyDesktopSection(data, size, folder, nullptr, &permissions);
    memory::release(folder);
    if (!allowed) {
        memory::release(data);
        return 1;
    }

    // its window, asked before the first frame; the window waits hidden
    char buildId[64];
    WindowSettings windowSettings;
    PackageIcon icon;
    readManifest(&reader, buildId, sizeof(buildId), &windowSettings, &icon);

    // SDL, the window, WebGPU on it, the renderer
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    SDL_WindowFlags flags = SDL_WINDOW_HIDDEN | (windowSettings.resizable ? SDL_WINDOW_RESIZABLE : 0);
    SDL_Window *window = SDL_CreateWindow(windowSettings.title, windowSettings.width, windowSettings.height, flags);
    if (window != nullptr) {
        setDefaultWindowIcon(window);
    }

    Gpu gpu = {};
    Renderer renderer = {};
    bool started = window != nullptr && startGpu(window, &gpu);
    if (started) {
        int width = 0;
        int height = 0;
        SDL_GetWindowSizeInPixels(window, &width, &height);
        RendererOptions rendererOptions = { windowSettings.vsync, windowSettings.msaa };
        started = startRenderer(&gpu, rendererOptions, width, height, &renderer);
    }

    // the exchange, the native modules, the sound, the window asked for
    FrameExchange exchange;
    initExchange(&exchange);
    registerGraphicsModule();
    registerInputModule();
    registerMath3dModule();
    registerNDArrayModule();
    registerCameraModule();
    registerAudioModule();
    registerInfoModule(&exchange);
    readGpuInfo(gpu.adapter);
    startAudio();
    askWindow(&exchange, &windowSettings, icon.png, icon.size);

    // the JS thread: the program, process.argv = [executable, arguments...]
    Game game = {};
    game.exchange = &exchange;
    game.device = gpu.device;
    PlayerRun run;
    run.game = &game;
    run.reader = &reader;
    run.permissions = &permissions;
    run.argumentCount = argc;
    run.arguments = argv;
    argv[0] = executable;

    sys::ThreadOptions threadOptions = { "qjsfx JS", JS_STACK_SIZE };
    if (started) {
        started = sys::startThread(&runJsThread, &run, threadOptions);
    }

    // the frames, until the program ends or the window is closed
    if (started) {
        RenderOptions renderOptions = { true, true, nullptr, 0, 0, false, false };
        renderLoop(window, &exchange, &renderer, &renderOptions, &quitPlayer, &run);
    }

    // everything released
    freeRetired(&exchange, 0, true);
    if (isRendererStarted(&renderer)) {
        stopRenderer(&renderer);
    }

    stopAudio();
    stopGpu(&gpu);
    if (window != nullptr) {
        SDL_DestroyWindow(window);
    }

    SDL_Quit();
    int exitCode = started ? exchange.exitCode : 1;
    freeExchange(&exchange);
    memory::release(data);
    memory::release(executable);
    return exitCode;
}
