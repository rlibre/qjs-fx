/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The native module "qjsfx/ndarray" (see ndarray_module.h).
#include "ndarray_module.h"
#include "modules.h"
#include "plugins.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

namespace {

// The names of the channels of an image, by index (the RGBA order of qjsfx).
const char *const CHANNEL_NAMES[] = { "red", "green", "blue", "alpha" };
constexpr int CHANNEL_NAME_COUNT = 4;

// The largest array, bytes: an ArrayBuffer of QuickJS holds at most 2 GB.
constexpr int64_t MAX_BYTES = 0x7fffffff;

// Bytes of the text of toString().
constexpr size_t TEXT_SIZE = 160;

// A typed array of JS and the type of its numbers.
struct TypedArrayKind {
    const char       *constructorName;  // "Uint8Array"
    nd::DType         dtype;            // the type of its numbers
    JSTypedArrayEnum  arrayType;        // QuickJS's
};

// The typed arrays an NDArray is made from or gives (Uint8ClampedArray read
// as uint8; 'data' of uint8 is a Uint8Array).
const TypedArrayKind TYPED_ARRAYS[] = {
    { "Uint8Array", nd::DType::Uint8, JS_TYPED_ARRAY_UINT8 },
    { "Int8Array", nd::DType::Int8, JS_TYPED_ARRAY_INT8 },
    { "Uint16Array", nd::DType::Uint16, JS_TYPED_ARRAY_UINT16 },
    { "Int16Array", nd::DType::Int16, JS_TYPED_ARRAY_INT16 },
    { "Int32Array", nd::DType::Int32, JS_TYPED_ARRAY_INT32 },
    { "Float16Array", nd::DType::Float16, JS_TYPED_ARRAY_FLOAT16 },
    { "Float32Array", nd::DType::Float32, JS_TYPED_ARRAY_FLOAT32 },
    { "Float64Array", nd::DType::Float64, JS_TYPED_ARRAY_FLOAT64 },
    { "Uint8ClampedArray", nd::DType::Uint8, JS_TYPED_ARRAY_UINT8C },
};

/**
 * The QuickJS type of the typed array of 'dtype' (the first of the table).
 */
JSTypedArrayEnum typedArrayOf(nd::DType dtype) {
    for (const TypedArrayKind &kind : TYPED_ARRAYS) {
        if (kind.dtype == dtype) {
            return kind.arrayType;
        }
    }

    return JS_TYPED_ARRAY_UINT8;
}

/**
 * The type of the numbers of the typed array 'value' (by the name of its
 * constructor) into *dtype. False when 'value' is not one of them.
 */
bool dtypeOfTypedArray(JSContext *ctx, JSValueConst value, nd::DType *dtype) {
    if (!JS_IsObject(value)) {
        return false;
    }

    // the name of its constructor
    JSValue constructor = JS_GetPropertyStr(ctx, value, "constructor");
    JSValue name = JS_GetPropertyStr(ctx, constructor, "name");
    const char *text = JS_IsString(name) ? JS_ToCString(ctx, name) : nullptr;
    JS_FreeValue(ctx, name);
    JS_FreeValue(ctx, constructor);
    if (text == nullptr) {
        return false;
    }

    // one of the table
    bool found = false;

    for (const TypedArrayKind &kind : TYPED_ARRAYS) {
        if (strcmp(kind.constructorName, text) == 0) {
            *dtype = kind.dtype;
            found = true;
            break;
        }
    }

    JS_FreeCString(ctx, text);
    return found;
}

/**
 * The free function of the ArrayBuffer of 'data': lets go of the block it
 * holds (also when dispose() detaches it).
 */
void releaseBlockOfBuffer(JSRuntime *rt, void *opaque, void *data) {
    (void)rt;
    (void)data;
    nd::release((nd::Block *)opaque);
}

/**
 * A JS NDArray of 'view', which it takes (its block reference); *made (may
 * be null) gets its C++ object. Undefined on failure, the view released.
 */
js::Value newArrayObject(nd::View *view, api::NDArray **made) {
    js::Created<api::NDArray> created = js::create<api::NDArray>();
    if (created.object == nullptr) {
        nd::releaseView(view);
        return js::Value();
    }

    created.object->view = *view;
    if (made != nullptr) {
        *made = created.object;
    }

    return created.value;
}

/**
 * A frozen JS array of the 'count' integers 'values'. Undefined with the
 * exception marked on failure.
 */
js::Value frozenList(JSContext *ctx, const int64_t *values, int count) {
    // the array
    JSValue list = JS_NewArray(ctx);
    for (int i = 0; i < count; i++) {
        JS_SetPropertyUint32(ctx, list, (uint32_t)i, JS_NewInt64(ctx, values[i]));
    }

    // frozen by Object.freeze (QuickJS has no C function for it)
    JSValue global = JS_GetGlobalObject(ctx);
    JSValue object = JS_GetPropertyStr(ctx, global, "Object");
    JSValue freeze = JS_GetPropertyStr(ctx, object, "freeze");
    JSValue frozen = JS_Call(ctx, freeze, object, 1, &list);
    JS_FreeValue(ctx, freeze);
    JS_FreeValue(ctx, object);
    JS_FreeValue(ctx, global);
    JS_FreeValue(ctx, list);

    if (JS_IsException(frozen)) {
        js::detail::markPendingException();
        return js::Value();
    }

    return js::Value(ctx, frozen);
}

/**
 * Reads the shape 'value' (a list of sizes, at least 1 each; with
 * 'allowInferred', one of them may be -1) into *ndim and 'shape'; *inferred
 * gets the index of the -1, or -1. False after a TypeError or a RangeError
 * naming 'function'.
 */
bool readShape(JSContext *ctx, JSValueConst value, bool allowInferred, const char *function, int *ndim,
               int64_t *shape, int *inferred) {
    *inferred = -1;

    // a list of 1 to MAX_DIMENSIONS sizes
    if (!JS_IsArray(ctx, value)) {
        return js::fail<js::TypeError>("%s: the shape must be a list of sizes", function);
    }

    JSValue lengthValue = JS_GetPropertyStr(ctx, value, "length");
    int64_t length = 0;
    JS_ToInt64(ctx, &length, lengthValue);
    JS_FreeValue(ctx, lengthValue);
    bool lengthValid = length >= 1 && length <= nd::MAX_DIMENSIONS;
    if (!lengthValid) {
        return js::fail<js::RangeError>("%s: the shape must have 1 to %d sizes", function, nd::MAX_DIMENSIONS);
    }

    // each one an integer, at least 1, or the -1 allowed once
    for (int i = 0; i < (int)length; i++) {
        JSValue item = JS_GetPropertyUint32(ctx, value, (uint32_t)i);
        double size = NAN;
        if (JS_IsNumber(item)) {
            JS_ToFloat64(ctx, &size, item);
        }

        JS_FreeValue(ctx, item);
        bool isInteger = size == floor(size);
        bool isInferred = allowInferred && size == -1 && *inferred < 0;
        bool isSize = isInteger && size >= 1 && size <= (double)MAX_BYTES;
        if (!isInteger) {
            return js::fail<js::TypeError>("%s: size %d of the shape is not an integer", function, i);
        }

        if (!isSize && !isInferred) {
            return js::fail<js::RangeError>("%s: size %d of the shape must be at least 1", function, i);
        }

        shape[i] = (int64_t)size;
        if (isInferred) {
            *inferred = i;
        }
    }

    *ndim = (int)length;
    return true;
}

/**
 * True when an array of 'shape' ('ndim' sizes) of 'dtype' fits in an
 * ArrayBuffer; else false after a RangeError naming 'function'.
 */
bool fitsInMemory(nd::DType dtype, int ndim, const int64_t *shape, const char *function) {
    int64_t bytes = (int64_t)nd::dtypeSize(dtype);

    for (int i = 0; i < ndim; i++) {
        bool overflows = shape[i] > MAX_BYTES / bytes;
        if (overflows) {
            return js::fail<js::RangeError>("%s: the array would be larger than 2 GB", function);
        }

        bytes *= shape[i];
    }

    return true;
}

/**
 * Fills the typed array 'target' (the numbers of an array of 'shape', in
 * their order, from *index) from the nested lists 'list' of dimension
 * 'dimension'. False after a TypeError or a RangeError.
 */
bool fillFromLists(JSContext *ctx, JSValueConst list, int dimension, int ndim, const int64_t *shape,
                   JSValueConst target, uint32_t *index) {
    // a list of the size of its dimension
    JSValue lengthValue = JS_GetPropertyStr(ctx, list, "length");
    int64_t length = -1;
    if (JS_IsArray(ctx, list)) {
        JS_ToInt64(ctx, &length, lengthValue);
    }

    JS_FreeValue(ctx, lengthValue);
    if (length != shape[dimension]) {
        return js::fail<js::RangeError>("NDArray.from: the lists are uneven (dimension %d)", dimension);
    }

    // each item: a number of the last dimension, else a list
    bool isLast = dimension == ndim - 1;

    for (uint32_t i = 0; i < (uint32_t)length; i++) {
        JSValue item = JS_GetPropertyUint32(ctx, list, i);
        bool ok = true;
        if (!isLast) {
            ok = fillFromLists(ctx, item, dimension + 1, ndim, shape, target, index);
        } else if (JS_IsNumber(item)) {
            // converted as the typed array converts it
            JS_SetPropertyUint32(ctx, target, *index, JS_DupValue(ctx, item));
            (*index)++;
        } else {
            ok = js::fail<js::TypeError>("NDArray.from: the lists must hold numbers");
        }

        JS_FreeValue(ctx, item);
        if (!ok) {
            return false;
        }
    }

    return true;
}

/**
 * The nested lists of the numbers of dimension 'dimension' and below, read
 * from the typed array 'numbers' from *index.
 */
JSValue listsOf(JSContext *ctx, JSValueConst numbers, const nd::View *view, int dimension, uint32_t *index) {
    JSValue list = JS_NewArray(ctx);
    bool isLast = dimension == view->ndim - 1;

    for (int64_t i = 0; i < view->shape[dimension]; i++) {
        JSValue item = JS_UNDEFINED;
        if (isLast) {
            item = JS_GetPropertyUint32(ctx, numbers, *index);
            (*index)++;
        } else {
            item = listsOf(ctx, numbers, view, dimension + 1, index);
        }

        JS_SetPropertyUint32(ctx, list, (uint32_t)i, item);
    }

    return list;
}

/**
 * The index of the channel 'which' (a name of CHANNEL_NAMES or an integer)
 * into *index. False after a TypeError.
 */
bool channelIndex(JSContext *ctx, JSValueConst which, int64_t *index) {
    // a number: an integer
    if (JS_IsNumber(which)) {
        double number = 0;
        JS_ToFloat64(ctx, &number, which);
        if (number != floor(number)) {
            return js::fail<js::TypeError>("NDArray.channel: the index of a channel is an integer");
        }

        *index = (int64_t)number;
        return true;
    }

    // a name
    const char *name = JS_IsString(which) ? JS_ToCString(ctx, which) : nullptr;
    if (name == nullptr) {
        return js::fail<js::TypeError>("NDArray.channel: a channel is \"red\", \"green\", \"blue\", \"alpha\" or "
                                       "an index");
    }

    int found = -1;

    for (int i = 0; i < CHANNEL_NAME_COUNT; i++) {
        if (strcmp(CHANNEL_NAMES[i], name) == 0) {
            found = i;
        }
    }

    JS_FreeCString(ctx, name);
    if (found < 0) {
        return js::fail<js::TypeError>("NDArray.channel: a channel is \"red\", \"green\", \"blue\", \"alpha\" or "
                                       "an index");
    }

    *index = found;
    return true;
}

/**
 * A disposed array cannot be used: an Error naming 'what'.
 */
js::Failure disposedError(const char *what) {
    return js::fail("NDArray.%s: the array is disposed", what);
}

} // namespace

