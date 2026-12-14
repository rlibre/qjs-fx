/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// What qjsfx-run and the player read of the manifest of a package
// themselves (the runtime reads the rest: program.cpp).
#pragma once

#include <stddef.h>

#include <stdint.h>

#include "frame_exchange.h"
#include "package.h"

// The icon of a game, in its package ("icon" of qjsfx.json: a PNG).
struct PackageIcon {
    const uint8_t     *png;            // borrowed from the package; nullptr: none (qjsfx's)
    size_t             size;           // bytes
};

/**
 * The build id of the package 'reader' into 'buildId' ('size' bytes, always
 * ended; "" when the manifest does not say), the window it asks for into
 * *window (the defaults for what it does not say) and its icon into *icon
 * (nullptr: not wanted). Parsed in a short-lived runtime.
 */
void             readManifest(const package::Reader *reader, char *buildId, size_t size, WindowSettings *window,
                              PackageIcon *icon);
