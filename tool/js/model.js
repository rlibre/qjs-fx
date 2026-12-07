/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// 3D models converted at build (user, 2026-12-07): a program imports a glTF
// 2.0 file of the project,
//
//   import roadFile from "./roadTile_001.gltf" with { type: "model" };
//   const road = newModel(roadFile);
//
// and 'qjsfx build' (qjsfx:bytes) stores in the package, instead of the
// file, the model in OUR binary format below, ready for the GPU: qjsfx-run
// reads no JSON and has no glTF reader.
//
// What is read: a .gltf (its buffers embedded as base64 "data:" URIs, or in
// .bin files next to it, inside the project) or a .glb; the meshes of the
// nodes of its scene, triangles only, with POSITION, NORMAL (flat normals
// computed when missing, as the glTF specification asks), TEXCOORD_0, and
// the baseColorFactor of their material. The transforms of the nodes are
// applied to the vertices here: a model is a list of PIECES, each a run of
// triangles with one material. Anything else (textures, skins, morph
// targets, animations, other primitive modes, sparse accessors, required
// extensions) is an error of the build, with its reason.
//
// The format, little endian, every part on 4 bytes:
//   header (48 bytes)  "QMDL", version (u32, 1), vertexCount, indexCount,
//                      pieceCount, materialCount (u32 each), the bounds:
//                      min x y z, max x y z (f32 each)
//   materials          base color r g b a (f32 each), 16 bytes each
//   pieces             firstIndex, indexCount, material (u32 each), 12 bytes each
//   vertices           position x y z, normal x y z, u v (f32 each), 32 bytes each
//   indices            u32 each
// Read by graphics/model.cpp: keep both in step.
import * as fs from "sys/fs";
import { join, dirname, normalize } from "stdlib/path";

// The import type of a model (qjsfx:bytes).
export const MODEL_TYPE = "model";

// The format.
const MODEL_MAGIC = "QMDL";
const MODEL_VERSION = 1;
const HEADER_SIZE = 48;
const MATERIAL_SIZE = 16;
const PIECE_SIZE = 12;
const VERTEX_FLOATS = 8;
const VERTEX_SIZE = VERTEX_FLOATS * 4;

// glTF: the magic of a .glb, its chunks, the accessors.
const GLB_MAGIC = 0x46546c67;      // "glTF"
const GLB_CHUNK_JSON = 0x4e4f534a; // "JSON"
const GLB_CHUNK_BIN = 0x004e4942;  // "BIN\0"
const COMPONENT_SIZES = { 5120: 1, 5121: 1, 5122: 2, 5123: 2, 5125: 4, 5126: 4 };
const TYPE_COMPONENTS = { SCALAR: 1, VEC2: 2, VEC3: 3, VEC4: 4, MAT2: 4, MAT3: 9, MAT4: 16 };
const MODE_TRIANGLES = 4;
const FLOAT = 5126;
const UNSIGNED_BYTE = 5121;
const UNSIGNED_SHORT = 5123;
const UNSIGNED_INT = 5125;

// The material of a primitive without one: white.
const DEFAULT_COLOR = [1, 1, 1, 1];

/**
 * The model of the glTF file 'path' (in the project 'directory') whose
 * bytes are 'data', in the format above. 'place' starts the messages of its
 * errors ("file:line:column" of the import).
 */
export function convertModel(directory, path, data, place) {
    const fail = reason => {
        throw new Error(`${place}: ${path}: ${reason}`);
    };

    // the JSON and the buffers
    const { gltf, binary } = parseFile(data, fail);
    checkSupported(gltf, fail);
    const buffers = (gltf.buffers ?? []).map((buffer, index) => readBuffer(directory, path, buffer, index, binary, fail));

    // the meshes of the scene, flattened into one model
    const model = { materials: [], materialIndex: new Map(), pieces: [], vertices: [], indices: [] };
    for (const node of sceneNodes(gltf, fail)) {
        addNode(gltf, buffers, node, IDENTITY, model, fail);
    }

    if (model.pieces.length === 0) {
        fail("no triangles in its scene");
    }

    return writeModel(model);
}

// ### Reading the file #########################################################

/**
 * The JSON of a .gltf or a .glb, and the binary chunk of a .glb (null for
 * a .gltf).
 */