namespace api {

/**
 * Its block let go.
 */
NDArray::~NDArray() {
    nd::releaseView(&view);
}

/**
 * 1. its dtype, always given;
 * 2. its shape;
 * 3. zeros of that shape.
 */
void NDArray::init(js::Value shapeValue, js::Value dtypeValue) {
    JSContext *ctx = js::context();

    // its dtype, always given
    const char *name = JS_IsString(dtypeValue.get()) ? JS_ToCString(ctx, dtypeValue.get()) : nullptr;
    if (name == nullptr) {
        return (void)js::fail<js::TypeError>("new NDArray: the dtype must be given (\"uint8\", \"float32\"...)");
    }

    nd::DType type = nd::DType::Uint8;
    bool known = nd::dtypeFromName(name, &type);
    if (!known) {
        js::fail<js::TypeError>("new NDArray: unknown dtype \"%s\"", name);
    }

    JS_FreeCString(ctx, name);
    if (!known) {
        return;
    }

    // its shape
    int count = 0;
    int64_t sizes[nd::MAX_DIMENSIONS];
    int inferred = -1;
    bool shapeRead = readShape(ctx, shapeValue.get(), false, "new NDArray", &count, sizes, &inferred);
    if (!shapeRead || !fitsInMemory(type, count, sizes, "new NDArray")) {
        return;
    }

    // zeros
    nd::makeArray(&view, type, count, sizes);
}

/**
 * Its sizes, frozen.
 */
js::Value NDArray::shape() {
    if (view.block == nullptr) {
        return disposedError("shape");
    }

    return frozenList(js::context(), view.shape, view.ndim);
}

/**
 * The name of its type.
 */
js::Value NDArray::dtype() {
    if (view.block == nullptr) {
        return disposedError("dtype");
    }

    JSContext *ctx = js::context();
    return js::Value(ctx, JS_NewString(ctx, nd::dtypeName(view.dtype)));
}

/**
 * Its number of dimensions.
 */
js::Value NDArray::ndim() {
    if (view.block == nullptr) {
        return disposedError("ndim");
    }

    JSContext *ctx = js::context();
    return js::Value(ctx, JS_NewInt32(ctx, view.ndim));
}

/**
 * Its number of numbers.
 */
js::Value NDArray::size() {
    if (view.block == nullptr) {
        return disposedError("size");
    }

    JSContext *ctx = js::context();
    return js::Value(ctx, JS_NewInt64(ctx, nd::elementCount(&view)));
}

/**
 * Its strides, frozen.
 */
js::Value NDArray::strides() {
    if (view.block == nullptr) {
        return disposedError("strides");
    }

    return frozenList(js::context(), view.strides, view.ndim);
}

/**
 * Whether its numbers follow each other.
 */
js::Value NDArray::contiguous() {
    if (view.block == nullptr) {
        return disposedError("contiguous");
    }

    JSContext *ctx = js::context();
    return js::Value(ctx, JS_NewBool(ctx, nd::isContiguous(&view)));
}

/**
 * 1. made once: the same typed array at each read;
 * 2. an ArrayBuffer over the array's numbers, holding the block (its free
 *    function lets go of it);
 * 3. the typed array of the dtype over the whole buffer.
 */
js::Value NDArray::data() {
    if (view.block == nullptr) {
        return disposedError("data");
    }

    if (!nd::isContiguous(&view)) {
        return js::fail("NDArray.data: the array is not contiguous (a view): call copy() first");
    }

    // made once
    if (!dataArray.isUndefined()) {
        return dataArray;
    }

    // the buffer over the numbers, holding the block
    JSContext *ctx = js::context();
    size_t bytes = (size_t)nd::elementCount(&view) * nd::dtypeSize(view.dtype);
    nd::retain(view.block);
    JSValue buffer = JS_NewArrayBuffer(ctx, nd::firstNumber(&view), bytes, &releaseBlockOfBuffer, view.block, false);
    if (JS_IsException(buffer)) {
        js::detail::markPendingException();
        return js::Value();
    }

    // the typed array over all of it: QuickJS's constructor reads its three
    // arguments (buffer, offset, length) whatever their count, so all three
    // are given
    JSValue arguments[3] = {
        buffer,
        JS_NewInt32(ctx, 0),
        JS_NewInt64(ctx, nd::elementCount(&view)),
    };
    JSValue typed = JS_NewTypedArray(ctx, 3, arguments, typedArrayOf(view.dtype));
    JS_FreeValue(ctx, buffer);
    if (JS_IsException(typed)) {
        js::detail::markPendingException();
        return js::Value();
    }

    dataArray = js::Value(ctx, typed);
    return dataArray;
}

/**
 * The same block, past the rectangle's first pixel, of its size.
 */
js::Value NDArray::region(NDRect rect) {
    if (view.block == nullptr) {
        return disposedError("region");
    }

    // an image, and the four numbers of the rectangle
    bool isImage = view.ndim == 2 || view.ndim == 3;
    if (!isImage) {
        return js::fail<js::TypeError>("NDArray.region: an image has 2 or 3 dimensions, this array %d", view.ndim);
    }

    bool hasSize = rect.width >= 1 && rect.height >= 1;
    bool inside = rect.x >= 0 && rect.y >= 0 && rect.x + rect.width <= view.shape[1]
                  && rect.y + rect.height <= view.shape[0];
    if (!hasSize || !inside) {
        return js::fail<js::RangeError>("NDArray.region: the rect must be { x, y, width, height } within the image "
                                        "(%lld x %lld)", (long long)view.shape[1], (long long)view.shape[0]);
    }

    // the view
    nd::View part;
    nd::shareView(&view, &part);
    part.offset += (size_t)(rect.y * view.strides[0] + rect.x * view.strides[1]);
    part.shape[0] = rect.height;
    part.shape[1] = rect.width;
    return newArrayObject(&part, nullptr);
}

/**
 * The same block, past the channel's first number, without the last
 * dimension.
 */
js::Value NDArray::channel(js::Value which) {
    if (view.block == nullptr) {
        return disposedError("channel");
    }

    // which channel
    int64_t index = 0;
    if (!channelIndex(js::context(), which.get(), &index)) {
        return js::Value();
    }

    // one the image has
    int64_t channels = view.ndim == 3 ? view.shape[2] : 0;
    bool exists = index >= 0 && index < channels;
    if (!exists) {
        return js::fail<js::RangeError>("NDArray.channel: the array has %lld channel(s), not channel %lld",
                                        (long long)channels, (long long)index);
    }

    // the view
    nd::View one;
    nd::shareView(&view, &one);
    one.offset += (size_t)(index * view.strides[2]);
    one.ndim = 2;
    return newArrayObject(&one, nullptr);
}

/**
 * 1. contiguous only;
 * 2. the new shape, its -1 computed;
 * 3. the same block, the strides of a new array of that shape.
 */
js::Value NDArray::reshape(js::Value shapeValue) {
    if (view.block == nullptr) {
        return disposedError("reshape");
    }

    if (!nd::isContiguous(&view)) {
        return js::fail("NDArray.reshape: the array is not contiguous (a view): call copy() first");
    }

    // the new shape
    int count = 0;
    int64_t sizes[nd::MAX_DIMENSIONS];
    int inferred = -1;
    if (!readShape(js::context(), shapeValue.get(), true, "NDArray.reshape", &count, sizes, &inferred)) {
        return js::Value();
    }

    // its -1: what the other sizes leave
    int64_t total = nd::elementCount(&view);
    int64_t known = 1;

    for (int i = 0; i < count; i++) {
        if (i != inferred) {
            known *= sizes[i];
        }
    }

    if (inferred >= 0) {
        bool divides = total % known == 0;
        if (!divides) {
            return js::fail<js::RangeError>("NDArray.reshape: %lld numbers cannot be split so", (long long)total);
        }

        sizes[inferred] = total / known;
        known = total;
    }

    if (known != total) {
        return js::fail<js::RangeError>("NDArray.reshape: the shape must hold %lld numbers", (long long)total);
    }

    // the same block, new strides
    nd::View reshaped;
    nd::shareView(&view, &reshaped);
    reshaped.ndim = count;
    int64_t stride = (int64_t)nd::dtypeSize(view.dtype);

    for (int i = count - 1; i >= 0; i--) {
        reshaped.shape[i] = sizes[i];
        reshaped.strides[i] = stride;
        stride *= sizes[i];
    }

    return newArrayObject(&reshaped, nullptr);
}

/**
 * A new array of the same shape, its numbers copied in order.
 */
js::Value NDArray::copy() {
    if (view.block == nullptr) {
        return disposedError("copy");
    }

    nd::View copied;
    nd::makeArray(&copied, view.dtype, view.ndim, view.shape);
    nd::copyNumbers(&view, nd::firstNumber(&copied));
    return newArrayObject(&copied, nullptr);
}

/**
 * Its numbers read through a typed array (its own 'data', or a copy's for a
 * view), then nested as its shape.
 */
js::Value NDArray::toArray() {
    if (view.block == nullptr) {
        return disposedError("toArray");
    }

    // a contiguous array to read: this one, or a copy
    JSContext *ctx = js::context();
    js::Value copied;
    NDArray *readable = this;
    if (!nd::isContiguous(&view)) {
        nd::View packed;
        nd::makeArray(&packed, view.dtype, view.ndim, view.shape);
        nd::copyNumbers(&view, nd::firstNumber(&packed));
        copied = newArrayObject(&packed, &readable);
        if (copied.isUndefined()) {
            return js::Value();
        }
    }

    // its numbers, nested
    js::Value numbers = readable->data();
    if (numbers.isUndefined()) {
        return js::Value();
    }

    uint32_t index = 0;
    return js::Value(ctx, listsOf(ctx, numbers.get(), &readable->view, 0, &index));
}

/**
 * 1. its 'data' detached (its buffer's free function lets go of the block);
 * 2. its own reference let go.
 */
void NDArray::dispose() {
    JSContext *ctx = js::context();

    // its typed array emptied
    if (!dataArray.isUndefined()) {
        JSValue buffer = JS_GetTypedArrayBuffer(ctx, dataArray.get(), nullptr, nullptr, nullptr);
        JS_DetachArrayBuffer(ctx, buffer);
        JS_FreeValue(ctx, buffer);
        dataArray.reset();
    }

    // its block let go
    nd::releaseView(&view);
}

/**
 * "NDArray(720, 1280, 4) uint8".
 */
js::Value NDArray::toString() {
    JSContext *ctx = js::context();
    if (view.block == nullptr) {
        return js::Value(ctx, JS_NewString(ctx, "NDArray (disposed)"));
    }

    // its sizes, then its type
    char text[TEXT_SIZE];
    size_t used = (size_t)snprintf(text, sizeof(text), "NDArray(");

    for (int i = 0; i < view.ndim; i++) {
        const char *separator = i > 0 ? ", " : "";
        used += (size_t)snprintf(text + used, sizeof(text) - used, "%s%lld", separator, (long long)view.shape[i]);
    }

    snprintf(text + used, sizeof(text) - used, ") %s", nd::dtypeName(view.dtype));
    return js::Value(ctx, JS_NewString(ctx, text));
}

/**
 * 1. a typed array and a shape: its bytes copied, its dtype;
 * 2. nested lists and a dtype: their shape from their first items, then
 *    each number written through the new array's typed array;
 * 3. anything else: a TypeError.
 */
js::Value NDArray::from(js::Value source, js::Value second) {
    JSContext *ctx = js::context();

    // a typed array and a shape
    nd::DType type = nd::DType::Uint8;
    if (dtypeOfTypedArray(ctx, source.get(), &type)) {
        int count = 0;
        int64_t sizes[nd::MAX_DIMENSIONS];
        int inferred = -1;
        if (!readShape(ctx, second.get(), false, "NDArray.from", &count, sizes, &inferred)) {
            return js::Value();
        }

        // as many bytes as the shape needs
        size_t offset = 0;
        size_t length = 0;
        JSValue buffer = JS_GetTypedArrayBuffer(ctx, source.get(), &offset, &length, nullptr);
        size_t bufferSize = 0;
        uint8_t *bytes = JS_GetArrayBuffer(ctx, &bufferSize, buffer);
        JS_FreeValue(ctx, buffer);

        nd::View made;
        made.dtype = type;
        made.ndim = count;
        memcpy(made.shape, sizes, sizeof(sizes));
        size_t needed = (size_t)nd::elementCount(&made) * nd::dtypeSize(type);
        if (bytes == nullptr || length != needed) {
            return js::fail<js::RangeError>("NDArray.from: the shape needs %lu bytes, the typed array has %lu",
                                            (unsigned long)needed, (unsigned long)length);
        }

        // copied
        nd::makeArray(&made, type, count, sizes);
        memcpy(nd::firstNumber(&made), bytes + offset, needed);
        return newArrayObject(&made, nullptr);
    }

    // nested lists and a dtype
    if (!JS_IsArray(ctx, source.get())) {
        return js::fail<js::TypeError>("NDArray.from: nested lists of numbers and a dtype, or a typed array and a "
                                       "shape");
    }

    const char *name = JS_IsString(second.get()) ? JS_ToCString(ctx, second.get()) : nullptr;
    bool known = name != nullptr && nd::dtypeFromName(name, &type);
    JS_FreeCString(ctx, name);
    if (!known) {
        return js::fail<js::TypeError>("NDArray.from: the dtype of the lists must be given (\"uint8\", "
                                       "\"float64\"...)");
    }

    // their shape, from the first item of each level
    int count = 0;
    int64_t sizes[nd::MAX_DIMENSIONS];
    js::Value level = source;

    while (JS_IsArray(ctx, level.get())) {
        JSValue lengthValue = JS_GetPropertyStr(ctx, level.get(), "length");
        int64_t length = 0;
        JS_ToInt64(ctx, &length, lengthValue);
        JS_FreeValue(ctx, lengthValue);
        if (length < 1 || count == nd::MAX_DIMENSIONS) {
            return js::fail<js::RangeError>("NDArray.from: the lists must be 1 to %d levels deep, none empty",
                                            nd::MAX_DIMENSIONS);
        }

        sizes[count] = length;
        count++;
        level = js::Value(ctx, JS_GetPropertyUint32(ctx, level.get(), 0));
    }

    if (!fitsInMemory(type, count, sizes, "NDArray.from")) {
        return js::Value();
    }

    // the array, then its numbers written through its typed array
    nd::View made;
    nd::makeArray(&made, type, count, sizes);
    NDArray *array = nullptr;
    js::Value object = newArrayObject(&made, &array);
    if (object.isUndefined()) {
        return js::Value();
    }

    js::Value numbers = array->data();
    uint32_t index = 0;
    bool filled = !numbers.isUndefined() && fillFromLists(ctx, source.get(), 0, count, sizes, numbers.get(), &index);
    if (!filled) {
        return js::Value();
    }

    return object;
}

} // namespace api

