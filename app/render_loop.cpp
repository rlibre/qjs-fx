/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "render_loop.h"

#include <ctype.h>
#include <string.h>

#include "camera_module.h"
#include "fps_panel.h"
#include "memory.h"
#include "window_icon.h"

// Background of the empty frame shown while no program runs.
static const float IDLE_GREY = 0.08f;

/**
 * A name of SDL into 'out' (KEY_NAME_SIZE bytes), in lower case.
 */
static void lowerName(const char *name, char *out) {
    size_t i = 0;

    while (name[i] != '\0' && i + 1 < (size_t)KEY_NAME_SIZE) {
        out[i] = (char)tolower((unsigned char)name[i]);
        i++;
    }

    out[i] = '\0';
}

/**
 * Posts a key to the JS loop: its name by layout and by position, in lower
 * case, and whether it is the automatic repeat of a key held.
 */
static void postKey(FrameExchange *exchange, int kind, const SDL_KeyboardEvent *key) {
    KeyEvent *event = (KeyEvent *)memory::allocate(sizeof(KeyEvent));
    lowerName(SDL_GetKeyName(key->key), event->key);
    lowerName(SDL_GetScancodeName(key->scancode), event->scancode);
    event->repeat = key->repeat;
    postToGame(exchange, kind, event, sizeof(KeyEvent));
}

/**
 * Posts a turn of the wheel: to the right and away from the user (SDL gives
 * the other way when the system flips it).
 */
static void postWheel(FrameExchange *exchange, const SDL_MouseWheelEvent *wheel) {
    float sign = wheel->direction == SDL_MOUSEWHEEL_FLIPPED ? -1.0f : 1.0f;
    WheelEvent *event = (WheelEvent *)memory::allocate(sizeof(WheelEvent));
    event->dx = wheel->x * sign;
    event->dy = wheel->y * sign;
    postToGame(exchange, MESSAGE_WHEEL, event, sizeof(WheelEvent));
}

/**
 * Posts the text typed (UTF-8).
 */
static void postText(FrameExchange *exchange, const char *text) {
    size_t length = strlen(text);
    char *copy = memory::copyText(text, length);
    postToGame(exchange, MESSAGE_TEXT, copy, length + 1);
}

/**
 * Posts a mouse event: SDL's buttons (1 left, 2 middle, 3 right) as the
 * program sees them (1 left, 2 right, 3 middle).
 */
static void postMouse(FrameExchange *exchange, int kind, float x, float y, int sdlButton) {
    MouseEvent *event = (MouseEvent *)memory::allocate(sizeof(MouseEvent));
    event->x = x;
    event->y = y;
    event->button = sdlButton == SDL_BUTTON_RIGHT ? 2 : (sdlButton == SDL_BUTTON_MIDDLE ? 3 : sdlButton);
    postToGame(exchange, kind, event, sizeof(MouseEvent));
}

/**
 * SDL's clipboard text, copied for the JS thread (getClipboard reads it
 * without waiting for this thread).
 */
static void readClipboard(FrameExchange *exchange) {
    char *text = SDL_GetClipboardText();
    storeClipboardText(exchange, text != nullptr ? text : "");
    SDL_free(text);
}

/**
 * True for Ctrl+Shift+F, the key that shows or hides the fps panel (down or
 * up: neither goes to the program).
 */
static bool isFpsKey(const SDL_KeyboardEvent *key) {
    bool control = (key->mod & SDL_KMOD_CTRL) != 0;
    bool shift = (key->mod & SDL_KMOD_SHIFT) != 0;
    return control && shift && key->key == SDLK_F;
}

/**
 * Handles the window's events: input posted to the JS loop, a new size given
 * to the renderer, the clipboard read again when it changed or the window
 * comes back to the front, a camera unplugged told to qjsfx/camera;
 * Ctrl+Shift+F shows or hides 'panel' (nullptr: none). True when the window
 * was closed.
 */
