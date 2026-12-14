/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// qjsfx-run: runs programs in a window.
//   qjsfx-run [options] [package.qjspkg [arguments of the program...]]
// The packages are made by the qjsfx tool (qjsfx build); qjsfx-run has no
// compiler: it runs the bytecode of a package, read in place. It always
// listens for the qjsfx tool (qjsfx run, qjsfx debug: agent_link.h), which
// sends it the programs to run and debugs them; the window stays open from
// one program to the next, and closing it ends qjsfx-run, as does a program
// that calls process.exit (a stop by the tool or an error does not). A package given on
// the command line runs at start. Options:
//   --port N       the port the tool connects to (127.0.0.1, default 5555)
//   --no-vsync     present without waiting for the vertical blank
//   --no-msaa      draw with 1 sample per pixel, whatever the program asks
//   --fps          show the frame rate panel (Ctrl+Shift+F shows or hides it)
//   --exit         end when the program of the command line ends, with its
//                  exit code (the tests)
//   --capture F    write a frame shown to the BMP file F (the 60th, or --capture-at)
//   --capture-at N the frame --capture writes
//   --seconds N    close the window after N seconds (trials, tests)
//   -A, -R, -W, -N, -E (and their long names), --qjsfx-root-folder=<folder>:
//                  what every program may reach besides the "desktop"
//                  section of its manifest (desktop_permissions.h)
//
// The main thread is the RENDER thread (render_loop.h); the programs run on
// the JS thread (game_runner.h, game.h).
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>

#include "agent.h"
#include "agent_link.h"
#include "audio_module.h"
#include "debugger.h"
#include "desktop_permissions.h"
#include "files.h"
#include "frame_exchange.h"
#include "game.h"
#include "game_runner.h"
#include "gpu_device.h"
#include "graphics_module.h"
#include "info_module.h"
#include "input_module.h"
#include "math3d_module.h"
#include "ndarray_module.h"
#include "camera_module.h"
#include "memory.h"
#include "modules.h"
#include "package_manifest.h"
#include "permissions.h"
#include "protocol.h"
#include "ram_storage.h"
#include "render_loop.h"
#include "renderer.h"
#include "system.h"
#include "version.h"
#include "window_icon.h"

// The frame written by --capture without --capture-at.
static const uint64_t DEFAULT_CAPTURED_FRAME = 60;

// Stack of the JS thread: QuickJS recurses on the native stack.
static const size_t JS_STACK_SIZE = 8 * 1024 * 1024;

// The window while no program has asked for its own (waiting for the tool).
static const int DEFAULT_WINDOW_WIDTH = 1280;
static const int DEFAULT_WINDOW_HEIGHT = 720;

// The command line.
struct Options {
    bool               vsync;          // not --no-vsync
    bool               msaa;           // not --no-msaa
    bool               fps;            // --fps
    bool               exitWhenDone;   // --exit
    const char        *capturePath;    // --capture F; nullptr: none
    uint64_t           captureAt;      // --capture-at N: the frame written
    double             seconds;        // --seconds N; 0: until the window is closed
    int                port;           // --port N: the agent's
    int                packageIndex;   // argv index of the package; 0: none
    char             **grants;         // the permission options, as typed (memory::allocate'd array)
    int                grantCount;     // how many
    const char        *rootFolder;     // --qjsfx-root-folder=; nullptr: none (borrowed from argv)
};

/**
 * Reads the options before the package (if any). The permission options
 * are checked here (a wrong value is reported) and kept as typed: each run
 * grants them again. False on a wrong command line.
 */
