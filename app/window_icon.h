/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The default icon of the windows of qjsfx-run and of the player (the title
// bar, the taskbar): a "q" and a spark (app/resources/qjsfx.svg). Its
// sizes are PNG files compiled in (default_icon_png.cpp, written by
// tools/make-icon.ps1). The icon of the executable files is apart: a
// resource (app/resources/qjsfx.rc).
#pragma once

#include <stddef.h>
#include <stdint.h>

struct SDL_Window;

// A PNG file in memory.
struct IconPng {
    const uint8_t     *bytes;          // the file, static
    size_t             size;           // bytes
};

// The sizes of the default icon, the largest first (default_icon_png.cpp).
extern const IconPng DEFAULT_ICON_PNGS[];
extern const int     DEFAULT_ICON_PNG_COUNT;

/**
 * Gives 'window' the default icon, every size (SDL picks the one the system
 * wants). Nothing changes when a size cannot be decoded. Main thread.
 */
void             setDefaultWindowIcon(SDL_Window *window);

/**
 * Gives 'window' the icon of a game: the PNG 'png' of 'size' bytes (from its
 * package: a square of at most WINDOW_ICON_MAX_SIDE pixels, checked again
 * before it is decoded). False, nothing changed, when it is not one. Main
 * thread.
 */
bool             setWindowIconPng(SDL_Window *window, const uint8_t *png, size_t size);

// The largest side of a game's icon, pixels (as the tool checks it:
// tool/js/icon.js).
constexpr unsigned WINDOW_ICON_MAX_SIDE = 256;