static bool handleEvents(FrameExchange *exchange, Renderer *renderer, FpsPanel *panel) {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_QUIT: {
                return true;
            }
            case SDL_EVENT_KEY_DOWN: {
                if (panel != nullptr && isFpsKey(&event.key)) {
                    panel->shown = event.key.repeat ? panel->shown : !panel->shown;
                    break;
                }

                postKey(exchange, MESSAGE_KEY_DOWN, &event.key);
                break;
            }
            case SDL_EVENT_KEY_UP: {
                if (panel != nullptr && isFpsKey(&event.key)) {
                    break;
                }

                postKey(exchange, MESSAGE_KEY_UP, &event.key);
                break;
            }
            case SDL_EVENT_MOUSE_WHEEL: {
                postWheel(exchange, &event.wheel);
                break;
            }
            case SDL_EVENT_TEXT_INPUT: {
                postText(exchange, event.text.text);
                break;
            }
            case SDL_EVENT_MOUSE_BUTTON_DOWN: {
                postMouse(exchange, MESSAGE_MOUSE_DOWN, event.button.x, event.button.y, event.button.button);
                break;
            }
            case SDL_EVENT_MOUSE_BUTTON_UP: {
                postMouse(exchange, MESSAGE_MOUSE_UP, event.button.x, event.button.y, event.button.button);
                break;
            }
            case SDL_EVENT_MOUSE_MOTION: {
                postMouse(exchange, MESSAGE_MOUSE_MOVE, event.motion.x, event.motion.y, 0);
                break;
            }
            case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED: {
                resizeRenderer(renderer, event.window.data1, event.window.data2);
                break;
            }
            case SDL_EVENT_CLIPBOARD_UPDATE:
            case SDL_EVENT_WINDOW_FOCUS_GAINED: {
                readClipboard(exchange);
                break;
            }
            case SDL_EVENT_CAMERA_DEVICE_REMOVED: {
                cameraRemoved(event.cdevice.which);
                break;
            }
            default: {
                break;
            }
        }
    }

    return false;
}

/**
 * Asks the JS thread for a frame: the time since the previous request, the
 * window's size and display scale (user, 2026-12-07: the screen's PPP; it
 * changes when the window moves to another screen). False while no program
 * runs; *askedRun receives the run it was asked of.
 */
static bool requestFrame(FrameExchange *exchange, SDL_Window *window, const Renderer *renderer,
                         uint64_t *lastRequest, uint64_t *askedRun) {
    uint64_t now = SDL_GetTicksNS();
    FrameRequest *request = (FrameRequest *)memory::allocate(sizeof(FrameRequest));
    request->dt = *lastRequest == 0 ? 0.0 : (double)(now - *lastRequest) / 1e9;
    request->width = renderer->width;
    request->height = renderer->height;

    // the display scale; 1 when SDL cannot tell (it gives 0)
    float scale = SDL_GetWindowDisplayScale(window);
    request->pixelRatio = scale > 0.0f ? scale : 1.0f;

    bool posted = postToGame(exchange, MESSAGE_FRAME, request, sizeof(FrameRequest), askedRun);

    if (posted) {
        *lastRequest = now;
    }

    return posted;
}

/**
 * The window a program asks for: title, resizable, fullscreen on the whole
 * screen (borderless, at its resolution) or the size asked (centered again
 * on the screen when the size changes), the vsync (unless --no-vsync forces
 * it off) and the samples per pixel (unless --no-msaa forces 1).
 */
