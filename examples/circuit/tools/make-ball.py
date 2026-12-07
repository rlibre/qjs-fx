#          _          __
#  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
# / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
# \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
#    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)

# Writes src/models/ball.gltf: a sphere of radius 1 centered on the origin,
# a checker of two materials (red and white: its turning shows), smooth
# normals, buffers embedded as base64. Run once from the example's folder:
#   python tools/make-ball.py
import base64
import json
import math
import struct

SLICES = 16          # around the vertical axis
STACKS = 8           # from the south pole to the north pole
COLORS = [[0.85, 0.12, 0.10, 1.0], [0.95, 0.95, 0.92, 1.0]]
OUTPUT = "src/models/ball.gltf"


def point(slice_index, stack_index):
    """The point of the sphere at a slice and a stack (both may be the last + 1)."""
    longitude = 2 * math.pi * slice_index / SLICES
    latitude = math.pi * stack_index / STACKS - math.pi / 2
    return (math.cos(latitude) * math.sin(longitude), math.sin(latitude), math.cos(latitude) * math.cos(longitude))


def checker_quads():
    """Per material, its quads: four corners each, counter-clockwise seen from outside."""
    quads = [[], []]
    for stack in range(STACKS):
        for slice_index in range(SLICES):
            corners = [point(slice_index, stack), point(slice_index + 1, stack),
                       point(slice_index + 1, stack + 1), point(slice_index, stack + 1)]
            quads[(slice_index + stack) % 2].append(corners)
    return quads


def main():
    # every quad with its own vertices (position = normal on a unit sphere),
    # two triangles each; one primitive per material
    positions = bytearray()
    indices = bytearray()
    primitives = []
    accessors = []
    vertex_count = 0

    for material, quads in enumerate(checker_quads()):
        first_vertex = vertex_count
        first_index_byte = len(indices)
        for corners in quads:
            for corner in corners:
                positions += struct.pack("<3f", *corner)
            base = vertex_count - first_vertex
            for index in (base, base + 1, base + 2, base, base + 2, base + 3):
                indices += struct.pack("<I", index)
            vertex_count += 4

        count = vertex_count - first_vertex
        position_accessor = len(accessors)
        accessors.append({"bufferView": 0, "byteOffset": first_vertex * 12, "componentType": 5126, "count": count,
                          "type": "VEC3", "min": [-1, -1, -1], "max": [1, 1, 1]})
        accessors.append({"bufferView": 0, "byteOffset": first_vertex * 12, "componentType": 5126, "count": count,
                          "type": "VEC3"})
        accessors.append({"bufferView": 1, "byteOffset": first_index_byte, "componentType": 5125,
                          "count": len(quads) * 6, "type": "SCALAR"})
        primitives.append({"attributes": {"POSITION": position_accessor, "NORMAL": position_accessor + 1},
                           "indices": position_accessor + 2, "material": material})

    # one buffer: the positions, then the indices
    data = bytes(positions) + bytes(indices)
    gltf = {
        "asset": {"version": "2.0", "generator": "qjsfx examples/circuit/tools/make-ball.py"},
        "buffers": [{"byteLength": len(data),
                     "uri": "data:application/octet-stream;base64," + base64.b64encode(data).decode()}],
        "bufferViews": [{"buffer": 0, "byteOffset": 0, "byteLength": len(positions), "target": 34962},
                        {"buffer": 0, "byteOffset": len(positions), "byteLength": len(indices), "target": 34963}],
        "accessors": accessors,
        "materials": [{"name": f"Checker{i}", "pbrMetallicRoughness": {"baseColorFactor": color}}
                      for i, color in enumerate(COLORS)],
        "meshes": [{"name": "Ball", "primitives": primitives}],
        "nodes": [{"name": "Ball", "mesh": 0}],
        "scenes": [{"nodes": [0]}],
        "scene": 0,
    }

    with open(OUTPUT, "w", encoding="utf-8", newline="\n") as file:
        json.dump(gltf, file)
    print(f"{OUTPUT}: {vertex_count} vertices")


main()