function parseFile(data, fail) {
    // a .glb: a header, then chunks (JSON first, then BIN)
    const view = new DataView(data.buffer, data.byteOffset, data.byteLength);
    const isGlb = data.length >= 12 && view.getUint32(0, true) === GLB_MAGIC;
    if (isGlb) {
        let gltf = null;
        let binary = null;
        let offset = 12;

        while (offset + 8 <= data.length) {
            const length = view.getUint32(offset, true);
            const type = view.getUint32(offset + 4, true);
            const start = offset + 8;
            if (start + length > data.length) {
                fail("a chunk of the .glb goes past its end");
            }

            const chunk = data.subarray(start, start + length);
            if (type === GLB_CHUNK_JSON) {
                gltf = parseJson(chunk, fail);
            } else if (type === GLB_CHUNK_BIN && binary === null) {
                binary = chunk;
            }

            offset = start + length;
        }

        if (gltf === null) {
            fail("no JSON chunk in the .glb");
        }

        return { gltf, binary };
    }

    // a .gltf: JSON text
    return { gltf: parseJson(data, fail), binary: null };
}

/**
 * The object of JSON text given as UTF-8 bytes.
 */
function parseJson(bytes, fail) {
    try {
        return JSON.parse(new TextDecoder().decode(bytes));
    } catch (error) {
        fail(`not a glTF file (${error.message})`);
    }
}

/**
 * Refuses what the conversion does not handle (see the top of the file).
 */
function checkSupported(gltf, fail) {
    // glTF 2
    const version = String(gltf.asset?.version ?? "");
    if (!version.startsWith("2.")) {
        fail(`glTF version '${version}' is not supported (only 2.x)`);
    }

    // no extension it would need
    const required = gltf.extensionsRequired ?? [];
    if (required.length > 0) {
        fail(`it requires extensions that are not supported: ${required.join(", ")}`);
    }

    // nothing that moves: no skin, no animation
    if ((gltf.skins ?? []).length > 0) {
        fail("skins are not supported");
    }

    if ((gltf.animations ?? []).length > 0) {
        fail("animations are not supported");
    }

    // plain colors: no texture
    for (const material of gltf.materials ?? []) {
        if (material.pbrMetallicRoughness?.baseColorTexture !== undefined) {
            fail(`textures are not supported yet (material '${material.name ?? "?"}')`);
        }
    }
}

/**
 * The bytes of buffer 'index': the .glb's binary chunk, a base64 "data:"
 * URI, or a file next to the glTF file, inside the project.
 */
function readBuffer(directory, path, buffer, index, binary, fail) {
    // no URI: the binary chunk of a .glb
    let bytes;
    const uri = buffer.uri;
    if (uri === undefined) {
        if (binary === null) {
            fail(`buffer ${index} has no URI and the file is not a .glb`);
        }
        bytes = binary;
    } else if (uri.startsWith("data:")) {
        // embedded: "data:<type>;base64,<text>"
        const comma = uri.indexOf(",");
        const isBase64 = comma > 0 && uri.slice(0, comma).endsWith(";base64");
        if (!isBase64) {
            fail(`buffer ${index}: only base64 data URIs are supported`);
        }
        bytes = Uint8Array.fromBase64(uri.slice(comma + 1));
    } else {
        // a file next to it, in the project
        const filePath = normalize(join(dirname(path), decodeURIComponent(uri)));
        const leavesProject = filePath.split("/").includes("..");
        if (leavesProject) {
            fail(`buffer ${index}: '${uri}' is outside the project`);
        }

        const file = join(directory, filePath);
        if (!fs.existsSync(file)) {
            fail(`buffer ${index}: no file '${filePath}'`);
        }
        bytes = fs.readFileSync(file);
    }

    // as long as it says
    if (bytes.length < buffer.byteLength) {
        fail(`buffer ${index} holds ${bytes.length} bytes, ${buffer.byteLength} expected`);
    }

    return bytes;
}

/**
 * The values of accessor 'index' as an array of numbers, 'components' per
 * element: floats, normalized integers turned into 0..1, or integers
 * (indices).
 */
