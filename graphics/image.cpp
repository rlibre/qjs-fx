/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "image.h"

#include <string.h>

#include "memory.h"

/**
 * A transparent image.
 */
Image *newImage(int width, int height) {
    Image *image = (Image *)memory::allocate(sizeof(Image));
    memset(image, 0, sizeof(*image));

    size_t bytes = (size_t)width * (size_t)height * sizeof(uint32_t);
    image->pixels = (uint32_t *)memory::allocate(bytes);
    memset(image->pixels, 0, bytes);
    image->width = width;
    image->height = height;
    return image;
}

/**
 * An image of one channel, 0.
 */
Image *newChannelImage(int width, int height) {
    Image *image = (Image *)memory::allocate(sizeof(Image));
    memset(image, 0, sizeof(*image));

    size_t bytes = (size_t)width * (size_t)height;
    image->channel = (uint8_t *)memory::allocate(bytes);
    memset(image->channel, 0, bytes);
    image->width = width;
    image->height = height;
    return image;
}

/**
 * Frees an image (its pixels or its channel).
 */
void freeImage(Image *image) {
    memory::release(image->pixels);
    memory::release(image->channel);
    memory::release(image);
}

/**
 * One channel 0..1, clamped, as 0..255.
 */
static uint32_t channelByte(float value) {
    float clamped = value < 0.0f ? 0.0f : (value > 1.0f ? 1.0f : value);
    return (uint32_t)(clamped * 255.0f + 0.5f);
}

/**
 * A premultiplied RGBA8 color.
 */
uint32_t premultipliedColor(float red, float green, float blue, float alpha) {
    float clampedAlpha = alpha < 0.0f ? 0.0f : (alpha > 1.0f ? 1.0f : alpha);
    uint32_t r = channelByte(red * clampedAlpha);
    uint32_t g = channelByte(green * clampedAlpha);
    uint32_t b = channelByte(blue * clampedAlpha);
    uint32_t a = channelByte(clampedAlpha);
    return (a << 24) | (b << 16) | (g << 8) | r;
}