/**
 * The "qjsfx/ndarray" module: the class NDArray.
 */
JS_MODULE(ndarray, module) {
    JS_ADD_CLASS(module, api::NDArray);
}

namespace {

/**
 * QjsfxHost::ndarrayOf: the view of an NDArray not disposed, else nullptr.
 */
const void *ndarrayViewOfValue(JSValueConst value) {
    api::NDArray *array = js::objectOf<api::NDArray>(value);
    bool isUsable = array != nullptr && array->view.block != nullptr;
    return isUsable ? &array->view : nullptr;
}

/**
 * QjsfxHost::newNDArray: a JS NDArray of the view, which it takes.
 */
JSValue newNDArrayValue(JSContext *ctx, void *view) {
    js::Created<api::NDArray> created = js::create<api::NDArray>(ctx);
    if (created.object == nullptr) {
        nd::releaseView((nd::View *)view);
        return JS_EXCEPTION;
    }

    created.object->view = *(nd::View *)view;
    return created.value.dup();
}

/**
 * QjsfxHost::ndarrayConstructor: the constructor of the class in 'ctx', the
 * one its prototype names (the one qjsfx/ndarray exports, when it was
 * imported), else made now.
 */
JSValue ndarrayConstructorValue(JSContext *ctx) {
    using Access = js::detail::ClassAccess<api::NDArray>;

    // the prototype's own 'constructor', if it has one
    JSValue prototype = Access::prototype(ctx);
    if (JS_IsException(prototype)) {
        return JS_EXCEPTION;
    }

    JSAtom name = JS_NewAtom(ctx, "constructor");
    int hasOwn = JS_GetOwnProperty(ctx, nullptr, prototype, name);
    JSValue constructor = hasOwn > 0 ? JS_GetProperty(ctx, prototype, name) : JS_UNDEFINED;
    JS_FreeAtom(ctx, name);
    JS_FreeValue(ctx, prototype);

    // else made now (linked to the prototype)
    if (hasOwn <= 0) {
        constructor = Access::constructor(ctx);
    }

    return constructor;
}

} // namespace

/**
 * Registers the module, and gives the plugins' table its functions.
 */
void registerNDArrayModule() {
    rt::registerNativeModule("qjsfx/ndarray", &jsNewModule_ndarray);
    plugins::setNDArrayFunctions(&ndarrayViewOfValue, &newNDArrayValue, &ndarrayConstructorValue);
}
