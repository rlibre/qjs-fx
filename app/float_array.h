/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Typed arrays given by a program to a native module (matrices, vectors of
// "qjsfx/math3d" and "qjsfx/graphics", the vertices of g.triangles): their
// elements read and written in place, never copied. JS thread.
#pragma once

#include "jsbind.h"

/**
 * The elements of 'value' when it is a typed array of the kind 'type'
 * (JS_TYPED_ARRAY_FLOAT32...): their first one in *data, their count in
 * *count; else false (no exception pending). They stay valid while 'value'
 * does.
 */
bool             typedArrayOf(const js::Value *value, JSTypedArrayEnum type, void **data, size_t *count);

/**
 * The floats of 'value' when it is a Float32Array of 'count' floats or more,
 * else nullptr (no exception pending). They stay valid while 'value' does.
 */
float           *floatsOf(const js::Value *value, int count);
