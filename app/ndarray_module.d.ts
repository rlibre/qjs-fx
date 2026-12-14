/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

/**
 * Arrays of numbers of any number of dimensions: an image is an array of
 * `[height, width, channels]`, a calibration matrix one of `[3, 3]`, a list
 * of points one of `[N, 2]`. The camera gives its frames as NDArrays,
 * `image.replacePixels` draws them, OpenCV takes and returns them.
 *
 * An array's memory is native; `data` is a typed array over it. Views
 * (`region`, `channel`, `reshape`) share the memory of their array: nothing
 * is copied, and the memory lives as long as one of them does.
 *
 * @example
 * import { NDArray } from "qjsfx/ndarray";
 *
 * const mask = new NDArray([720, 1280], "uint8");
 * mask.data.fill(255);
 *
 * const K = NDArray.from([[800, 0, 640], [0, 800, 360], [0, 0, 1]], "float64");
 * console.log(String(K), K.toArray());
 *
 * @module qjsfx/ndarray
 */
declare module "qjsfx/ndarray" {
    /**
     * The types of the numbers, numpy's names.
     */
    type DType = "uint8" | "int8" | "uint16" | "int16" | "int32" | "float16" | "float32" | "float64";

    /**
     * The typed array of each type: the type of `data`.
     */
    interface TypedArrayOf {
        uint8: Uint8Array;
        int8: Int8Array;
        uint16: Uint16Array;
        int16: Int16Array;
        int32: Int32Array;
        float16: Float16Array;
        float32: Float32Array;
        float64: Float64Array;
    }

    /**
     * A typed array NDArray.from accepts.
     */
    type AnyTypedArray = Uint8Array | Uint8ClampedArray | Int8Array | Uint16Array | Int16Array | Int32Array
        | Float16Array | Float32Array | Float64Array;

    /**
     * Nested lists of numbers.
     */
    type NestedNumbers = number[] | NestedNumbers[];

    /**
     * A rectangle of an image, pixels.
     */
    interface Rect {
        x: number;
        y: number;
        width: number;
        height: number;
    }

    /**
     * An array of numbers.
     */
    class NDArray<D extends DType = DType> {
        /**
         * An array of `shape` filled with zeros.
         *
         * @param shape its sizes, the first dimension first (1 to 8 of
         *   them, each an integer of at least 1).
         * @param dtype the type of its numbers, always given.
         * @throws TypeError for an unknown dtype or a shape that is not a
         *   list of integers; RangeError for a size below 1, or an array
         *   larger than 2 GB.
         */
        constructor(shape: readonly number[], dtype: D);

        /**
         * An array of nested lists of numbers, copied: their nesting is the
         * shape. Each number is converted as the typed array of `dtype`
         * converts it.
         *
         * @throws RangeError for uneven or empty lists; TypeError for an
         *   item that is not a number.
         */
        static from<D extends DType>(lists: NestedNumbers, dtype: D): NDArray<D>;

        /**
         * An array of the numbers of a typed array, copied, of `shape`; its
         * dtype is the typed array's.
         *
         * @throws RangeError when the shape does not hold the typed array's
         *   numbers exactly.
         */
        static from(numbers: AnyTypedArray, shape: readonly number[]): NDArray;

        /**
         * Its sizes, a frozen array.
         */
        readonly shape: readonly number[];

        /**
         * The type of its numbers.
         */
        readonly dtype: D;

        /**
         * Its number of dimensions.
         */
        readonly ndim: number;

        /**
         * Its number of numbers.
         */
        readonly size: number;

        /**
         * How many bytes apart two neighbors are, in each dimension.
         */
        readonly strides: readonly number[];

        /**
         * True when its numbers follow each other in memory, row after row
         * (an array made by `new NDArray`, `from` or `copy`).
         */
        readonly contiguous: boolean;

        /**
         * Its numbers, as the typed array of its dtype over its own memory:
         * writing into it changes the array, without any copy. The same
         * typed array at each read.
         *
         * @throws Error for an array that is not contiguous (a view): call
         *   `copy()` first.
         */
        readonly data: TypedArrayOf[D];

        /**
         * A view on the rectangle `rect` of an image (an array of 2 or 3
         * dimensions), with all its channels.
         *
         * @throws TypeError for an array of another number of dimensions;
         *   RangeError for a rectangle not within the image.
         */
        region(rect: Rect): NDArray<D>;

        /**
         * A view on one channel of an image (an array of 3 dimensions), of
         * shape `[height, width]`. Its numbers are spaced by the other
         * channels: OpenCV takes it by copying it.
         *
         * @param which `"red"`, `"green"`, `"blue"`, `"alpha"`, or the index
         *   of the channel for an array that is not an image.
         * @throws RangeError for a channel the array does not have.
         */
        channel(which: "red" | "green" | "blue" | "alpha" | number): NDArray<D>;

        /**
         * A view of the same numbers with another shape of the same size;
         * one size may be -1, computed from the others.
         *
         * @throws Error for an array that is not contiguous; RangeError for
         *   a shape of another size.
         */
        reshape(shape: readonly number[]): NDArray<D>;

        /**
         * A new contiguous array with the same numbers.
         */
        copy(): NDArray<D>;

        /**
         * Its numbers as nested lists, the inverse of `NDArray.from`.
         */
        toArray(): NestedNumbers;

        /**
         * Lets go of its memory now: using the array after throws an Error,
         * and the `data` taken from it is empty. The memory is freed once the
         * views sharing it are disposed or collected too.
         */
        dispose(): void;

        /**
         * Its shape and its dtype: `"NDArray(720, 1280, 4) uint8"`.
         */
        toString(): string;
    }
}
