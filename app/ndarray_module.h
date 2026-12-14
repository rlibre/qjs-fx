/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The native module "qjsfx/ndarray" (doc/guide/ndarray.md): the JS class
// NDArray over the arrays of common/runtime/ndarray.h. Other modules take an
// NDArray as an argument with jsbind (api::NDArray *: image.replacePixels).
//   new NDArray(shape, dtype)          zeros; dtype always given
//   NDArray.from(lists, dtype)         nested lists, copied
//   NDArray.from(typedArray, shape)    a typed array, copied; its dtype
//   shape, dtype, ndim, size, strides, contiguous, data (contiguous only)
//   region(rect), channel(name | index), reshape(shape)   views, no copy
//   copy(), toArray(), dispose(), toString()
// Its memory is always native: data is a typed array over it (its buffer's
// free function lets go of the block), detached by dispose().
#pragma once

#include "jsbind.h"
#include "ndarray.h"

namespace api {

// A rectangle of an image: region(rect); a width or a height left out
// stays -1 (refused: the four are needed).
struct NDRect {
    int64_t            x = 0;
    int64_t            y = 0;
    int64_t            width = -1;
    int64_t            height = -1;
};
JS_STRUCT(NDRect, x, y, width, height);

// An array of numbers (JS class NDArray).
class NDArray {
    JS_CLASS(NDArray);

public:
    nd::View           view = {};       // the array, its block held; no block once disposed
    js::Value          dataArray;       // 'data' once read: a typed array over the block; undefined before

    /**
     * Lets go of the block (the typed array 'data', if any, holds its own).
     */
    ~NDArray();

    /**
     * new NDArray(shape, dtype): zeros.
     */
    void               init(js::Value shape, js::Value dtype);

    /**
     * array.shape: its sizes, a frozen array.
     */
    JS_GETTER(shape) js::Value shape();

    /**
     * array.dtype: the name of the type of its numbers.
     */
    JS_GETTER(dtype) js::Value dtype();

    /**
     * array.ndim: its number of dimensions.
     */
    JS_GETTER(ndim) js::Value ndim();

    /**
     * array.size: its number of numbers.
     */
    JS_GETTER(size) js::Value size();

    /**
     * array.strides: the bytes between two neighbors in each dimension, a
     * frozen array.
     */
    JS_GETTER(strides) js::Value strides();

    /**
     * array.contiguous: its numbers follow each other in memory.
     */
    JS_GETTER(contiguous) js::Value contiguous();

    /**
     * array.data: its numbers, a typed array of its dtype over its memory;
     * an Error for an array that is not contiguous.
     */
    JS_GETTER(data) js::Value data();

    /**
     * array.region({ x, y, width, height }): a view on a rectangle of an
     * image (2 or 3 dimensions).
     */
    JS_EXPORT(region) js::Value region(NDRect rect);

    /**
     * array.channel(name | index): a view on one channel of an image
     * (3 dimensions), of 2 dimensions.
     */
    JS_EXPORT(channel) js::Value channel(js::Value which);

    /**
     * array.reshape(shape): a view of another shape of the same size (one
     * size may be -1); contiguous arrays only.
     */
    JS_EXPORT(reshape) js::Value reshape(js::Value shape);

    /**
     * array.copy(): a new contiguous array with the same numbers.
     */
    JS_EXPORT(copy) js::Value copy();

    /**
     * array.toArray(): its numbers as nested lists.
     */
    JS_EXPORT(toArray) js::Value toArray();

    /**
     * array.dispose(): lets go of its memory now; using it after is an
     * Error, its 'data' is empty.
     */
    JS_EXPORT(dispose) void dispose();

    /**
     * String(array): "NDArray(720, 1280, 4) uint8".
     */
    JS_EXPORT(toString) js::Value toString();

    /**
     * NDArray.from(lists, dtype) or NDArray.from(typedArray, shape): an
     * array of JS data, copied.
     */
    JS_STATIC(from) static js::Value from(js::Value source, js::Value second);
};

} // namespace api

/**
 * Registers the native module "qjsfx/ndarray" (before the program runs).
 */
void             registerNDArrayModule();
