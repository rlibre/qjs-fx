/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// 4 x 4 matrices of floats, column-major (as WebGPU, WGSL and glTF have
// them): element (row, column) at [column * 4 + row]. Shared by the module
// "qjsfx/math3d" and the 3D renderer. Every 'out' may be one of the inputs.
#pragma once

// Floats of a matrix.
constexpr int MATRIX_FLOATS = 16;

/**
 * The identity.
 */
void             matrixIdentity(float *out);

/**
 * out = a x b (b applied first).
 */
void             matrixMultiply(float *out, const float *a, const float *b);

/**
 * out = a x the rotation of 'angle' radians about the axis 'axis' (0 x, 1 y, 2 z).
 */
void             matrixRotate(float *out, const float *a, double angle, int axis);

/**
 * The inverse of 'a' into out; false (out unchanged) when it has none.
 */
bool             matrixInvert(float *out, const float *a);

/**
 * What turns the normals with 'm': the inverse transpose of its 3 x 3 part,
 * up to a positive factor (the normals are made of length 1 after it), as
 * three columns of 4 floats (WGSL's layout of a mat3x3 in a uniform): 12
 * floats into out.
 */
void             matrixNormals(float *out, const float *m);
