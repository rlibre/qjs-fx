/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Why the checks below (security state of lodepng read on 2026-12-05, see
// .claude/notes/dependencies.md): PNG decoders have had many holes, and a
// game may decode a PNG it did not make (read with sys/fs). So:
// - lodepng is built as a decoder only (premake5.lua: no encoder, no file
//   functions, no ancillary chunks: text, ICC profiles and the like are
//   skipped, not parsed); lodepng_util.cpp, where CVE-2026-112020 is, is not
//   built at all;
// - the header is read first (lodepng_inspect: size, color type, bit depth):
//   a side of 0 or above IMAGE_MAX_SIDE is refused before anything is
//   decoded;
// - 16 bits per channel is refused: a crash with such images was reported to
//   lodepng (issue #227, 2026-03) and neither reproduced nor ruled out here.
//   PNGs for games are 8 bits per channel.
// lodepng keeps its own allocations (malloc): a crafted file must give an
// error, never the fatal end of memory::allocate.

#include "png_image.h"

#include <stdio.h>
#include <stdlib.h>

#include "lodepng.h"

/**
 * Decodes a PNG file into a new image.
 */
Image *decodePngImage(const uint8_t *data, size_t size, char *error, size_t errorSize) {
    // its header: the size, the color type and the bit depth
    LodePNGState state;
    lodepng_state_init(&state);

    unsigned width = 0;
    unsigned height = 0;
    unsigned failure = lodepng_inspect(&width, &height, &state, data, size);
    if (failure != 0) {
        snprintf(error, errorSize, "not a valid PNG: %s", lodepng_error_text(failure));
        lodepng_state_cleanup(&state);
        return nullptr;
    }

    // what is not decoded (see the top of this file)
    bool sizeValid = width >= 1 && height >= 1 && width <= IMAGE_MAX_SIDE && height <= IMAGE_MAX_SIDE;
    if (!sizeValid) {
        snprintf(error, errorSize, "a PNG of %u x %u pixels, the size must be 1 to %d pixels a side", width, height,
                 IMAGE_MAX_SIDE);
        lodepng_state_cleanup(&state);
        return nullptr;
    }

    bool sixteenBits = state.info_png.color.bitdepth > 8;
    if (sixteenBits) {
        snprintf(error, errorSize, "a PNG of 16 bits per channel is not read, save it with 8 bits per channel");
        lodepng_state_cleanup(&state);
        return nullptr;
    }

    // decode it as RGBA, 8 bits per channel, whatever its own color type
    state.info_raw.colortype = LCT_RGBA;
    state.info_raw.bitdepth = 8;

    unsigned char *rgba = nullptr;
    failure = lodepng_decode(&rgba, &width, &height, &state, data, size);
    lodepng_state_cleanup(&state);

    if (failure != 0) {
        snprintf(error, errorSize, "not a valid PNG: %s", lodepng_error_text(failure));
        free(rgba);
        return nullptr;
    }

    // the image, its pixels premultiplied by their alpha
    Image *image = newImage((int)width, (int)height);
    size_t pixelCount = (size_t)width * (size_t)height;

    for (size_t i = 0; i < pixelCount; i++) {
        const unsigned char *pixel = rgba + i * 4;
        float alpha = (float)pixel[3] / 255.0f;
        image->pixels[i] = premultipliedColor(pixel[0] / 255.0f, pixel[1] / 255.0f, pixel[2] / 255.0f, alpha);
    }

    free(rgba);
    return image;
}