static void applyWindow(SDL_Window *window, Renderer *renderer, const WindowSettings *settings,
                 const RenderOptions *options) {
    SDL_SetWindowTitle(window, settings->title);
    SDL_SetWindowResizable(window, settings->resizable);

    // the whole screen, without a change of mode (the mode null: "desktop"),
    // or a window of the size asked
    if (settings->fullscreen) {
        SDL_SetWindowFullscreenMode(window, nullptr);
        SDL_SetWindowFullscreen(window, true);
    } else {
        // the size, and the window centered again when it changes (a window
        // of the same size stays where it is: the user may have moved it)
        SDL_SetWindowFullscreen(window, false);
        int width = 0;
        int height = 0;
        SDL_GetWindowSize(window, &width, &height);
        bool resized = width != settings->width || height != settings->height;
        SDL_SetWindowSize(window, settings->width, settings->height);
        if (resized) {
            SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
        }
    }

    // the vsync, when the command line does not force it off
    bool vsync = settings->vsync && options->vsync;
    bool isVsync = renderer->presentMode == WGPUPresentMode_Fifo;
    if (vsync != isVsync) {
        setRendererVsync(renderer, vsync);
    }

    // the samples per pixel, when the command line does not force 1
    int samples = options->msaa ? settings->msaa : 1;
    setRendererSamples(renderer, samples);

    // shown, if it was not (the player's window waits hidden for this)
    SDL_ShowWindow(window);
}

/**
 * Tells the programs (sys/info) how the frames are shown: the renderer's
 * present mode, the refresh rate of the window's screen.
 */
static void publishDisplay(FrameExchange *exchange, SDL_Window *window, const Renderer *renderer) {
    // the screen's mode; 0 Hz when SDL cannot tell
    SDL_DisplayID display = SDL_GetDisplayForWindow(window);
    const SDL_DisplayMode *mode = display != 0 ? SDL_GetCurrentDisplayMode(display) : nullptr;
    float refreshRate = mode != nullptr ? mode->refresh_rate : 0.0f;
    setDisplayShown(exchange, (int)renderer->presentMode, refreshRate);
}

/**
 * The icon a program asks for (a PNG; nullptr: none): its own, or qjsfx's
 * when it has none or when its PNG cannot be decoded (qjsfx-run keeps its
 * window from a program to the next).
 */
static void applyWindowIcon(SDL_Window *window, const uint8_t *iconPng, size_t iconSize) {
    bool ownIcon = iconPng != nullptr && setWindowIconPng(window, iconPng, iconSize);
    if (!ownIcon) {
        setDefaultWindowIcon(window);
    }
}

// The render loop's view of the runs.
struct RenderState {
    uint64_t           startTicks;     // when the loop started (--seconds)
    uint64_t           lastRequest;    // when the last frame was asked for; 0: none in this run
    uint64_t           askedRun;       // the run the last frame was asked of
    bool               frameAsked;     // a frame of that run is asked for and not taken yet: never two
                                       // asked of one run (the JS thread would build into the frame drawn)
    bool               quitAsked;      // the window was closed: the JS thread is ending
    bool               textInput;      // SDL's text input is started
    MouseCursor        cursor;         // the cursor shown
    bool               mouseConfined;  // the mouse is grabbed by the window
    bool               lowLatency;     // the program's window asks each frame once the previous one is drawn
    SDL_Cursor        *cursors[CURSOR_COUNT];  // SDL's system cursors, made at the first use; nullptr: not yet
    uint64_t           lastIdle;       // when the empty frame was last shown (ticks, ns)
    Frame              idle;           // the empty frame
    uint64_t           lastDrawBegin;  // when the last frame drawn began to be drawn (ticks, ns); 0: none
    uint64_t           lastDrawnRun;   // the run that frame came from
};

/**
 * No program runs: the images of the last one are freed (no frame of it is
 * left to draw), and the empty frame is shown, at most 60 times a second.
 */
static void showIdle(FrameExchange *exchange, Renderer *renderer, RenderState *state) {
    freeRetired(exchange, 0, true);

    uint64_t now = SDL_GetTicksNS();
    bool due = now - state->lastIdle >= 16000000;
    bool isMinimized = renderer->width <= 0 || renderer->height <= 0;
    if (!due || isMinimized) {
        return;
    }

    state->lastIdle = now;
    beginFrame(&state->idle, renderer->width, renderer->height);
    state->idle.clearRed = IDLE_GREY;
    state->idle.clearGreen = IDLE_GREY;
    state->idle.clearBlue = IDLE_GREY;
    drawFrame(renderer, &state->idle, nullptr, nullptr);
}

/**
 * Draws and shows 'frame' of the run 'run' (also written to 'capturePath'
 * unless nullptr), timed: its times recorded for frameTimes().
 */
