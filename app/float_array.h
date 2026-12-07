/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Float32Arrays given by a program to a native module (matrices, vectors of
// "qjsfx/math3d" and "qjsfx/graphics"): their floats read and written in
// place, never copied. JS thread.
#pragma once

#include "jsbind.h"

/**
 * The floats of 'value' when it is a Float32Array of 'count' floats or more,
 * else nullptr (no exception pending). They stay valid while 'value' does.
 */
float           *floatsOf(const js::Value *value, int count);
