/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "matrix.h"

#include <math.h>
#include <string.h>

/**
 * The identity.
 */
void matrixIdentity(float *out) {
    memset(out, 0, MATRIX_FLOATS * sizeof(float));
    out[0] = 1.0f;
    out[5] = 1.0f;
    out[10] = 1.0f;
    out[15] = 1.0f;
}

/**
 * out = a x b, computed aside (out may be a or b).
 */
void matrixMultiply(float *out, const float *a, const float *b) {
    float product[MATRIX_FLOATS];

    for (int column = 0; column < 4; column++) {
        for (int row = 0; row < 4; row++) {
            float sum = 0.0f;
            for (int k = 0; k < 4; k++) {
                sum += a[k * 4 + row] * b[column * 4 + k];
            }

            product[column * 4 + row] = sum;
        }
    }

    memcpy(out, product, sizeof(product));
}

/**
 * out = a x a rotation about one axis.
 */
void matrixRotate(float *out, const float *a, double angle, int axis) {
    // the rotation: cos / sin in the plane of the two other axes
    float rotation[MATRIX_FLOATS];
    matrixIdentity(rotation);
    float cosine = (float)cos(angle);
    float sine = (float)sin(angle);
    int first = (axis + 1) % 3;
    int second = (axis + 2) % 3;
    rotation[first * 4 + first] = cosine;
    rotation[first * 4 + second] = sine;
    rotation[second * 4 + first] = -sine;
    rotation[second * 4 + second] = cosine;

    matrixMultiply(out, a, rotation);
}

/**
 * The inverse, by the 2 x 2 determinants of its column pairs.
 */
bool matrixInvert(float *out, const float *a) {
    // its elements, aij = column i, row j
    float a00 = a[0], a01 = a[1], a02 = a[2], a03 = a[3];
    float a10 = a[4], a11 = a[5], a12 = a[6], a13 = a[7];
    float a20 = a[8], a21 = a[9], a22 = a[10], a23 = a[11];
    float a30 = a[12], a31 = a[13], a32 = a[14], a33 = a[15];

    // the 2 x 2 determinants of columns 0-1 and of columns 2-3
    float b00 = a00 * a11 - a01 * a10;
    float b01 = a00 * a12 - a02 * a10;
    float b02 = a00 * a13 - a03 * a10;
    float b03 = a01 * a12 - a02 * a11;
    float b04 = a01 * a13 - a03 * a11;
    float b05 = a02 * a13 - a03 * a12;
    float b06 = a20 * a31 - a21 * a30;
    float b07 = a20 * a32 - a22 * a30;
    float b08 = a20 * a33 - a23 * a30;
    float b09 = a21 * a32 - a22 * a31;
    float b10 = a21 * a33 - a23 * a31;
    float b11 = a22 * a33 - a23 * a32;

    // the determinant: no inverse when 0
    float determinant = b00 * b11 - b01 * b10 + b02 * b09 + b03 * b08 - b04 * b07 + b05 * b06;
    if (determinant == 0.0f) {
        return false;
    }

    // the adjugate divided by the determinant
    float inverse = 1.0f / determinant;
    out[0] = (a11 * b11 - a12 * b10 + a13 * b09) * inverse;
    out[1] = (a02 * b10 - a01 * b11 - a03 * b09) * inverse;
    out[2] = (a31 * b05 - a32 * b04 + a33 * b03) * inverse;
    out[3] = (a22 * b04 - a21 * b05 - a23 * b03) * inverse;
    out[4] = (a12 * b08 - a10 * b11 - a13 * b07) * inverse;
    out[5] = (a00 * b11 - a02 * b08 + a03 * b07) * inverse;
    out[6] = (a32 * b02 - a30 * b05 - a33 * b01) * inverse;
    out[7] = (a20 * b05 - a22 * b02 + a23 * b01) * inverse;
    out[8] = (a10 * b10 - a11 * b08 + a13 * b06) * inverse;
    out[9] = (a01 * b08 - a00 * b10 - a03 * b06) * inverse;
    out[10] = (a30 * b04 - a31 * b02 + a33 * b00) * inverse;
    out[11] = (a21 * b02 - a20 * b04 - a23 * b00) * inverse;
    out[12] = (a11 * b07 - a10 * b09 - a12 * b06) * inverse;
    out[13] = (a00 * b09 - a01 * b07 + a02 * b06) * inverse;
    out[14] = (a31 * b01 - a30 * b03 - a32 * b00) * inverse;
    out[15] = (a20 * b03 - a21 * b01 + a22 * b00) * inverse;
    return true;
}

/**
 * out = a x b (cross product of 3-vectors).
 */
static void cross(float *out, const float *a, const float *b) {
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

/**
 * The normal matrix: with the columns a, b, c of the 3 x 3 part, the
 * inverse transpose is (b x c, c x a, a x b) divided by the determinant;
 * only its sign is kept (the shader makes the normals of length 1).
 */
void matrixNormals(float *out, const float *m) {
    const float *a = &m[0];
    const float *b = &m[4];
    const float *c = &m[8];

    float columns[3][3];
    cross(columns[0], b, c);
    cross(columns[1], c, a);
    cross(columns[2], a, b);

    // the determinant's sign: a . (b x c)
    float determinant = a[0] * columns[0][0] + a[1] * columns[0][1] + a[2] * columns[0][2];
    float sign = determinant < 0.0f ? -1.0f : 1.0f;

    for (int column = 0; column < 3; column++) {
        for (int row = 0; row < 3; row++) {
            out[column * 4 + row] = columns[column][row] * sign;
        }

        out[column * 4 + 3] = 0.0f;
    }
}
