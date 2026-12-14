/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The arrays of numbers of any number of dimensions behind the NDArray of
// qjsfx/ndarray (doc/guide/ndarray.md), without JS: what the module, the
// display (image.replacePixels) and later the plugins share.
//
// A block of memory, counted (atomically: the render thread, a camera's
// thread or a plugin's may hold one), is shared by views. A view is an
// array: its type of numbers, its shape, the bytes between two neighbors in
// each dimension (strides) and where its first number lies in the block. A
// region or a channel is a view on the same block; the block is freed with
// its last reference.
#pragma once

#include <stddef.h>
#include <stdint.h>

namespace nd {

// The types of the numbers (numpy's names).
enum class DType {
    Uint8,
    Int8,
    Uint16,
    Int16,
    Int32,
    Float16,
    Float32,
    Float64,
};

// Most dimensions of an array.
constexpr int MAX_DIMENSIONS = 8;

// The memory of arrays, shared by their views.
struct Block {
    int                references;  // views (and others) holding it; atomic
    uint8_t           *data;        // memory::allocate'd, owned
    size_t             size;        // bytes in data
};

// An array: a view on a block.
struct View {
    Block             *block;                    // held (a reference of its own)
    size_t             offset;                   // bytes from block->data to its first number
    DType              dtype;                    // the type of its numbers
    int                ndim;                     // dimensions used in shape and strides
    int64_t            shape[MAX_DIMENSIONS];    // sizes, the first dimension first
    int64_t            strides[MAX_DIMENSIONS];  // bytes between two neighbors in each dimension
};

/**
 * A block of 'size' bytes (at least 1), filled with zeros, held once.
 */
Block           *newBlock(size_t size);

/**
 * One more holder of the block. Any thread.
 */
void             retain(Block *block);

/**
 * One holder less; the last frees it. Any thread.
 */
void             release(Block *block);

/**
 * The bytes of a number of type 'dtype'.
 */
size_t           dtypeSize(DType dtype);

/**
 * The name of a type ("uint8"); a static text.
 */
const char      *dtypeName(DType dtype);

/**
 * The type named 'name' into *dtype. False when no type has that name.
 */
bool             dtypeFromName(const char *name, DType *dtype);

/**
 * The numbers of an array: the product of its shape.
 */
int64_t          elementCount(const View *view);

/**
 * True when the numbers of the array follow each other in memory, the last
 * dimension changing fastest (the layout of a new array).
 */
bool             isContiguous(const View *view);

/**
 * A new contiguous array of 'shape' ('ndim' sizes, each at least 1) of
 * 'dtype', filled with zeros, into *view (which holds its block).
 */
void             makeArray(View *view, DType dtype, int ndim, const int64_t *shape);

/**
 * The address of the first number of the array.
 */
uint8_t         *firstNumber(const View *view);

/**
 * Copies the numbers of 'source', in their order (the last dimension
 * fastest), to 'destination' (elementCount x dtypeSize bytes), whatever its
 * strides.
 */
void             copyNumbers(const View *source, uint8_t *destination);

/**
 * A view of the same array holding its own reference: 'source' copied into
 * *view and its block retained.
 */
void             shareView(const View *source, View *view);

/**
 * Releases the block of a view (nullptr: nothing) and empties it.
 */
void             releaseView(View *view);

} // namespace nd
