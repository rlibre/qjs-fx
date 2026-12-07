/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Images decoded from PNG files, by lodepng (3rdparty, decoder only). A PNG
// may come from anywhere: its size is checked before anything is decoded,
// and what lodepng is not trusted with is refused (see png_image.cpp).
#pragma once

#include <stddef.h>
#include <stdint.h>

#include "image.h"

// The largest side of an image, pixels (newImage() of every kind).
constexpr int IMAGE_MAX_SIDE = 16384;

/**
 * Decodes the PNG file held in 'data' ('size' bytes) into a new image.
 * Returns nullptr on failure, with a message in 'error' (at most
 * 'errorSize' bytes, always ended). Any thread.
 */
Image           *decodePngImage(const uint8_t *data, size_t size, char *error, size_t errorSize);