static void drawTimedFrame(FrameExchange *exchange, Renderer *renderer, const Frame *frame, const char *capturePath,
                           uint64_t run, RenderState *state) {
    // the drawing, timed (the wait for the GPU or the vertical blank
    // included: drawFrame presents), its parts by drawFrame
    DrawTimes parts = {};
    uint64_t begin = SDL_GetTicksNS();
    drawFrame(renderer, frame, capturePath, &parts);
    uint64_t end = SDL_GetTicksNS();

    // the time since the previous frame of this run began to be drawn; none
    // for its first
    bool hasPrevious = state->lastDrawBegin != 0 && state->lastDrawnRun == run;
    double intervalMs = hasPrevious ? (double)(begin - state->lastDrawBegin) / 1e6 : 0.0;
    state->lastDrawBegin = begin;
    state->lastDrawnRun = run;

    // recorded for the program
    FrameTiming timing = {};
    timing.number = frame->number;
    timing.intervalMs = intervalMs;
    timing.jsMs = frame->jsMilliseconds;
    timing.renderMs = (double)(end - begin) / 1e6;
    timing.acquireMs = parts.acquireMs;
    timing.uploadMs = parts.uploadMs;
    timing.encodeMs = parts.encodeMs;
    timing.presentMs = parts.presentMs;
    timing.batches = frame->batchCount;
    recordFrameTiming(exchange, &timing);
}

/**
 * Shows the mouse cursor 'wanted', when it is not the one shown: SDL's
 * system cursor of that kind, made at its first use; "none" hides it.
 */
static void showCursor(RenderState *state, MouseCursor wanted) {
    if (wanted == state->cursor) {
        return;
    }

    // "none": hidden
    if (wanted == CURSOR_NONE) {
        SDL_HideCursor();
        state->cursor = wanted;
        return;
    }

    // shown again after "none"
    if (state->cursor == CURSOR_NONE) {
        SDL_ShowCursor();
    }

    // SDL's kind of each of our cursors (none for "none": hidden above)
    static const SDL_SystemCursor KINDS[CURSOR_COUNT] = {
        SDL_SYSTEM_CURSOR_DEFAULT, SDL_SYSTEM_CURSOR_POINTER, SDL_SYSTEM_CURSOR_TEXT, SDL_SYSTEM_CURSOR_DEFAULT,
    };

    // made once, then shown (none made: the one shown stays)
    if (state->cursors[wanted] == nullptr) {
        state->cursors[wanted] = SDL_CreateSystemCursor(KINDS[wanted]);
    }

    if (state->cursors[wanted] != nullptr) {
        SDL_SetCursor(state->cursors[wanted]);
        state->cursor = wanted;
    }
}

/**
 * The render loop, until the JS thread has ended (after the window was
 * closed, or the time of --seconds).
 */