static bool parseOptions(int argc, char **argv, Options *options) {
    options->vsync = true;
    options->msaa = true;
    options->fps = false;
    options->exitWhenDone = false;
    options->capturePath = nullptr;
    options->captureAt = DEFAULT_CAPTURED_FRAME;
    options->seconds = 0;
    options->port = AGENT_DEFAULT_PORT;
    options->packageIndex = 0;
    options->grants = (char **)memory::allocate(sizeof(char *) * (size_t)argc);
    options->grantCount = 0;
    options->rootFolder = nullptr;

    for (int i = 1; i < argc; i++) {
        // the package: the options end there
        bool isOption = argv[i][0] == '-';
        if (!isOption) {
            options->packageIndex = i;
            return true;
        }

        // an option of the window or of the agent
        bool hasValue = i + 1 < argc;
        if (strcmp(argv[i], "--no-vsync") == 0) {
            options->vsync = false;
            continue;
        }

        if (strcmp(argv[i], "--no-msaa") == 0) {
            options->msaa = false;
            continue;
        }

        if (strcmp(argv[i], "--fps") == 0) {
            options->fps = true;
            continue;
        }

        if (strcmp(argv[i], "--exit") == 0) {
            options->exitWhenDone = true;
            continue;
        }

        if (strcmp(argv[i], "--capture") == 0 && hasValue) {
            i++;
            options->capturePath = argv[i];
            continue;
        }

        if (strcmp(argv[i], "--capture-at") == 0 && hasValue) {
            i++;
            options->captureAt = (uint64_t)atoll(argv[i]);
            continue;
        }

        if (strcmp(argv[i], "--seconds") == 0 && hasValue) {
            i++;
            options->seconds = atof(argv[i]);
            continue;
        }

        if (strcmp(argv[i], "--port") == 0 && hasValue) {
            i++;
            options->port = atoi(argv[i]);
            continue;
        }

        // else a permission, checked on a scratch set and kept as typed (the
        // root folder apart)
        rt::Permissions scratch;
        bool known = false;
        const char *rootFolder = nullptr;
        if (!desktop::readRunOption(argv[i], &scratch, &rootFolder, &known)) {
            return false;
        }

        if (rootFolder != nullptr) {
            options->rootFolder = rootFolder;
        } else {
            options->grants[options->grantCount] = argv[i];
            options->grantCount++;
        }
    }

    // no package: the tool will send the programs
    return true;
}

/**
 * Console output of the programs: to the qjsfx tool during a session, else
 * to the console of qjsfx-run.
 */
static void outputToHost(void *opaque, int stream, const char *text, size_t length) {
    agent::Agent *agent = (agent::Agent *)opaque;
    if (!agent->sendLog(stream, text, length)) {
        FILE *out = stream == rt::OUTPUT_STDERR ? stderr : stdout;
        fwrite(text, 1, length, out);
        fflush(out);
    }
}

// What the JS thread is given.
struct JsThread {
    Game              *game;           // borrowed
    GameRunner        *runner;         // borrowed
    bool               runAtStart;     // a package was given on the command line
};

/**
 * Quit of the render loop: the window was closed (opaque: the runner).
 */
static void quitRunner(void *opaque) {
    ((GameRunner *)opaque)->quit();
}

/**
 * Body of the JS thread: the programs, one after the other, until the window
 * is closed; then the render thread is told (finishExchange).
 */
static void runJsThread(void *argument) {
    JsThread *thread = (JsThread *)argument;
    openGame(thread->game);

    if (thread->runAtStart) {
        thread->runner->run();
    }

    int exitCode = thread->runner->mainLoop();
    closeGame(thread->game);
    finishExchange(thread->game->exchange, exitCode);
}

/**
 * The window of qjsfx-run. With a package on the command line: hidden, at
 * the size and with the title it asks for, shown once its program set it up
 * (user, 2026-12-08: a window first shown at 1280 x 720, then resized, was
 * ugly). Without one (waiting for the tool), or a package that does not
 * read: shown at once, at the default size. nullptr when SDL cannot make it.
 */
static SDL_Window *createWindow(const StartPackage *start) {
    // the window the package asks for, if there is a package that reads
    package::Reader reader;
    bool hasPackage = start->data != nullptr && reader.open(start->data, start->size);
    if (hasPackage) {
        char buildId[64];
        WindowSettings settings;
        readManifest(&reader, buildId, sizeof(buildId), &settings, nullptr);
        SDL_WindowFlags flags = SDL_WINDOW_HIDDEN | SDL_WINDOW_RESIZABLE;
        return SDL_CreateWindow(settings.title, settings.width, settings.height, flags);
    }

    // else the default one, shown
    return SDL_CreateWindow("qjsfx", DEFAULT_WINDOW_WIDTH, DEFAULT_WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE);
}

