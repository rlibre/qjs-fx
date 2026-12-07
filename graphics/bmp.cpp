/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "bmp.h"

#include <stdio.h>
#include <string.h>

#include "memory.h"

/**
 * Writes a little-endian number of 'bytes' bytes into 'out'.
 */
static void putLittleEndian(uint8_t *out, uint32_t value, int bytes) {
    for (int i = 0; i < bytes; i++) {
        out[i] = (uint8_t)(value >> (8 * i));
    }
}

/**
 * Writes rows of BGRA pixels to a BMP.
 */
void writeBmp(const char *path, const uint8_t *pixels, int width, int height, uint32_t stride, bool swapRedBlue) {
    FILE *file = fopen(path, "wb");
    if (file == nullptr) {
        printf("cannot write %s\n", path);
        return;
    }

    // headers: file (14 bytes) and BITMAPINFOHEADER (40); a negative height is top-down
    uint32_t rowBytes = (uint32_t)width * 4;
    uint8_t header[54] = { 'B', 'M' };
    putLittleEndian(header + 2, 54 + rowBytes * (uint32_t)height, 4);
    putLittleEndian(header + 10, 54, 4);
    putLittleEndian(header + 14, 40, 4);
    putLittleEndian(header + 18, (uint32_t)width, 4);
    putLittleEndian(header + 22, (uint32_t)(-height), 4);
    putLittleEndian(header + 26, 1, 2);
    putLittleEndian(header + 28, 32, 2);
    fwrite(header, 1, sizeof(header), file);

    // the rows, in BGRA, alpha forced opaque
    uint8_t *row = (uint8_t *)memory::allocate(rowBytes);

    for (int y = 0; y < height; y++) {
        memcpy(row, pixels + (size_t)y * stride, rowBytes);

        for (int x = 0; x < width; x++) {
            uint8_t *pixel = row + x * 4;
            if (swapRedBlue) {
                uint8_t red = pixel[0];
                pixel[0] = pixel[2];
                pixel[2] = red;
            }

            pixel[3] = 255;
        }

        fwrite(row, 1, rowBytes, file);
    }

    memory::release(row);
    fclose(file);
    printf("capture written: %s\n", path);
}

