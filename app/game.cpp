/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "game.h"

#include <stdio.h>
#include <string.h>

#include <SDL3/SDL.h>

#include "audio_module.h"
#include "graphics_module.h"
#include "input_module.h"
#include "jsbind.h"
#include "loop.h"
#include "memory.h"
#include "painter.h"
#include "program.h"

namespace {

// The state of the JS thread during a run.
struct GameState {
    Game              *game;           // borrowed
    const package::Reader *reader;     // the package run; borrowed
    const rt::RunHooks *hooks;         // the hooks of the run (startPackageMain tells moduleLoaded); borrowed
    const GameRunHooks *extra;         // the debugger's; borrowed, may be null
    JSModuleDef       *main;           // the main module, once read; owned by the runtime
    JSContext         *ctx;            // the program's context, once it started
    rt::Loop          *loop;           // its loop
    JSValue            exports;        // the main module's namespace (its exports); owned
    JSValue            graphics;       // the object 'g' given to draw(); owned
    Painter            painter;        // the drawing state of the frames
    InputState         input;          // what qjsfx/input reads: the keys and buttons down, the mouse
};

/**
 * Calls the function the main module exports as 'name', if it does, with
 * 'argc' arguments; an exception is reported by the loop (which stops the
 * program: qjsfx-run stops on an uncaught exception).
 */
void callExport(GameState *state, const char *name, int argc, JSValueConst *argv) {
    JSContext *ctx = state->ctx;
    JSValue function = JS_GetPropertyStr(ctx, state->exports, name);

    if (JS_IsFunction(ctx, function)) {
        JSValue result = JS_Call(ctx, function, JS_UNDEFINED, argc, argv);
        if (JS_IsException(result)) {
            state->loop->reportUncaught();
        }

        JS_FreeValue(ctx, result);
    }

    JS_FreeValue(ctx, function);
}

/**
 * A frame: built from nothing by update(dt) and draw(g) into the frame the
 * exchange gives, then handed to the render thread.
 */
void buildFrame(GameState *state, const FrameRequest *request) {
    JSContext *ctx = state->ctx;

    // the frame, empty, at the window's size, with the replacements of
    // pixels asked since the previous one; the painter on it
    Frame *frame = buildingFrame(state->game->exchange);
    beginFrame(frame, request->width, request->height);
    flushImageReplacements(frame);
    beginPainting(&state->painter, frame);
    setGraphicsSize(state->graphics, request->width, request->height, request->pixelRatio);
    setGraphicsFrameNumber(buildingFrameNumber(state->game->exchange));

    // update(dt), then draw(g), timed (the fps panel of qjsfx-run,
    // frameTimes() of qjsfx/graphics)
    uint64_t start = SDL_GetTicksNS();
    JSValue dt = JS_NewFloat64(ctx, request->dt);
    callExport(state, "update", 1, &dt);
    callExport(state, "draw", 1, &state->graphics);
    frame->jsMilliseconds = (float)(SDL_GetTicksNS() - start) / 1e6f;

    handOverFrame(state->game->exchange);
}

/**
 * A key: the input state first (isKeyDown() agrees with the callback), then
 * keypressed(key, scancode, repeat) or keyreleased(key, scancode).
 */
void keyEvent(GameState *state, const KeyEvent *event, bool down) {
    inputKey(&state->input, event, down);

    JSContext *ctx = state->ctx;
    JSValue arguments[3] = { JS_NewString(ctx, event->key), JS_NewString(ctx, event->scancode),
                             JS_NewBool(ctx, event->repeat) };
    callExport(state, down ? "keypressed" : "keyreleased", down ? 3 : 2, arguments);
    JS_FreeValue(ctx, arguments[0]);
    JS_FreeValue(ctx, arguments[1]);
}

/**
 * A mouse event: the input state first, then mousepressed /
 * mousereleased(x, y, button) or mousemoved(x, y).
 */
void mouseEvent(GameState *state, const char *callback, const MouseEvent *event, bool down) {
    inputMouse(&state->input, event, down);

    bool withButton = event->button != 0;
    JSValue arguments[3] = { JS_NewFloat64(state->ctx, event->x), JS_NewFloat64(state->ctx, event->y),
                             JS_NewInt32(state->ctx, event->button) };
    callExport(state, callback, withButton ? 3 : 2, arguments);
}

/**
 * The wheel: wheelmoved(dx, dy).
 */
void wheelEvent(GameState *state, const WheelEvent *event) {
    JSValue arguments[2] = { JS_NewFloat64(state->ctx, event->dx), JS_NewFloat64(state->ctx, event->dy) };
    callExport(state, "wheelmoved", 2, arguments);
}

/**
 * Text typed: textinput(text).
 */
void textEvent(GameState *state, const char *text) {
    JSValue value = JS_NewString(state->ctx, text);
    callExport(state, "textinput", 1, &value);
    JS_FreeValue(state->ctx, value);
}

/**
 * The messages of the render thread, on the JS thread.
 */
void onMessage(void *opaque, const rt::Message *message) {
    GameState *state = (GameState *)opaque;

    switch (message->kind) {
        case MESSAGE_FRAME: {
            buildFrame(state, (const FrameRequest *)message->data);
            break;
        }
        case MESSAGE_KEY_DOWN: {
            keyEvent(state, (const KeyEvent *)message->data, true);
            break;
        }
        case MESSAGE_KEY_UP: {
            keyEvent(state, (const KeyEvent *)message->data, false);
            break;
        }
        case MESSAGE_MOUSE_DOWN: {
            mouseEvent(state, "mousepressed", (const MouseEvent *)message->data, true);
            break;
        }
        case MESSAGE_MOUSE_UP: {
            mouseEvent(state, "mousereleased", (const MouseEvent *)message->data, false);
            break;
        }
        case MESSAGE_MOUSE_MOVE: {
            mouseEvent(state, "mousemoved", (const MouseEvent *)message->data, false);
            break;
        }
        case MESSAGE_WHEEL: {
            wheelEvent(state, (const WheelEvent *)message->data);
            break;
        }
        case MESSAGE_TEXT: {
            textEvent(state, (const char *)message->data);
            break;
        }
        default: {
            break;
        }
    }
}

/**
 * RunHooks::started: the loop exists. The messages of the render thread go
 * to a source of it from now; the loop is held (it keeps running between
 * frames, until the program is stopped). Then the extra hook (the debugger).
 */
void onStarted(void *opaque, rt::Loop *loop) {
    GameState *state = (GameState *)opaque;
    state->loop = loop;
    state->ctx = loop->context();

    rt::SourceId source = loop->addSource(&onMessage, state);
    connectExchange(state->game->exchange, loop->mailbox(), source);
    loop->hold();

    bool hasExtra = state->extra != nullptr && state->extra->started != nullptr;
    if (hasExtra) {
        state->extra->started(state->extra->opaque, loop);
    }
}

/**
 * RunHooks::finished: the loop has ended, the runtime is not freed yet: the
 * extra hook first (the debugger frees its values), then the JS values kept
 * here; the render thread gets no more frames from this run.
 */
void onFinished(void *opaque) {
    GameState *state = (GameState *)opaque;
    bool hasExtra = state->extra != nullptr && state->extra->finished != nullptr;
    if (hasExtra) {
        state->extra->finished(state->extra->opaque);
    }

    JS_FreeValue(state->ctx, state->graphics);
    JS_FreeValue(state->ctx, state->exports);
    state->graphics = JS_UNDEFINED;
    state->exports = JS_UNDEFINED;
    disconnectExchange(state->game->exchange);
}

/**
 * RunHooks::interrupt: the extra one (the debugger polls, a stop is asked).
 */
int onInterrupt(JSRuntime *runtime, void *opaque) {
    GameState *state = (GameState *)opaque;
    return state->extra->interrupt(runtime, state->extra->opaque);
}

/**
 * RunHooks::moduleLoaded: the extra one (the debugger sets its stops).
 */
void onModuleLoaded(void *opaque, const char *name) {
    GameState *state = (GameState *)opaque;
    state->extra->moduleLoaded(state->extra->opaque, name);
}

/**
 * StartFunction: the main module of the package read and run, then its
 * exports read, the object 'g' made, and load() called.
 */
bool startGame(JSContext *ctx, void *startOpaque) {
    GameState *state = (GameState *)startOpaque;

    // the main module
    if (!rt::startPackageMain(ctx, state->reader, state->hooks, &state->main)) {
        return false;
    }

    // its exports, the drawing object, then load()
    state->exports = JS_GetModuleNamespace(ctx, state->main);
    state->graphics = newGraphicsObject(ctx);
    callExport(state, "load", 0, nullptr);
    return true;
}

} // namespace