function readAccessor(gltf, buffers, index, fail) {
    const accessor = gltf.accessors?.[index];
    if (accessor === undefined) {
        fail(`no accessor ${index}`);
    }

    if (accessor.sparse !== undefined) {
        fail(`accessor ${index}: sparse accessors are not supported`);
    }

    // its layout
    const components = TYPE_COMPONENTS[accessor.type];
    const componentSize = COMPONENT_SIZES[accessor.componentType];
    if (components === undefined || componentSize === undefined) {
        fail(`accessor ${index}: unknown type ${accessor.type} / ${accessor.componentType}`);
    }

    const count = accessor.count;
    const values = new Array(count * components);

    // no buffer view: all zeros (the specification says so)
    if (accessor.bufferView === undefined) {
        values.fill(0);
        return { count, components, values };
    }

    // where its elements are
    const bufferView = gltf.bufferViews?.[accessor.bufferView];
    if (bufferView === undefined) {
        fail(`accessor ${index}: no buffer view ${accessor.bufferView}`);
    }

    const bytes = buffers[bufferView.buffer];
    if (bytes === undefined) {
        fail(`buffer view ${accessor.bufferView}: no buffer ${bufferView.buffer}`);
    }

    const elementSize = components * componentSize;
    const stride = bufferView.byteStride ?? elementSize;
    const start = (bufferView.byteOffset ?? 0) + (accessor.byteOffset ?? 0);
    const end = start + (count > 0 ? (count - 1) * stride + elementSize : 0);
    if (end > (bufferView.byteOffset ?? 0) + bufferView.byteLength || end > bytes.length) {
        fail(`accessor ${index} goes past its buffer view`);
    }

    // each component, by its type
    const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
    const normalized = accessor.normalized === true;

    for (let element = 0; element < count; element++) {
        for (let component = 0; component < components; component++) {
            const at = start + element * stride + component * componentSize;
            values[element * components + component] = readComponent(view, at, accessor.componentType, normalized);
        }
    }

    return { count, components, values };
}

/**
 * One component at 'at': a float, an integer, or an integer normalized to
 * 0..1 (unsigned) or -1..1 (signed).
 */
function readComponent(view, at, componentType, normalized) {
    switch (componentType) {
        case FLOAT: {
            return view.getFloat32(at, true);
        }
        case UNSIGNED_BYTE: {
            const value = view.getUint8(at);
            return normalized ? value / 255 : value;
        }
        case 5120: {
            const value = view.getInt8(at);
            return normalized ? Math.max(value / 127, -1) : value;
        }
        case UNSIGNED_SHORT: {
            const value = view.getUint16(at, true);
            return normalized ? value / 65535 : value;
        }
        case 5122: {
            const value = view.getInt16(at, true);
            return normalized ? Math.max(value / 32767, -1) : value;
        }
        default: {
            return view.getUint32(at, true);
        }
    }
}

// ### The scene ################################################################

// The identity matrix, column-major (glTF's order).
const IDENTITY = [1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1];

/**
 * The root nodes of the scene shown: 'scene', else the first one.
 */
function sceneNodes(gltf, fail) {
    const scenes = gltf.scenes ?? [];
    const scene = scenes[gltf.scene ?? 0];
    if (scene === undefined) {
        fail("no scene");
    }

    return scene.nodes ?? [];
}

/**
 * Adds node 'index' and its children to 'model', 'parent' being the
 * transform of its parent.
 */
function addNode(gltf, buffers, index, parent, model, fail) {
    const node = gltf.nodes?.[index];
    if (node === undefined) {
        fail(`no node ${index}`);
    }

    // its transform in the scene
    const world = multiply(parent, nodeMatrix(node));

    // its mesh, then its children
    if (node.mesh !== undefined) {
        const mesh = gltf.meshes?.[node.mesh];
        if (mesh === undefined) {
            fail(`node ${index}: no mesh ${node.mesh}`);
        }

        for (const primitive of mesh.primitives ?? []) {
            addPrimitive(gltf, buffers, primitive, world, model, fail);
        }
    }

    for (const child of node.children ?? []) {
        addNode(gltf, buffers, child, world, model, fail);
    }
}

/**
 * The local transform of a node: its matrix, or translation x rotation x
 * scale.
 */
function nodeMatrix(node) {
    if (node.matrix !== undefined) {
        return node.matrix;
    }

    // the rotation, a quaternion x y z w, as a matrix
    const [x, y, z, w] = node.rotation ?? [0, 0, 0, 1];
    const [sx, sy, sz] = node.scale ?? [1, 1, 1];
    const [tx, ty, tz] = node.translation ?? [0, 0, 0];
    return [
        (1 - 2 * (y * y + z * z)) * sx, (2 * (x * y + z * w)) * sx, (2 * (x * z - y * w)) * sx, 0,
        (2 * (x * y - z * w)) * sy, (1 - 2 * (x * x + z * z)) * sy, (2 * (y * z + x * w)) * sy, 0,
        (2 * (x * z + y * w)) * sz, (2 * (y * z - x * w)) * sz, (1 - 2 * (x * x + y * y)) * sz, 0,
        tx, ty, tz, 1,
    ];
}