void renderLoop(SDL_Window *window, FrameExchange *exchange, Renderer *renderer, const RenderOptions *options,
                QuitFunction *quit, void *quitOpaque) {
    RenderState state = {};
    state.startTicks = SDL_GetTicksNS();
    FpsPanel panel = {};
    panel.shown = options->fpsAvailable && options->fps;
    initFrame(&state.idle);
    readClipboard(exchange);
    publishDisplay(exchange, window, renderer);
    bool finished = false;

    while (!finished) {
        // "lowLatency" (user, 2026-12-07): the wait for the screen FIRST (the
        // surface's texture taken ahead waits for the vertical blank), then
        // the events read and the frame asked with them, drawn into that
        // texture at once: shown at the next vertical blank. Not while a
        // frame is asked already, nor minimized.
        bool hidden = renderer->width <= 0 || renderer->height <= 0;
        bool waitsFirst = state.lowLatency && !state.frameAsked && !hidden;
        if (waitsFirst) {
            acquireSurface(renderer);
        }

        // the window's events; closing it (or the time of 'seconds') ends
        // everything: the running program stops, the JS thread ends
        bool closed = handleEvents(exchange, renderer, options->fpsAvailable ? &panel : nullptr);
        double elapsed = (double)(SDL_GetTicksNS() - state.startTicks) / 1e9;
        bool timeIsUp = options->seconds > 0 && elapsed >= options->seconds;
        bool quitNow = (closed || timeIsUp) && !state.quitAsked;
        if (quitNow) {
            state.quitAsked = true;
            quit(quitOpaque);
        }

        // the window a program starting asks for, before its first frame
        WindowSettings settings;
        uint8_t *iconPng = nullptr;
        size_t iconSize = 0;
        if (takeWindowRequest(exchange, &settings, &iconPng, &iconSize)) {
            applyWindow(window, renderer, &settings, options);
            publishDisplay(exchange, window, renderer);
            applyWindowIcon(window, iconPng, iconSize);
            memory::release(iconPng);
            state.lowLatency = settings.lowLatency;
        }

        // the text the program put in the clipboard (setClipboard)
        char *clipboard = takeClipboardToSet(exchange);
        if (clipboard != nullptr) {
            SDL_SetClipboardText(clipboard);
            memory::release(clipboard);
        }

        // SDL's text input as the program wants it (startTextInput)
        bool textWanted = textInputWanted(exchange);
        if (textWanted != state.textInput) {
            state.textInput = textWanted;
            if (textWanted) {
                SDL_StartTextInput(window);
            } else {
                SDL_StopTextInput(window);
            }
        }

        // the mouse cursor the program wants (setCursor), the mouse kept in
        // the window or not (setMouseConfined; SDL lets it go while the
        // window has no focus)
        showCursor(&state, mouseCursorWanted(exchange));
        bool confined = mouseConfinedWanted(exchange);
        if (confined != state.mouseConfined) {
            SDL_SetWindowMouseGrab(window, confined);
            state.mouseConfined = confined;
        }

        // a run with no frame asked of it (a new one, whose first frame is
        // asked for: one asked of the run before does not count)
        uint64_t run = 0;
        bool connected = programConnected(exchange, &run);
        bool askedOfThisRun = state.frameAsked && state.askedRun == run;
        if (connected && !askedOfThisRun && !state.quitAsked) {
            if (state.askedRun != run) {
                state.lastRequest = 0;
            }

            state.frameAsked = requestFrame(exchange, window, renderer, &state.lastRequest, &state.askedRun);
        }

        // no frame built: the empty frame while no program runs
        int ready = takeReadyFrame(exchange, 2, &finished);
        if (ready < 0) {
            if (!connected) {
                showIdle(exchange, renderer, &state);
            }

            continue;
        }

        // a frame built: the next one asked for at once (the JS builds it
        // while this one is drawn), then this one drawn and shown (minimized:
        // not drawn); its retired images freed. With "lowLatency" (user,
        // 2026-12-07: the flippers felt late): asked for only at the next
        // turn, after the events read then, so that it holds the newest input
        // (a frame less of delay; the JS and the drawing no longer overlap)
        bool asksNow = !state.quitAsked && !state.lowLatency;
        state.frameAsked = asksNow
                           && requestFrame(exchange, window, renderer, &state.lastRequest, &state.askedRun);

        Frame *frame = &exchange->frames[ready];
        bool isMinimized = renderer->width <= 0 || renderer->height <= 0;
        recordFpsFrame(&panel, SDL_GetTicksNS(), frame->jsMilliseconds);
        if (panel.shown && !isMinimized) {
            drawFpsPanel(&panel, frame, renderer->width);
        }

        if (!isMinimized) {
            bool captureNow = options->capturePath != nullptr && frame->number == options->captureAt;
            drawTimedFrame(exchange, renderer, frame, captureNow ? options->capturePath : nullptr, run, &state);
        }

        freeRetired(exchange, frame->number, false);
    }

    // the cursors made
    for (int i = 0; i < CURSOR_COUNT; i++) {
        if (state.cursors[i] != nullptr) {
            SDL_DestroyCursor(state.cursors[i]);
        }
    }

    freeFrame(&state.idle);
}