/**
 * FreeType.
 */
void openGame(Game *game) {
    game->library = nullptr;
    FT_Init_FreeType(&game->library);
}

/**
 * One run of a package.
 */
int runGamePackage(Game *game, const package::Reader *reader, const rt::Permissions *permissions,
                   int argumentCount, char **arguments, const GameRunHooks *extra) {
    GameState state = {};
    state.game = game;
    state.reader = reader;
    state.extra = extra;
    state.exports = JS_UNDEFINED;
    state.graphics = JS_UNDEFINED;

    // what the graphics and input modules work with
    defaultScene(&state.painter.scene);
    GraphicsContext context = { &state.painter, game->exchange, game->library, game->device };
    setGraphicsContext(&context);
    resetInput(&state.input, game->exchange);
    setInputState(&state.input);

    // the hooks: the game's, and through them the extra ones; an uncaught
    // exception ends the run
    rt::RunHooks hooks = {};
    hooks.opaque = &state;
    hooks.started = &onStarted;
    hooks.finished = &onFinished;
    hooks.exitOnUncaught = true;
    hooks.permissions = permissions;
    if (extra != nullptr && extra->interrupt != nullptr) {
        hooks.interrupt = &onInterrupt;
    }

    if (extra != nullptr && extra->moduleLoaded != nullptr) {
        hooks.moduleLoaded = &onModuleLoaded;
    }

    state.hooks = &hooks;

    // the run, until it ends or is stopped; its voices stop with it
    beginAudioRun();
    int exitCode = rt::runProgram(reader, &startGame, &state, &hooks, argumentCount, arguments);
    endAudioRun();
    setInputState(nullptr);
    return exitCode;
}

/**
 * FreeType: the fonts were closed by the finalizers of the runtimes.
 */
void closeGame(Game *game) {
    FT_Done_FreeType(game->library);
    game->library = nullptr;
}
