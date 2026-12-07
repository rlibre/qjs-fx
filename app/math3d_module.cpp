/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "math3d_module.h"

#include <math.h>
#include <string.h>

#include "float_array.h"
#include "jsbind.h"
#include "matrix.h"
#include "modules.h"

namespace {

// Floats of a vector.
constexpr int VECTOR_FLOATS = 3;

// ### Arguments ################################################################

/**
 * The floats of the matrix 'value', argument 'position' of 'function';
 * nullptr after a TypeError.
 */
float *matrixOf(const js::Value *value, const char *function, int position) {
    float *floats = floatsOf(value, MATRIX_FLOATS);
    if (floats == nullptr) {
        (void)js::fail<js::TypeError>("%s: argument %d must be a Float32Array of 16", function, position);
    }

    return floats;
}

/**
 * The 3 numbers of the vector 'value' (a Float32Array of 3 or more, or an
 * array of 3 numbers) into *vector, argument 'position' of 'function';
 * false after a TypeError.
 */
bool vectorOf(const js::Value *value, float *vector, const char *function, int position) {
    // a Float32Array
    const float *floats = floatsOf(value, VECTOR_FLOATS);
    if (floats != nullptr) {
        memcpy(vector, floats, VECTOR_FLOATS * sizeof(float));
        return true;
    }

    // an array of numbers
    JSContext *ctx = value->context();
    if (!JS_IsArray(ctx, value->get())) {
        (void)js::fail<js::TypeError>("%s: argument %d must be 3 numbers (an array or a Float32Array)", function,
                                      position);
        return false;
    }

    for (int i = 0; i < VECTOR_FLOATS; i++) {
        JSValue item = JS_GetPropertyUint32(ctx, value->get(), (uint32_t)i);
        double number = 0;
        bool isNumber = JS_IsNumber(item) && JS_ToFloat64(ctx, &number, item) == 0;
        JS_FreeValue(ctx, item);
        if (!isNumber) {
            (void)js::fail<js::TypeError>("%s: argument %d must be 3 numbers", function, position);
            return false;
        }

        vector[i] = (float)number;
    }

    return true;
}

// ### Vectors ####################################################################

/**
 * 'v' of length 1 (unchanged when 0).
 */
void normalize(float *v) {
    float length = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (length > 0.0f) {
        v[0] /= length;
        v[1] /= length;
        v[2] /= length;
    }
}

/**
 * out = a x b (cross product of vectors).
 */
void cross(float *out, const float *a, const float *b) {
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

/**
 * a . b
 */
float dot(const float *a, const float *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

// ### The functions of the module ###############################################

/**
 * identity(out)
 */
js::Value identityFunction(js::Value out) {
    float *target = matrixOf(&out, "identity", 1);
    if (target == nullptr) {
        return js::Value();
    }

    matrixIdentity(target);
    return out;
}

/**
 * multiply(out, a, b): a x b.
 */
js::Value multiplyFunction(js::Value out, js::Value a, js::Value b) {
    float *target = matrixOf(&out, "multiply", 1);
    const float *left = target != nullptr ? matrixOf(&a, "multiply", 2) : nullptr;
    const float *right = left != nullptr ? matrixOf(&b, "multiply", 3) : nullptr;
    if (right == nullptr) {
        return js::Value();
    }

    matrixMultiply(target, left, right);
    return out;
}

/**
 * invert(out, a): its inverse, or null when it has none (out unchanged).
 */
js::Value invertFunction(js::Value out, js::Value a) {
    float *target = matrixOf(&out, "invert", 1);
    const float *source = target != nullptr ? matrixOf(&a, "invert", 2) : nullptr;
    if (source == nullptr) {
        return js::Value();
    }

    // computed aside: out keeps its values when there is no inverse
    float inverse[MATRIX_FLOATS];
    if (!matrixInvert(inverse, source)) {
        return js::Value(out.context(), JS_NULL);
    }

    memcpy(target, inverse, sizeof(inverse));
    return out;
}

/**
 * translate(out, a, x, y, z): a x a translation.
 */
js::Value translateFunction(js::Value out, js::Value a, double x, double y, double z) {
    float *target = matrixOf(&out, "translate", 1);
    const float *source = target != nullptr ? matrixOf(&a, "translate", 2) : nullptr;
    if (source == nullptr) {
        return js::Value();
    }

    float translation[MATRIX_FLOATS];
    matrixIdentity(translation);
    translation[12] = (float)x;
    translation[13] = (float)y;
    translation[14] = (float)z;
    matrixMultiply(target, source, translation);
    return out;
}

/**
 * rotateX / rotateY / rotateZ(out, a, angle): a x a rotation.
 */
js::Value rotate(js::Value out, js::Value a, double angle, int axis, const char *function) {
    float *target = matrixOf(&out, function, 1);
    const float *source = target != nullptr ? matrixOf(&a, function, 2) : nullptr;
    if (source == nullptr) {
        return js::Value();
    }

    matrixRotate(target, source, angle, axis);
    return out;
}

js::Value rotateXFunction(js::Value out, js::Value a, double angle) {
    return rotate(js::meta::move(out), js::meta::move(a), angle, 0, "rotateX");
}

js::Value rotateYFunction(js::Value out, js::Value a, double angle) {
    return rotate(js::meta::move(out), js::meta::move(a), angle, 1, "rotateY");
}

js::Value rotateZFunction(js::Value out, js::Value a, double angle) {
    return rotate(js::meta::move(out), js::meta::move(a), angle, 2, "rotateZ");
}

/**
 * scale(out, a, x, y, z): a x a scaling.
 */
js::Value scaleFunction(js::Value out, js::Value a, double x, double y, double z) {
    float *target = matrixOf(&out, "scale", 1);
    const float *source = target != nullptr ? matrixOf(&a, "scale", 2) : nullptr;
    if (source == nullptr) {
        return js::Value();
    }

    float scaling[MATRIX_FLOATS];
    matrixIdentity(scaling);
    scaling[0] = (float)x;
    scaling[5] = (float)y;
    scaling[10] = (float)z;
    matrixMultiply(target, source, scaling);
    return out;
}

/**
 * perspective(out, fovy, aspect, near, far): a projection whose depth goes
 * from 0 (near) to 1 (far), as WebGPU's; 'far' Infinity: no far plane.
 */
js::Value perspectiveFunction(js::Value out, double fovy, double aspect, double near, double far) {
    float *target = matrixOf(&out, "perspective", 1);
    if (target == nullptr) {
        return js::Value();
    }

    float focal = (float)(1.0 / tan(fovy / 2.0));
    memset(target, 0, MATRIX_FLOATS * sizeof(float));
    target[0] = focal / (float)aspect;
    target[5] = focal;
    target[11] = -1.0f;

    // the depth: near -> 0, far -> 1
    if (isinf(far)) {
        target[10] = -1.0f;
        target[14] = (float)-near;
    } else {
        target[10] = (float)(far / (near - far));
        target[14] = (float)(far * near / (near - far));
    }

    return out;
}

/**
 * ortho(out, left, right, bottom, top, near, far): a parallel projection,
 * depth 0 (near) to 1 (far).
 */
js::Value orthoFunction(js::Value out, double left, double right, double bottom, double top, double near,
                        double far) {
    float *target = matrixOf(&out, "ortho", 1);
    if (target == nullptr) {
        return js::Value();
    }

    memset(target, 0, MATRIX_FLOATS * sizeof(float));
    target[0] = (float)(2.0 / (right - left));
    target[5] = (float)(2.0 / (top - bottom));
    target[10] = (float)(1.0 / (near - far));
    target[12] = (float)((left + right) / (left - right));
    target[13] = (float)((top + bottom) / (bottom - top));
    target[14] = (float)(near / (near - far));
    target[15] = 1.0f;
    return out;
}

/**
 * lookAt(out, eye, target, up): the view from 'eye' towards 'target', 'up'
 * upwards.
 */
js::Value lookAtFunction(js::Value out, js::Value eye, js::Value center, js::Value up) {
    float *target = matrixOf(&out, "lookAt", 1);
    float from[VECTOR_FLOATS];
    float to[VECTOR_FLOATS];
    float upwards[VECTOR_FLOATS];
    bool valid = target != nullptr && vectorOf(&eye, from, "lookAt", 2) && vectorOf(&center, to, "lookAt", 3)
                 && vectorOf(&up, upwards, "lookAt", 4);
    if (!valid) {
        return js::Value();
    }

    // the axes of the view: z back towards the eye, x to the right, y up
    float z[VECTOR_FLOATS] = { from[0] - to[0], from[1] - to[1], from[2] - to[2] };
    normalize(z);
    float x[VECTOR_FLOATS];
    cross(x, upwards, z);
    normalize(x);
    float y[VECTOR_FLOATS];
    cross(y, z, x);

    // the rows of the rotation, then the eye moved to the origin
    target[0] = x[0];
    target[1] = y[0];
    target[2] = z[0];
    target[3] = 0.0f;
    target[4] = x[1];
    target[5] = y[1];
    target[6] = z[1];
    target[7] = 0.0f;
    target[8] = x[2];
    target[9] = y[2];
    target[10] = z[2];
    target[11] = 0.0f;
    target[12] = -dot(x, from);
    target[13] = -dot(y, from);
    target[14] = -dot(z, from);
    target[15] = 1.0f;
    return out;
}

/**
 * transformPoint(out, m, point): out (a Float32Array of 3 or more) = m x
 * point (w = 1, divided by the resulting w when it is not 1).
 */
js::Value transformPointFunction(js::Value out, js::Value m, js::Value point) {
    float *target = floatsOf(&out, VECTOR_FLOATS);
    if (target == nullptr) {
        return js::fail<js::TypeError>("transformPoint: argument 1 must be a Float32Array of 3 or more");
    }

    const float *matrix = matrixOf(&m, "transformPoint", 2);
    float p[VECTOR_FLOATS];
    bool valid = matrix != nullptr && vectorOf(&point, p, "transformPoint", 3);
    if (!valid) {
        return js::Value();
    }

    // x y z w, then back to w = 1
    float result[4];
    for (int row = 0; row < 4; row++) {
        result[row] = matrix[row] * p[0] + matrix[4 + row] * p[1] + matrix[8 + row] * p[2] + matrix[12 + row];
    }

    float w = result[3] != 0.0f ? result[3] : 1.0f;
    target[0] = result[0] / w;
    target[1] = result[1] / w;
    target[2] = result[2] / w;
    return out;
}

} // namespace

/**
 * The "qjsfx/math3d" module.
 */
JS_MODULE(math3d, module) {
    JS_FUNCTION_AS(module, identityFunction, "identity");
    JS_FUNCTION_AS(module, multiplyFunction, "multiply");
    JS_FUNCTION_AS(module, invertFunction, "invert");
    JS_FUNCTION_AS(module, translateFunction, "translate");
    JS_FUNCTION_AS(module, rotateXFunction, "rotateX");
    JS_FUNCTION_AS(module, rotateYFunction, "rotateY");
    JS_FUNCTION_AS(module, rotateZFunction, "rotateZ");
    JS_FUNCTION_AS(module, scaleFunction, "scale");
    JS_FUNCTION_AS(module, perspectiveFunction, "perspective");
    JS_FUNCTION_AS(module, orthoFunction, "ortho");
    JS_FUNCTION_AS(module, lookAtFunction, "lookAt");
    JS_FUNCTION_AS(module, transformPointFunction, "transformPoint");
}

/**
 * Registers the module.
 */
void registerMath3dModule() {
    rt::registerNativeModule("qjsfx/math3d", &jsNewModule_math3d);
}
