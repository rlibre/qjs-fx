/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "float_array.h"

namespace {

// The kinds of typed arrays (JSTypedArrayEnum: FLOAT64 is the last).
constexpr int TYPED_ARRAY_KINDS = JS_TYPED_ARRAY_FLOAT64 + 1;

/**
 * The class id of the typed arrays of the kind 'type', learned once from an
 * array the engine makes (the engine's class ids are not public).
 */
JSClassID typedArrayClass(JSContext *ctx, JSTypedArrayEnum type) {
    static JSClassID classIds[TYPED_ARRAY_KINDS] = {};
    if (classIds[type] != 0) {
        return classIds[type];
    }

    // an empty array of that kind (JS_NewTypedArray reads three arguments)
    JSValue arguments[3] = { JS_NewInt32(ctx, 0), JS_UNDEFINED, JS_UNDEFINED };
    JSValue array = JS_NewTypedArray(ctx, 3, arguments, type);
    classIds[type] = JS_GetClassID(array);
    JS_FreeValue(ctx, array);
    return classIds[type];
}

} // namespace

/**
 * The elements of a typed array of one kind, checked by its class.
 */
bool typedArrayOf(const js::Value *value, JSTypedArrayEnum type, void **data, size_t *count) {
    JSContext *ctx = value->context();
    if (JS_GetClassID(value->get()) != typedArrayClass(ctx, type)) {
        return false;
    }

    // its slice of its ArrayBuffer (the array keeps the buffer alive)
    size_t offset = 0;
    size_t length = 0;
    size_t elementSize = 0;
    JSValue buffer = JS_GetTypedArrayBuffer(ctx, value->get(), &offset, &length, &elementSize);
    size_t size = 0;
    uint8_t *base = JS_GetArrayBuffer(ctx, &size, buffer);
    JS_FreeValue(ctx, buffer);

    // a detached buffer has no bytes
    if (base == nullptr || elementSize == 0) {
        return false;
    }

    *data = base + offset;
    *count = length / elementSize;
    return true;
}

/**
 * The floats of a Float32Array, checked by its class and its length.
 */
float *floatsOf(const js::Value *value, int count) {
    void *data = nullptr;
    size_t length = 0;
    bool isFloats = typedArrayOf(value, JS_TYPED_ARRAY_FLOAT32, &data, &length);
    bool large = isFloats && length >= (size_t)count;
    return large ? (float *)data : nullptr;
}
