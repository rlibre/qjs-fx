/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of the 3D models: glTF files converted by 'qjsfx build' (made by
// make-fixtures.py) then read by newModel(). Checks the bounds, that a .glb
// and a .gltf with its .bin give the same model, the flat normals computed
// when NORMAL is missing, the material's color, and the errors of newModel()
// on bytes that are not a model or a damaged one. The refused files
// (textured.gltf, animated.gltf) are not imported here: the build would fail.
import { newModel } from "qjsfx/graphics";
import { Tests } from "test/assert";
import cubeGlbFile from "./models/cube.glb" with { type: "model" };
import cubeGltfFile from "./models/cube-bin.gltf" with { type: "model" };
import nodesFile from "./models/nodes.gltf" with { type: "model" };
import noNormalsFile from "./models/no-normals.gltf" with { type: "model" };

const t = new Tests("models");

// The format of a converted model (tool/js/model.js, graphics/model.cpp),
// little endian.
const HEADER_SIZE = 48;
const MATERIAL_SIZE = 16;
const PIECE_SIZE = 12;
const VERTEX_SIZE = 32;
const INDEX_SIZE = 4;
const VERSION_AT = 4;
const NORMAL_IN_VERTEX = 12;

/**
 * Where each part of the model 'bytes' starts, and its counts.
 */
function layoutOf(bytes) {
    const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
    const vertexCount = view.getUint32(8, true);
    const indexCount = view.getUint32(12, true);
    const pieceCount = view.getUint32(16, true);
    const materialCount = view.getUint32(20, true);

    const materialsAt = HEADER_SIZE;
    const piecesAt = materialsAt + materialCount * MATERIAL_SIZE;
    const verticesAt = piecesAt + pieceCount * PIECE_SIZE;
    const indicesAt = verticesAt + vertexCount * VERTEX_SIZE;
    return { view, vertexCount, indexCount, pieceCount, materialCount, materialsAt, piecesAt, verticesAt, indicesAt };
}

/**
 * 'count' floats read at 'at'.
 */
function floatsAt(view, at, count) {
    const values = [];
    for (let i = 0; i < count; i++) {
        values.push(view.getFloat32(at + i * 4, true));
    }
    return values;
}

/**
 * The bounds of a Model, as one array.
 */
function boundsOf(model) {
    return [model.minX, model.minY, model.minZ, model.maxX, model.maxY, model.maxZ];
}

/**
 * The first index where 'a' and 'b' differ, -1 when they are equal.
 */
function firstDifference(a, b) {
    const length = Math.min(a.length, b.length);
    for (let i = 0; i < length; i++) {
        if (a[i] !== b[i]) {
            return i;
        }
    }

    return a.length === b.length ? -1 : length;
}

/**
 * A copy of 'bytes' (the imported bytes stay untouched) and its layout.
 */
function damagedCopy(bytes) {
    const copy = bytes.slice();
    return { copy, layout: layoutOf(copy) };
}

export function load() {
    // the cube, binary and with its .bin apart: the same model
    const cubeGlb = newModel(cubeGlbFile);
    const cubeGltf = newModel(cubeGltfFile);
    t.near("cube.glb bounds", boundsOf(cubeGlb), [-1, -1, -1, 1, 1, 1]);
    t.near("cube-bin.gltf bounds", boundsOf(cubeGltf), [-1, -1, -1, 1, 1, 1]);
    t.equal(".glb and .gltf + .bin: same bytes", firstDifference(cubeGlbFile, cubeGltfFile), -1);

    // the cube's counts and the color of its material
    const cube = layoutOf(cubeGlbFile);
    t.equal("cube counts", [cube.vertexCount, cube.indexCount, cube.pieceCount, cube.materialCount], [24, 36, 1, 1]);
    t.near("cube color", floatsAt(cube.view, cube.materialsAt, 4), [0.2, 0.4, 0.8, 1]);

    // the node transforms applied: parent moved (10, 0, 0) and scaled by 2,
    // child turned 90 degrees about z and moved (0, 5, 0)
    const nodes = newModel(nodesFile);
    t.near("nodes.gltf bounds", boundsOf(nodes), [8, 8, -2, 12, 12, 2], 1e-5);

    // one triangle without NORMAL: flat normals, toward +z; no material: white
    const noNormals = newModel(noNormalsFile);
    t.near("no-normals.gltf bounds", boundsOf(noNormals), [0, 0, 0, 1, 1, 0]);
    const triangle = layoutOf(noNormalsFile);
    t.equal("triangle: 3 vertices", triangle.vertexCount, 3);
    for (let i = 0; i < triangle.vertexCount; i++) {
        const normalAt = triangle.verticesAt + i * VERTEX_SIZE + NORMAL_IN_VERTEX;
        t.near(`triangle: normal ${i}`, floatsAt(triangle.view, normalAt, 3), [0, 0, 1]);
    }
    t.near("triangle: white", floatsAt(triangle.view, triangle.materialsAt, 4), [1, 1, 1, 1]);

    // the errors: not bytes, not a model, damaged models
    t.throws("not bytes", () => newModel("cube"), "TypeError", "Uint8Array");
    t.throws("not a model", () => newModel(new Uint8Array(64)), "Error", "not a model");

    const otherVersion = damagedCopy(cubeGlbFile);
    otherVersion.layout.view.setUint32(VERSION_AT, 2, true);
    t.throws("another version", () => newModel(otherVersion.copy), "Error", "model of version 2");

    const truncated = cubeGlbFile.slice(0, cubeGlbFile.length - INDEX_SIZE);
    t.throws("truncated", () => newModel(truncated), "Error", "damaged");

    const pieceOutside = damagedCopy(cubeGlbFile);
    pieceOutside.layout.view.setUint32(pieceOutside.layout.piecesAt, pieceOutside.layout.indexCount, true);
    t.throws("piece past the indices", () => newModel(pieceOutside.copy), "Error", "damaged (piece 0)");

    const indexOutside = damagedCopy(cubeGlbFile);
    indexOutside.layout.view.setUint32(indexOutside.layout.indicesAt, indexOutside.layout.vertexCount, true);
    t.throws("index past the vertices", () => newModel(indexOutside.copy), "Error", "damaged (index 0)");

    t.done();
}
