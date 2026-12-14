/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Scenario "js": the JavaScript engine alone. Each frame, update(dt) runs a
// batch of 'size' operations of the variant (the size is the count of
// iterations); draw(g) only clears the window, so that the frame costs
// nothing else. The harness times update: ns per operation = its median /
// size. Each batch returns a number kept as the checksum, so that the work
// is used (and the same for the same seed). An operation is the body of the
// loop of the variant (its description says what it holds).

/**
 * A case: 'batch(size)' run by each update, returning its checksum; 'size'
 * iterations of it.
 */
function newBatchCase(size, batch) {
    let checksum = 0;

    return {
        update() {
            checksum = batch(size);
        },
        draw(g) {
            g.clear(0.05, 0.05, 0.08);
        },
        checksum() {
            return checksum;
        },
    };
}

/**
 * Integers added: the loop itself.
 */
function loopBatch(count) {
    let sum = 0;

    for (let i = 0; i < count; i++) {
        sum = (sum + i) | 0;
    }

    return sum;
}

/**
 * Math.sin, Math.cos and Math.sqrt on doubles.
 */
function mathBatch(count) {
    let sum = 0;

    for (let i = 0; i < count; i++) {
        sum += Math.sin(i * 0.001) * Math.cos(i * 0.002) + Math.sqrt(i);
    }

    return sum;
}

/**
 * A case where each operation makes an object { x, y, z } kept in a ring of
 * 1024 (the older ones become garbage), and reads one.
 */
function newAllocationCase(size) {
    const RING = 1024;
    const ring = new Array(RING).fill(null);

    return newBatchCase(size, count => {
        let sum = 0;

        for (let i = 0; i < count; i++) {
            ring[i & (RING - 1)] = { x: i, y: i * 2, z: i * 3 };
            sum += ring[(i * 7) & (RING - 1)]?.y ?? 0;
        }

        return sum;
    });
}

/**
 * A new Array filled by push, then read by for...of: an operation is a push
 * and a read.
 */
function arrayBatch(count) {
    const list = [];

    for (let i = 0; i < count; i++) {
        list.push(i * 0.5);
    }

    let sum = 0;

    for (const value of list) {
        sum += value;
    }

    return sum;
}

/**
 * A case over two Float64Array of 'size' numbers (made from 'random'): an
 * operation reads one, writes the other and adds.
 */
function newTypedArrayCase(size, random) {
    const source = new Float64Array(size);
    const target = new Float64Array(size);

    for (let i = 0; i < size; i++) {
        source[i] = random();
    }

    return newBatchCase(size, count => {
        let sum = 0;

        for (let i = 0; i < count; i++) {
            const value = source[i];
            target[i] = value * 2;
            sum += value * value;
        }

        return sum;
    });
}

/**
 * A new Map filled with integer keys, then read: an operation is a set and
 * a get.
 */
function mapBatch(count) {
    const map = new Map();

    for (let i = 0; i < count; i++) {
        map.set(i, i);
    }

    let sum = 0;

    for (let i = 0; i < count; i++) {
        sum += map.get(i);
    }

    return sum;
}

/**
 * A new Set filled with integers, then asked: an operation is an add and a
 * has.
 */
function setBatch(count) {
    const set = new Set();

    for (let i = 0; i < count; i++) {
        set.add(i * 3);
    }

    let found = 0;

    for (let i = 0; i < count; i++) {
        if (set.has(i)) {
            found++;
        }
    }

    return found;
}

/**
 * A case where a new object gets 'size' named properties ("k0", "k1"...,
 * named once before), then is walked by for...in: an operation is a
 * property set and a property visited.
 */
function newObjectCase(size) {
    const keys = Array.from({ length: size }, (_, i) => `k${i}`);

    return newBatchCase(size, count => {
        const object = {};

        for (let i = 0; i < count; i++) {
            object[keys[i]] = i;
        }

        let sum = 0;

        for (const key in object) {
            sum += object[key];
        }

        return sum;
    });
}

/**
 * Adds two numbers (a function called by callsBatch).
 */
function add(a, b) {
    return a + b;
}

/**
 * Calls of a small function.
 */
function callsBatch(count) {
    let sum = 0;

    for (let i = 0; i < count; i++) {
        sum = add(sum, i);
    }

    return sum;
}

// The light the vectors are lit by (normalized).
const LIGHT_X = 0.3;
const LIGHT_Y = 0.5;
const LIGHT_Z = 0.8124;