int main(int argc, char **argv) {
    // the command line
    Options options;
    if (!parseOptions(argc, argv, &options)) {
        fprintf(stderr, "usage: qjsfx-run [--port N] [--no-vsync] [--no-msaa] [--fps] [--exit] [--capture file.bmp] [--capture-at N] "
                        "[--seconds N] [permissions] [package.qjspkg [arguments...]]\n");
        memory::release(options.grants);
        return 2;
    }

    // the package of the command line, if any: in memory until the end
    // (read in place), with '/' separators like every path given to JS (C
    // allows changing the argv strings in place)
    StartPackage start = {};
    char *startFolder = nullptr;
    uint8_t *startData = nullptr;
    if (options.packageIndex > 0) {
        char *path = argv[options.packageIndex];
        files::useSlashes(path);
        startData = files::readAll(path, &start.size);
        startFolder = startData != nullptr ? desktop::folderOf(path) : nullptr;
        if (startFolder == nullptr) {
            fprintf(stderr, "qjsfx-run: cannot read %s: %s\n", path, strerror(errno));
            memory::release(startData);
            memory::release(options.grants);
            return 1;
        }

        start.data = startData;
        start.folder = startFolder;
    }

    // its process.argv as Node's: the executable, the package, its
    // arguments (on the heap: no array on the stack)
    int argumentCount = options.packageIndex > 0 ? argc - options.packageIndex + 1 : 1;
    char **arguments = (char **)memory::allocate(sizeof(char *) * (size_t)argumentCount);
    arguments[0] = argv[0];

    for (int i = 1; i < argumentCount; i++) {
        arguments[i] = argv[options.packageIndex + i - 1];
    }

    start.argumentCount = argumentCount;
    start.arguments = arguments;

    // SDL, the window, WebGPU on it, the renderer
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = createWindow(&start);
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
        RendererOptions rendererOptions = { options.vsync, 1 };
        started = startRenderer(&gpu, rendererOptions, width, height, &renderer);
    }

    // the exchange, the native modules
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

    // the sound: without a device, the programs run silent (newSound fails)
    startAudio();

    // the agent and its debugger: the qjsfx tool loads the programs in RAM;
    // the console of the programs goes to the tool during a session
    agent::RamStorage ram;
    NoStorage noStorage;
    GameRunner runner;
    agent::Identity identity = { "qjsfx-run", CONFIG_VERSION, nullptr, JS_GetBytecodeVersion(), QJSFX_VERSION };
    agent::Agent device(&noStorage, &ram, &runner, identity, agent::DEFAULT_MAX_MESSAGE);
    agent::Debugger debugger(&device);
    device.setDebugger(&debugger);
    rt::setOutputSink(&outputToHost, &device);

    Game game = {};
    game.exchange = &exchange;
    game.device = gpu.device;
    RunGrants grants = { options.grants, options.grantCount, options.rootFolder };
    runner.attach(&device, &debugger, &ram, &game, start, grants);
    if (options.exitWhenDone) {
        runner.exitAfterRun();
    }

    if (started) {
        started = startAgentLink(&device, options.port);
    }

    // the JS thread: the programs, until the window is closed
    JsThread thread = { &game, &runner, start.data != nullptr };
    sys::ThreadOptions threadOptions = { "qjsfx JS", JS_STACK_SIZE };
    if (started) {
        started = sys::startThread(&runJsThread, &thread, threadOptions);
    }

    // the frames, until qjsfx-run ends
    if (started) {
        RenderOptions renderOptions = { options.vsync, options.msaa, options.capturePath, options.captureAt, options.seconds,
                                        true, options.fps };
        renderLoop(window, &exchange, &renderer, &renderOptions, &quitRunner, &runner);
    }

    // everything released: the retired images (the pages of the fonts
    // among them), the renderer, WebGPU, the window. The console goes back
    // to stdout: the agent's threads may still run, they no longer get the
    // output
    rt::setOutputSink(nullptr, nullptr);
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

    // the agent's threads (accept, reader) still use the agent, the runner
    // and the RAM package on this stack: the process ends here, its output
    // written, nothing taken apart (as qjsx's 'qjsx agent')
    fflush(nullptr);
    _Exit(exitCode);
}
