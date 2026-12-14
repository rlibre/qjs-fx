/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The arrays of numbers (see ndarray.h).
#include "ndarray.h"
#include "memory.h"
#include "system.h"

#include <string.h>

namespace nd {

namespace {

// A type and what it is.
struct DTypeInfo {
    DType       dtype;  // the type
    const char *name;   // numpy's name
    size_t      size;   // bytes of a number
};

const DTypeInfo DTYPES[] = {
    { DType::Uint8, "uint8", 1 },
    { DType::Int8, "int8", 1 },
    { DType::Uint16, "uint16", 2 },
    { DType::Int16, "int16", 2 },
    { DType::Int32, "int32", 4 },
    { DType::Float16, "float16", 2 },
    { DType::Float32, "float32", 4 },
    { DType::Float64, "float64", 8 },
};

/**
 * What the type 'dtype' is.
 */
const DTypeInfo *infoOf(DType dtype) {
    for (const DTypeInfo &info : DTYPES) {
        if (info.dtype == dtype) {
            return &info;
        }
    }

    return &DTYPES[0];
}

/**
 * Copies the numbers of dimension 'dimension' and below, from 'source' (the
 * first of them) to *destination, which moves past them; the last dimension
 * is copied row by row when its numbers follow each other.
 */
void copyDimension(const View *view, int dimension, const uint8_t *source, uint8_t **destination) {
    size_t numberSize = dtypeSize(view->dtype);
    int64_t count = view->shape[dimension];
    int64_t stride = view->strides[dimension];

    // the last dimension: one copy when its numbers follow each other, else
    // number by number
    bool isLast = dimension == view->ndim - 1;
    if (isLast) {
        bool isPacked = stride == (int64_t)numberSize;
        if (isPacked) {
            size_t bytes = (size_t)count * numberSize;
            memcpy(*destination, source, bytes);
            *destination += bytes;
            return;
        }

        for (int64_t i = 0; i < count; i++) {
            memcpy(*destination, source + i * stride, numberSize);
            *destination += numberSize;
        }

        return;
    }

    // another dimension: each of its slices
    for (int64_t i = 0; i < count; i++) {
        copyDimension(view, dimension + 1, source + i * stride, destination);
    }
}

} // namespace

/**
 * Zeroed memory, one holder.
 */
Block *newBlock(size_t size) {
    size_t allocated = size > 0 ? size : 1;
    Block *block = (Block *)memory::allocate(sizeof(Block));
    block->references = 1;
    block->data = (uint8_t *)memory::allocate(allocated);
    block->size = size;
    memset(block->data, 0, allocated);
    return block;
}

/**
 * Atomic: any thread.
 */
void retain(Block *block) {
    sys::atomicIncrement(&block->references);
}

/**
 * Atomic: the thread that drops the last reference frees it.
 */
void release(Block *block) {
    bool isLast = sys::atomicDecrement(&block->references) == 0;
    if (isLast) {
        memory::release(block->data);
        memory::release(block);
    }
}

/**
 * From the table of the types.
 */
size_t dtypeSize(DType dtype) {
    return infoOf(dtype)->size;
}

/**
 * From the table of the types.
 */
const char *dtypeName(DType dtype) {
    return infoOf(dtype)->name;
}

/**
 * Looked up in the table of the types.
 */
bool dtypeFromName(const char *name, DType *dtype) {
    for (const DTypeInfo &info : DTYPES) {
        if (strcmp(info.name, name) == 0) {
            *dtype = info.dtype;
            return true;
        }
    }

    return false;
}

/**
 * The product of the shape.
 */
int64_t elementCount(const View *view) {
    int64_t count = 1;

    for (int i = 0; i < view->ndim; i++) {
        count *= view->shape[i];
    }

    return count;
}

/**
 * Each stride, from the last dimension, is the bytes of all the numbers of
 * the dimensions after it (a dimension of size 1 may have any stride).
 */
bool isContiguous(const View *view) {
    int64_t expected = (int64_t)dtypeSize(view->dtype);

    for (int i = view->ndim - 1; i >= 0; i--) {
        bool matches = view->shape[i] == 1 || view->strides[i] == expected;
        if (!matches) {
            return false;
        }

        expected *= view->shape[i];
    }

    return true;
}

/**
 * Its block, then its strides from the last dimension.
 */
void makeArray(View *view, DType dtype, int ndim, const int64_t *shape) {
    view->dtype = dtype;
    view->ndim = ndim;
    view->offset = 0;

    int64_t stride = (int64_t)dtypeSize(dtype);

    for (int i = ndim - 1; i >= 0; i--) {
        view->shape[i] = shape[i];
        view->strides[i] = stride;
        stride *= shape[i];
    }

    view->block = newBlock((size_t)stride);
}

/**
 * The block's memory past the offset.
 */
uint8_t *firstNumber(const View *view) {
    return view->block->data + view->offset;
}

/**
 * Dimension by dimension from the first.
 */
void copyNumbers(const View *source, uint8_t *destination) {
    // an array of no dimension: its one number
    if (source->ndim == 0) {
        memcpy(destination, firstNumber(source), dtypeSize(source->dtype));
        return;
    }

    uint8_t *next = destination;
    copyDimension(source, 0, firstNumber(source), &next);
}

/**
 * Copied, its block held once more.
 */
void shareView(const View *source, View *view) {
    *view = *source;
    retain(view->block);
}

/**
 * Its block let go.
 */
void releaseView(View *view) {
    if (view->block != nullptr) {
        release(view->block);
    }

    view->block = nullptr;
}

} // namespace nd
