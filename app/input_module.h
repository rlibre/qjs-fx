/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The state of the input as the program sees it, and the native module
// "qjsfx/input" that reads it (API agreed by the user, 2026-12-05):
//   import { isKeyDown, isScancodeDown, isMouseDown, mouseX, mouseY,
//            startTextInput, stopTextInput } from "qjsfx/input";
//   isKeyDown(...names)        true if one of these keys is down (names as
//                              keypressed gives them: the keyboard's layout)
//   isScancodeDown(...names)   the same by position (named as on QWERTY)
//   isMouseDown(button)        1 left, 2 right, 3 middle
//   mouseX(), mouseY()         pixels from the top left of the window
//   startTextInput(), stopTextInput()   textinput(text) is called between
//   setCursor(name)            the mouse cursor: "default", "pointer", "text",
//                              "none" (hidden)
//                              (CSS's names; user, 2026-12-07)
//   setMouseConfined(confined) the mouse kept in the window (a game's;
//                              user, 2026-12-07)
// The state is kept on the JS thread from the same messages the program's
// callbacks get (game.cpp updates it before calling them): what isKeyDown()
// says matches what the program was told. A new state for each run.
#pragma once

#include "frame_exchange.h"

// Keys held at once that are remembered (more are ignored).
constexpr int INPUT_MAX_KEYS = 16;

// The input of a run.
struct InputState {
    char               keys[INPUT_MAX_KEYS][KEY_NAME_SIZE];       // the keys down, by layout name
    int                keyCount;                                  // how many
    char               scancodes[INPUT_MAX_KEYS][KEY_NAME_SIZE];  // the same keys, by position
    int                mouseButtons;                              // bit (button - 1) set while down
    float              mouseX;                                    // pixels from the top left of the window
    float              mouseY;
    FrameExchange     *exchange;                                  // where text input is asked for; borrowed
};

/**
 * An empty state (nothing down, the mouse at 0, 0) for a run.
 */
void             resetInput(InputState *state, FrameExchange *exchange);

/**
 * The state the module reads from now (set before each run; JS thread).
 */
void             setInputState(InputState *state);

/**
 * A key went down or up.
 */
void             inputKey(InputState *state, const KeyEvent *event, bool down);

/**
 * The mouse moved, or a button went down or up (button 0: a move).
 */
void             inputMouse(InputState *state, const MouseEvent *event, bool down);

/**
 * Registers the native module "qjsfx/input" (before any program runs).
 */
void             registerInputModule();
