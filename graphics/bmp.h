/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Writing a BMP file: the captures of frames (renderer.h) and of glyph pages, to
// look at what was drawn.
#pragma once

#include <stdint.h>

/**
 * Writes rows of BGRA pixels (rows 'stride' bytes apart) to a 32-bit BMP file,
 * top row first, alpha dropped. 'swapRedBlue': the rows are RGBA. Prints the
 * path written, or why not.
 */
void             writeBmp(const char *path, const uint8_t *pixels, int width, int height, uint32_t stride,
                          bool swapRedBlue);