/**
 * A case over 'size' 3D vectors in a Float64Array (x, y, z after each other,
 * from 'random'): an operation normalizes one into another array and adds
 * its dot product with the light.
 */
function newVectorArrayCase(size, random) {
    const vectors = new Float64Array(size * 3);
    const normals = new Float64Array(size * 3);

    for (let i = 0; i < vectors.length; i++) {
        vectors[i] = random() * 2 - 1;
    }

    return newBatchCase(size, count => {
        let sum = 0;

        for (let i = 0; i < count; i++) {
            // the vector, its length (never 0: a tiny one stands for it)
            const at = i * 3;
            const x = vectors[at];
            const y = vectors[at + 1];
            const z = vectors[at + 2];
            const length = Math.sqrt(x * x + y * y + z * z) || 1e-9;

            // normalized, then lit
            normals[at] = x / length;
            normals[at + 1] = y / length;
            normals[at + 2] = z / length;
            sum += normals[at] * LIGHT_X + normals[at + 1] * LIGHT_Y + normals[at + 2] * LIGHT_Z;
        }

        return sum;
    });
}

// A 3D vector as many programs write them: an object, its methods making new
// ones.
class Vector3 {
    /**
     * The vector (x, y, z).
     */
    constructor(x, y, z) {
        this.x = x;
        this.y = y;
        this.z = z;
    }

    /**
     * Its length.
     */
    length() {
        return Math.sqrt(this.x * this.x + this.y * this.y + this.z * this.z);
    }

    /**
     * A new vector: this one scaled by 'factor'.
     */
    scaled(factor) {
        return new Vector3(this.x * factor, this.y * factor, this.z * factor);
    }

    /**
     * Its dot product with 'other'.
     */
    dot(other) {
        return this.x * other.x + this.y * other.y + this.z * other.z;
    }
}

/**
 * A case over 'size' Vector3 objects (from 'random'): an operation makes a
 * normalized copy of one (a new object) and adds its dot product with the
 * light.
 */
function newVectorObjectCase(size, random) {
    const light = new Vector3(LIGHT_X, LIGHT_Y, LIGHT_Z);
    const vectors = [];

    for (let i = 0; i < size; i++) {
        vectors.push(new Vector3(random() * 2 - 1, random() * 2 - 1, random() * 2 - 1));
    }

    return newBatchCase(size, count => {
        let sum = 0;

        for (let i = 0; i < count; i++) {
            const vector = vectors[i];
            const normal = vector.scaled(1 / (vector.length() || 1e-9));
            sum += normal.dot(light);
        }

        return sum;
    });
}

export const jsScenario = {
    name: "js",
    unit: "iterations",
    needsGpu: false,
    defaultSizes: [1000, 10000, 100000],
    variants: [
        {
            name: "loop",
            description: "an integer addition in a for loop",
            create: size => newBatchCase(size, loopBatch),
        },
        {
            name: "math",
            description: "Math.sin, Math.cos, Math.sqrt on doubles",
            create: size => newBatchCase(size, mathBatch),
        },
        {
            name: "alloc",
            description: "an object { x, y, z } made (kept in a ring of 1024, then garbage) and one read",
            create: size => newAllocationCase(size),
        },
        {
            name: "array",
            description: "a push into a new Array, then a read by for...of",
            create: size => newBatchCase(size, arrayBatch),
        },
        {
            name: "typed-array",
            description: "a read of a Float64Array, a write into another, an addition",
            create: (size, random) => newTypedArrayCase(size, random),
        },
        {
            name: "map",
            description: "a set then a get of a new Map, integer keys",
            create: size => newBatchCase(size, mapBatch),
        },
        {
            name: "set",
            description: "an add then a has of a new Set, integers",
            create: size => newBatchCase(size, setBatch),
        },
        {
            name: "object",
            description: "a named property set on a new object, then visited by for...in",
            create: size => newObjectCase(size),
        },
        {
            name: "calls",
            description: "a call of a small function",
            create: size => newBatchCase(size, callsBatch),
        },
        {
            name: "vector-array",
            description: "a 3D vector of a Float64Array normalized, its dot product added",
            create: (size, random) => newVectorArrayCase(size, random),
        },
        {
            name: "vector-object",
            description: "a Vector3 object normalized into a new one, its dot product added",
            create: (size, random) => newVectorObjectCase(size, random),
        },
    ],
};
