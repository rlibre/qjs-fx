/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The icons of the windows: the default one, or a game's. The PNGs are
// decoded by lodepng straight to RGBA with its alpha as is (SDL wants it so;
// the images of the engine are premultiplied, which would darken the soft
// edges). The default one is made of files of qjsfx, compiled in; a game's
// comes from its package: its header is read first (its size, at most
// WINDOW_ICON_MAX_SIDE a side, square) before anything is decoded, as
// png_image.cpp does for the images of a program.

#include "window_icon.h"

#include <stdlib.h>

#include <SDL3/SDL.h>

#include "lodepng.h"

namespace {

// The most sizes of the icon given to the window.
constexpr int MAX_ICON_SIZES = 8;

// A size of the icon decoded: its pixels and its surface over them.
struct DecodedIcon {
    unsigned char     *pixels;         // RGBA, lodepng's malloc; nullptr: not decoded
    SDL_Surface       *surface;        // over 'pixels'; nullptr: none
};

/**
 * The PNG 'png' decoded into 'out' (pixels and surface); false when it
 * cannot be.
 */
bool decodeIcon(IconPng png, DecodedIcon *out) {
    out->pixels = nullptr;
    out->surface = nullptr;

    // its pixels, RGBA 8 bits
    unsigned width = 0;
    unsigned height = 0;
    unsigned failure = lodepng_decode32(&out->pixels, &width, &height, png.bytes, png.size);
    if (failure != 0) {
        return false;
    }

    // a surface over them (SDL_SetWindowIcon copies it)
    int pitch = (int)width * 4;
    out->surface = SDL_CreateSurfaceFrom((int)width, (int)height, SDL_PIXELFORMAT_RGBA32, out->pixels, pitch);
    return out->surface != nullptr;
}

/**
 * Frees what decodeIcon made.
 */
void freeIcon(DecodedIcon *icon) {
    SDL_DestroySurface(icon->surface);
    free(icon->pixels);
}

} // namespace

/**
 * True when the PNG 'png' says it is a square of at most
 * WINDOW_ICON_MAX_SIDE pixels (its header only).
 */
static bool isIconSized(const uint8_t *png, size_t size) {
    LodePNGState state;
    lodepng_state_init(&state);
    unsigned width = 0;
    unsigned height = 0;
    unsigned failure = lodepng_inspect(&width, &height, &state, png, size);
    lodepng_state_cleanup(&state);

    bool square = width == height && width > 0;
    return failure == 0 && square && width <= WINDOW_ICON_MAX_SIDE;
}

/**
 * The largest size given to the window, the others as its alternate images.
 */
void setDefaultWindowIcon(SDL_Window *window) {
    // each size decoded; the largest first
    DecodedIcon icons[MAX_ICON_SIZES] = {};
    int count = DEFAULT_ICON_PNG_COUNT < MAX_ICON_SIZES ? DEFAULT_ICON_PNG_COUNT : MAX_ICON_SIZES;
    bool decoded = count > 0;
    for (int i = 0; i < count; i++) {
        decoded = decodeIcon(DEFAULT_ICON_PNGS[i], &icons[i]) && decoded;
    }

    // the largest with the others as alternates, given to the window
    if (decoded) {
        for (int i = 1; i < count; i++) {
            SDL_AddSurfaceAlternateImage(icons[0].surface, icons[i].surface);
        }

        SDL_SetWindowIcon(window, icons[0].surface);
    }

    // SDL keeps its own copy
    for (int i = 0; i < count; i++) {
        freeIcon(&icons[i]);
    }
}

/**
 * The game's PNG checked, decoded and given to the window.
 */
bool setWindowIconPng(SDL_Window *window, const uint8_t *png, size_t size) {
    // its header first: a square, not too large
    if (!isIconSized(png, size)) {
        return false;
    }

    // decoded, given (SDL keeps its own copy), freed
    DecodedIcon icon;
    bool decoded = decodeIcon(IconPng{ png, size }, &icon);
    if (decoded) {
        SDL_SetWindowIcon(window, icon.surface);
    }

    freeIcon(&icon);
    return decoded;
}
