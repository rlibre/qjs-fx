/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The render thread (the main one): the SDL window, the input, the GPU. Shared
// by qjsfx-run and the player (qjsfx-player). It exchanges frames and
// messages with the JS thread through frame_exchange.h: it asks for a frame,
// takes it when built, asks for the next one at once, draws and shows the one
// taken (with vsync, presenting paces everything). While no program runs, it
// shows an empty frame. A program paused in the debugger only stops the JS
// thread: the window keeps answering. The window a program asks for
// (askWindow) is applied before its first frame; text input as it wants.
#pragma once

#include <stdint.h>

#include <SDL3/SDL.h>

#include "frame_exchange.h"
#include "renderer.h"

// What the loop is told by the command line.
struct RenderOptions {
    bool               vsync;          // false: never wait for the vertical blank (the programs' vsync ignored)
    bool               msaa;           // false: 1 sample per pixel (the programs' msaa ignored)
    const char        *capturePath;    // write a frame shown to this BMP file; nullptr: none
    uint64_t           captureAt;      // the frame written
    double             seconds;        // close the window after this; 0: when it is closed
    bool               fpsAvailable;   // the fps panel may be shown (qjsfx-run only: Ctrl+Shift+F)
    bool               fps;            // shown from the start (--fps)
};

// Called once when the window is closed (or the time of 'seconds' is up):
// the program must stop and the JS thread end (finishExchange).
typedef void QuitFunction(void *opaque);

/**
 * The render loop, until the JS thread has ended (finishExchange). Closing
 * the window calls quit(quitOpaque) once.
 */
void             renderLoop(SDL_Window *window, FrameExchange *exchange, Renderer *renderer,
                            const RenderOptions *options, QuitFunction *quit, void *quitOpaque);