/**
 * a x b, 4 x 4 column-major.
 */
function multiply(a, b) {
    const out = new Array(16);

    for (let column = 0; column < 4; column++) {
        for (let row = 0; row < 4; row++) {
            let sum = 0;
            for (let k = 0; k < 4; k++) {
                sum += a[k * 4 + row] * b[column * 4 + k];
            }
            out[column * 4 + row] = sum;
        }
    }

    return out;
}

/**
 * The matrix that turns normals with 'm': the inverse transpose of its 3 x 3
 * part, column-major (9 numbers), and the sign of its determinant.
 */
function normalMatrix(m) {
    // the 3 x 3 part: a b c in the first column, d e f, g h i
    const a = m[0], b = m[1], c = m[2];
    const d = m[4], e = m[5], f = m[6];
    const g = m[8], h = m[9], i = m[10];

    // the cofactors: the inverse transpose times the determinant
    const cofactors = [
        e * i - f * h, f * g - d * i, d * h - e * g,
        c * h - b * i, a * i - c * g, b * g - a * h,
        b * f - c * e, c * d - a * f, a * e - b * d,
    ];
    const determinant = a * cofactors[0] + d * cofactors[3] + g * cofactors[6];
    return { matrix: cofactors, determinant };
}

/**
 * Adds a primitive of a mesh, its vertices through 'world'.
 */
function addPrimitive(gltf, buffers, primitive, world, model, fail) {
    // triangles, with positions; nothing that moves
    const mode = primitive.mode ?? MODE_TRIANGLES;
    if (mode !== MODE_TRIANGLES) {
        fail(`primitive mode ${mode} is not supported (only triangles)`);
    }

    if ((primitive.targets ?? []).length > 0) {
        fail("morph targets are not supported");
    }

    const attributes = primitive.attributes ?? {};
    if (attributes.POSITION === undefined) {
        fail("a primitive has no POSITION");
    }

    // its data
    const positions = readAccessor(gltf, buffers, attributes.POSITION, fail);
    const normals = attributes.NORMAL !== undefined ? readAccessor(gltf, buffers, attributes.NORMAL, fail) : null;
    const texcoords = attributes.TEXCOORD_0 !== undefined ? readAccessor(gltf, buffers, attributes.TEXCOORD_0, fail) : null;
    const indices = primitive.indices !== undefined
        ? readAccessor(gltf, buffers, primitive.indices, fail).values
        : Array.from({ length: positions.count }, (_, i) => i);

    for (const vertex of indices) {
        if (vertex >= positions.count) {
            fail(`an index (${vertex}) is past the ${positions.count} vertices`);
        }
    }

    // the transform of the normals; a mirroring transform turns the
    // triangles over: their order is reversed to keep their front
    const { matrix: turnNormal, determinant } = normalMatrix(world);
    const reverse = determinant < 0;

    // its material, then its vertices: flat normals need a vertex per
    // corner, else the vertices are shared
    const material = materialOf(gltf, primitive.material, model);
    const firstVertex = model.vertices.length / VERTEX_FLOATS;
    const firstIndex = model.indices.length;

    if (normals === null) {
        addFlatTriangles(positions, texcoords, indices, world, reverse, model);
    } else {
        for (let i = 0; i < positions.count; i++) {
            const position = transformPoint(world, positions.values, i * 3);
            const normal = transformNormal(turnNormal, normals.values, i * 3);
            const uv = texcoords !== null ? [texcoords.values[i * 2], texcoords.values[i * 2 + 1]] : [0, 0];
            model.vertices.push(...position, ...normal, ...uv);
        }

        for (let i = 0; i + 2 < indices.length; i += 3) {
            const corners = reverse ? [indices[i], indices[i + 2], indices[i + 1]] : [indices[i], indices[i + 1], indices[i + 2]];
            model.indices.push(...corners.map(corner => firstVertex + corner));
        }
    }

    model.pieces.push({ firstIndex, indexCount: model.indices.length - firstIndex, material });
}

/**
 * The triangles of a primitive without normals: three vertices each, with
 * the normal of their face.
 */
