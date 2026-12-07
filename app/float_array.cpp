/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "float_array.h"

namespace {

/**
 * The class id of Float32Array, learned once from an array the engine makes
 * (the engine's class ids are not public).
 */
JSClassID float32ArrayClass(JSContext *ctx) {
    static JSClassID classId = 0;
    if (classId != 0) {
        return classId;
    }

    // new Float32Array(0) (JS_NewTypedArray reads three arguments)
    JSValue arguments[3] = { JS_NewInt32(ctx, 0), JS_UNDEFINED, JS_UNDEFINED };
    JSValue array = JS_NewTypedArray(ctx, 3, arguments, JS_TYPED_ARRAY_FLOAT32);
    classId = JS_GetClassID(array);
    JS_FreeValue(ctx, array);
    return classId;
}

} // namespace

/**
 * The floats of a Float32Array, checked by its class and its length.
 */
float *floatsOf(const js::Value *value, int count) {
    JSContext *ctx = value->context();
    if (JS_GetClassID(value->get()) != float32ArrayClass(ctx)) {
        return nullptr;
    }

    // its slice of its ArrayBuffer (the array keeps the buffer alive)
    size_t offset = 0;
    size_t length = 0;
    size_t elementSize = 0;
    JSValue buffer = JS_GetTypedArrayBuffer(ctx, value->get(), &offset, &length, &elementSize);
    size_t size = 0;
    uint8_t *base = JS_GetArrayBuffer(ctx, &size, buffer);
    JS_FreeValue(ctx, buffer);

    bool large = base != nullptr && length >= (size_t)count * sizeof(float);
    return large ? (float *)(base + offset) : nullptr;
}

