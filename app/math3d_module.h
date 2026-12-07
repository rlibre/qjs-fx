/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The native module "qjsfx/math3d" (user, 2026-12-07: in C, measured 10 to
// 30 times faster than in JS): 4 x 4 matrices for the 3D, column-major as
// WebGPU and glTF have them, in Float32Arrays of 16. No function makes an
// array (a new Float32Array costs ~100 ns, measured): each writes into
// 'out', an array the program makes once and keeps, and returns it; 'out'
// may be one of the inputs.
//   import { identity, multiply, invert, translate, rotateX, rotateY, rotateZ,
//            scale, perspective, ortho, lookAt, transformPoint } from "qjsfx/math3d";
//   identity(out)
//   multiply(out, a, b)                 a x b (b applied first)
//   invert(out, a)                      null when a cannot be inverted
//   translate(out, a, x, y, z)          a x a translation
//   rotateX(out, a, angle)              a x a rotation (radians) about x; Y, Z too
//   scale(out, a, x, y, z)              a x a scaling
//   perspective(out, fovy, aspect, near, far)   depth 0..1 (WebGPU); far may be Infinity
//   ortho(out, left, right, bottom, top, near, far)
//   lookAt(out, eye, target, up)        a view matrix; eye, target, up: 3 numbers
//   transformPoint(out, m, point)       out (3 numbers) = m x point
// Matrices are Float32Arrays of 16 (else a TypeError); a point or a vector is
// a Float32Array of 3 or more, or an array of 3 numbers. Bound with jsbind.
#pragma once

/**
 * Registers the native module "qjsfx/math3d" (before the program runs).
 */
void             registerMath3dModule();