function addFlatTriangles(positions, texcoords, indices, world, reverse, model) {
    for (let i = 0; i + 2 < indices.length; i += 3) {
        // its corners in the scene, in their front order
        const corners = reverse ? [indices[i], indices[i + 2], indices[i + 1]] : [indices[i], indices[i + 1], indices[i + 2]];
        const points = corners.map(corner => transformPoint(world, positions.values, corner * 3));

        // the normal of the face: (b - a) x (c - a)
        const ab = points[1].map((value, axis) => value - points[0][axis]);
        const ac = points[2].map((value, axis) => value - points[0][axis]);
        const normal = normalize3([
            ab[1] * ac[2] - ab[2] * ac[1],
            ab[2] * ac[0] - ab[0] * ac[2],
            ab[0] * ac[1] - ab[1] * ac[0],
        ]);

        // three vertices
        corners.forEach((corner, k) => {
            const uv = texcoords !== null ? [texcoords.values[corner * 2], texcoords.values[corner * 2 + 1]] : [0, 0];
            model.indices.push(model.vertices.length / VERTEX_FLOATS);
            model.vertices.push(...points[k], ...normal, ...uv);
        });
    }
}

/**
 * Point 'at' of 'values' (x y z) through the 4 x 4 matrix 'm'.
 */
function transformPoint(m, values, at) {
    const x = values[at], y = values[at + 1], z = values[at + 2];
    return [
        m[0] * x + m[4] * y + m[8] * z + m[12],
        m[1] * x + m[5] * y + m[9] * z + m[13],
        m[2] * x + m[6] * y + m[10] * z + m[14],
    ];
}

/**
 * Normal 'at' of 'values' through the 3 x 3 matrix 'm', of length 1.
 */
function transformNormal(m, values, at) {
    const x = values[at], y = values[at + 1], z = values[at + 2];
    return normalize3([
        m[0] * x + m[3] * y + m[6] * z,
        m[1] * x + m[4] * y + m[7] * z,
        m[2] * x + m[5] * y + m[8] * z,
    ]);
}

/**
 * 'v' of length 1 (unchanged when 0).
 */
function normalize3(v) {
    const length = Math.hypot(v[0], v[1], v[2]);
    return length > 0 ? v.map(value => value / length) : v;
}

/**
 * The index in the model of glTF material 'index' (undefined: the default
 * white), added at its first use.
 */
function materialOf(gltf, index, model) {
    const key = index ?? -1;
    if (model.materialIndex.has(key)) {
        return model.materialIndex.get(key);
    }

    const material = index !== undefined ? gltf.materials?.[index] : undefined;
    const color = material?.pbrMetallicRoughness?.baseColorFactor ?? DEFAULT_COLOR;
    model.materials.push(color);
    model.materialIndex.set(key, model.materials.length - 1);
    return model.materials.length - 1;
}

// ### Writing the model ########################################################

/**
 * The model in the format at the top of the file.
 */
function writeModel(model) {
    // the sizes of the parts
    const vertexCount = model.vertices.length / VERTEX_FLOATS;
    const size = HEADER_SIZE + model.materials.length * MATERIAL_SIZE + model.pieces.length * PIECE_SIZE
                 + vertexCount * VERTEX_SIZE + model.indices.length * 4;
    const bytes = new Uint8Array(size);
    const view = new DataView(bytes.buffer);

    // the header, with the bounds of the positions
    bytes.set(new TextEncoder().encode(MODEL_MAGIC), 0);
    view.setUint32(4, MODEL_VERSION, true);
    view.setUint32(8, vertexCount, true);
    view.setUint32(12, model.indices.length, true);
    view.setUint32(16, model.pieces.length, true);
    view.setUint32(20, model.materials.length, true);

    const min = [Infinity, Infinity, Infinity];
    const max = [-Infinity, -Infinity, -Infinity];
    for (let i = 0; i < vertexCount; i++) {
        for (let axis = 0; axis < 3; axis++) {
            const value = model.vertices[i * VERTEX_FLOATS + axis];
            min[axis] = Math.min(min[axis], value);
            max[axis] = Math.max(max[axis], value);
        }
    }

    [...min, ...max].forEach((value, k) => view.setFloat32(24 + k * 4, value, true));

    // the materials, the pieces, the vertices, the indices
    let offset = HEADER_SIZE;
    for (const color of model.materials) {
        color.forEach((value, k) => view.setFloat32(offset + k * 4, value, true));
        offset += MATERIAL_SIZE;
    }

    for (const piece of model.pieces) {
        view.setUint32(offset, piece.firstIndex, true);
        view.setUint32(offset + 4, piece.indexCount, true);
        view.setUint32(offset + 8, piece.material, true);
        offset += PIECE_SIZE;
    }

    for (const value of model.vertices) {
        view.setFloat32(offset, value, true);
        offset += 4;
    }

    for (const index of model.indices) {
        view.setUint32(offset, index, true);
        offset += 4;
    }

    return bytes;
}
