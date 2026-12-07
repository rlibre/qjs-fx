#          _          __
#  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
# / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
# \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
#    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)

# Writes the glTF files of the model test (tests/models/src/models), run
# once from tests/models:  python make-fixtures.py
#   cube.glb          a cube of side 2 centered on the origin, binary glTF
#   cube-bin.gltf     the same, its buffer in cube.bin next to it
#   nodes.gltf        the cube under two nodes: the parent moved by (10, 0, 0)
#                     and scaled by 2, the child turned 90 degrees about z
#                     and moved by (0, 5, 0): bounds x 8..12, y 8..12, z -2..2
#   no-normals.gltf   one triangle without NORMAL (flat normals computed)
#   textured.gltf     a cube whose material has a texture (refused)
#   animated.gltf     a cube with an animation (refused)
import json
import struct

OUT = "src/models/"


def cube_buffer():
    """Positions (24 vertices, 4 per face, with normals) and indices of a cube of side 2."""
    faces = [
        ((1, 0, 0), [(1, -1, -1), (1, 1, -1), (1, 1, 1), (1, -1, 1)]),
        ((-1, 0, 0), [(-1, -1, 1), (-1, 1, 1), (-1, 1, -1), (-1, -1, -1)]),
        ((0, 1, 0), [(-1, 1, 1), (1, 1, 1), (1, 1, -1), (-1, 1, -1)]),
        ((0, -1, 0), [(-1, -1, -1), (1, -1, -1), (1, -1, 1), (-1, -1, 1)]),
        ((0, 0, 1), [(-1, -1, 1), (1, -1, 1), (1, 1, 1), (-1, 1, 1)]),
        ((0, 0, -1), [(1, -1, -1), (-1, -1, -1), (-1, 1, -1), (1, 1, -1)]),
    ]
    positions = bytearray()
    normals = bytearray()
    indices = bytearray()
    for face, (normal, corners) in enumerate(faces):
        for corner in corners:
            positions += struct.pack("<3f", *corner)
            normals += struct.pack("<3f", *normal)
        base = face * 4
        for index in (base, base + 1, base + 2, base, base + 2, base + 3):
            indices += struct.pack("<H", index)
    return bytes(positions), bytes(normals), bytes(indices)


def cube_gltf(uri, extra=None):
    """The JSON of the cube; its buffer at 'uri' (None: the .glb's chunk)."""
    positions, normals, indices = cube_buffer()
    data = positions + normals + indices
    buffer = {"byteLength": len(data)}
    if uri is not None:
        buffer["uri"] = uri
    gltf = {
        "asset": {"version": "2.0"},
        "buffers": [buffer],
        "bufferViews": [
            {"buffer": 0, "byteOffset": 0, "byteLength": len(positions)},
            {"buffer": 0, "byteOffset": len(positions), "byteLength": len(normals)},
            {"buffer": 0, "byteOffset": len(positions) + len(normals), "byteLength": len(indices)},
        ],
        "accessors": [
            {"bufferView": 0, "componentType": 5126, "count": 24, "type": "VEC3", "min": [-1, -1, -1], "max": [1, 1, 1]},
            {"bufferView": 1, "componentType": 5126, "count": 24, "type": "VEC3"},
            {"bufferView": 2, "componentType": 5123, "count": 36, "type": "SCALAR"},
        ],
        "materials": [{"pbrMetallicRoughness": {"baseColorFactor": [0.2, 0.4, 0.8, 1]}}],
        "meshes": [{"primitives": [{"attributes": {"POSITION": 0, "NORMAL": 1}, "indices": 2, "material": 0}]}],
        "nodes": [{"mesh": 0}],
        "scenes": [{"nodes": [0]}],
        "scene": 0,
    }
    if extra is not None:
        extra(gltf)
    return gltf, data


def write_json(name, gltf):
    with open(OUT + name, "w", encoding="utf-8", newline="\n") as file:
        json.dump(gltf, file)


def write_glb(name, gltf, data):
    """A .glb: header, the JSON chunk (padded with spaces), the BIN chunk (padded with zeros)."""
    text = json.dumps(gltf).encode()
    text += b" " * (-len(text) % 4)
    binary = data + b"\0" * (-len(data) % 4)
    length = 12 + 8 + len(text) + 8 + len(binary)
    out = struct.pack("<III", 0x46546C67, 2, length)
    out += struct.pack("<II", len(text), 0x4E4F534A) + text
    out += struct.pack("<II", len(binary), 0x004E4942) + binary
    with open(OUT + name, "wb") as file:
        file.write(out)


def main():
    # binary, and with its .bin apart
    gltf, data = cube_gltf(None)
    write_glb("cube.glb", gltf, data)
    gltf, data = cube_gltf("cube.bin")
    write_json("cube-bin.gltf", gltf)
    with open(OUT + "cube.bin", "wb") as file:
        file.write(data)

    # two nodes: a parent moved and scaled, a child turned and moved
    def nodes(gltf):
        quarter = [0, 0, 0.7071068, 0.7071068]
        gltf["nodes"] = [
            {"translation": [10, 0, 0], "scale": [2, 2, 2], "children": [1]},
            {"rotation": quarter, "translation": [0, 5, 0], "mesh": 0},
        ]
    gltf, data = cube_gltf(None, nodes)
    gltf["buffers"][0]["uri"] = "cube.bin"
    write_json("nodes.gltf", gltf)

    # one triangle without NORMAL
    triangle = struct.pack("<9f", 0, 0, 0, 1, 0, 0, 0, 1, 0)
    no_normals = {
        "asset": {"version": "2.0"},
        "buffers": [{"byteLength": len(triangle), "uri": "triangle.bin"}],
        "bufferViews": [{"buffer": 0, "byteLength": len(triangle)}],
        "accessors": [{"bufferView": 0, "componentType": 5126, "count": 3, "type": "VEC3",
                       "min": [0, 0, 0], "max": [1, 1, 0]}],
        "meshes": [{"primitives": [{"attributes": {"POSITION": 0}}]}],
        "nodes": [{"mesh": 0}],
        "scenes": [{"nodes": [0]}],
    }
    write_json("no-normals.gltf", no_normals)
    with open(OUT + "triangle.bin", "wb") as file:
        file.write(triangle)

    # refused: a texture, an animation
    def textured(gltf):
        gltf["materials"][0]["pbrMetallicRoughness"]["baseColorTexture"] = {"index": 0}
    gltf, _ = cube_gltf("cube.bin", textured)
    write_json("textured.gltf", gltf)

    def animated(gltf):
        gltf["animations"] = [{"channels": [], "samplers": []}]
    gltf, _ = cube_gltf("cube.bin", animated)
    write_json("animated.gltf", gltf)
    print("fixtures written")


main()
