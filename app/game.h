/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The JS thread: runs the program (the main module of its package, from its
// bytecode) in qjsx's runtime, and calls the functions its main module
// EXPORTS, in LÖVE's manner but with qjsfx's own names:
//   load()                      once, after the main module ran
//   update(dt)                  each frame, dt in seconds
//   draw(g)                     each frame, after update: g draws (graphics_module.h)
//   keypressed(key, scancode, repeat), keyreleased(key, scancode)
//                               key: by the keyboard's layout, lower case ("a", "space", "escape");
//                               scancode: by position, named as on QWERTY; repeat: a key held
//   mousepressed(x, y, button), mousereleased(x, y, button)  button: 1 left, 2 right, 3 middle
//   mousemoved(x, y)
//   wheelmoved(dx, dy)          to the right, away from the user (notches)
//   textinput(text)             the text typed, between startTextInput() / stopTextInput()
// The state of the input at any time: qjsfx/input (input_module.h).
// Each is optional. The frames come from the render thread as messages of
// the loop (frame_exchange.h). The JS thread runs one program after another
// (game_runner.h): openGame() once, runGamePackage() for each run,
// closeGame() at the end.
#pragma once

#include <ft2build.h>
#include <freetype/freetype.h>

#include "font.h"
#include "frame_exchange.h"
#include "package.h"
#include "permissions.h"
#include "program.h"

// What the JS thread works with, from one run to the next.
struct Game {
    FrameExchange     *exchange;       // shared with the render thread; borrowed
    FT_Library         library;        // FreeType, made by openGame()
    WGPUDevice         device;         // the GPU's, borrowed: the program's shaders are compiled on the JS thread
};

// What a run adds to the hooks of the game (the debugger's, game_runner.cpp);
// any of them may be null. Each gets 'opaque'.
struct GameRunHooks {
    void              *opaque;                                  // given to each hook
    void             (*started)(void *opaque, rt::Loop *loop);  // the loop exists, after the game's own set-up
    void             (*finished)(void *opaque);                 // the loop has ended, before the game frees its values
    int              (*interrupt)(JSRuntime *runtime, void *opaque);  // the interrupt handler of the runtime
    void             (*moduleLoaded)(void *opaque, const char *name); // a module of the package read, not evaluated
};

/**
 * JS thread, once: FreeType.
 */
void             openGame(Game *game);

/**
 * JS thread: runs the package 'reader' (read in place) until it ends or is
 * stopped, with 'permissions' and process.argv = 'arguments'. The render
 * thread gets its frames while it runs (connectExchange / disconnectExchange).
 * Returns its exit code.
 */
int              runGamePackage(Game *game, const package::Reader *reader, const rt::Permissions *permissions,
                                int argumentCount, char **arguments, const GameRunHooks *extra);

/**
 * JS thread, at the end: FreeType.
 */
void             closeGame(Game *game);
