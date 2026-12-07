#          _          __
#  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
# / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
# \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
#    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)

# Writes src/models/bridge.gltf: a bridge running north-south over a road
# running east-west, in the frame of Kenney's road tiles (x 0..3 west to
# east, z -3..0 north to south, y up), with their measures: the asphalt 0.75
# to 2.25 from the edge, the sidewalks out to 0.375 and 2.625, the raised
# road's top at 1.7 (the high end of their ramps), sidewalks 0.03 higher.
# The deck rests on two abutments at its ends, on the grass beside the road
# below, so that the road under it is free (none of the pack's crossing
# tiles lets a road pass under: their west and east sides are closed).
# Colors: Kenney's Asphalt and Stone. Run once from the example's folder:
#   python tools/make-bridge.py
import base64
import json
import struct

ASPHALT = [0.411765, 0.411765, 0.411765, 1]
STONE = [0.847059, 0.827451, 0.74902, 1]
OUTPUT = "src/models/bridge.gltf"

# The boxes, per material: (x0, x1, y0, y1, z0, z1).
DECK_BOTTOM = 1.4
ROAD_TOP = 1.7
SIDEWALK_TOP = 1.73
GRASS = 0.55
BOXES = {
    "Asphalt": [(0.75, 2.25, DECK_BOTTOM, ROAD_TOP, -3.0, 0.0)],
    "Stone": [
        (0.375, 0.75, DECK_BOTTOM, SIDEWALK_TOP, -3.0, 0.0),     # west sidewalk
        (2.25, 2.625, DECK_BOTTOM, SIDEWALK_TOP, -3.0, 0.0),     # east sidewalk
        (0.375, 2.625, GRASS, DECK_BOTTOM, -3.0, -2.625),        # north abutment
        (0.375, 2.625, GRASS, DECK_BOTTOM, -0.375, 0.0),         # south abutment
    ],
}


def box_faces(x0, x1, y0, y1, z0, z1):
    """The six faces of a box: (normal, four corners counter-clockwise seen from outside)."""
    return [
        ((0, 1, 0), [(x0, y1, z1), (x1, y1, z1), (x1, y1, z0), (x0, y1, z0)]),    # top
        ((0, -1, 0), [(x0, y0, z0), (x1, y0, z0), (x1, y0, z1), (x0, y0, z1)]),   # bottom
        ((0, 0, 1), [(x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1)]),    # south
        ((0, 0, -1), [(x1, y0, z0), (x0, y0, z0), (x0, y1, z0), (x1, y1, z0)]),   # north
        ((1, 0, 0), [(x1, y0, z1), (x1, y0, z0), (x1, y1, z0), (x1, y1, z1)]),    # east
        ((-1, 0, 0), [(x0, y0, z0), (x0, y0, z1), (x0, y1, z1), (x0, y1, z0)]),   # west
    ]


def main():
    # one primitive per material: positions, normals, indices
    positions = bytearray()
    normals = bytearray()
    indices = bytearray()
    accessors = []
    primitives = []
    materials = []
    vertex_count = 0

    for material_index, (name, boxes) in enumerate(BOXES.items()):
        first_vertex = vertex_count
        first_index_byte = len(indices)
        quad_count = 0
        for box in boxes:
            for normal, corners in box_faces(*box):
                for corner in corners:
                    positions += struct.pack("<3f", *corner)
                    normals += struct.pack("<3f", *normal)
                base = vertex_count - first_vertex
                for index in (base, base + 1, base + 2, base, base + 2, base + 3):
                    indices += struct.pack("<I", index)
                vertex_count += 4
                quad_count += 1

        count = vertex_count - first_vertex
        first = len(accessors)
        accessors.append({"bufferView": 0, "byteOffset": first_vertex * 12, "componentType": 5126, "count": count,
                          "type": "VEC3", "min": [0, GRASS, -3], "max": [3, SIDEWALK_TOP, 0]})
        accessors.append({"bufferView": 1, "byteOffset": first_vertex * 12, "componentType": 5126, "count": count,
                          "type": "VEC3"})
        accessors.append({"bufferView": 2, "byteOffset": first_index_byte, "componentType": 5125,
                          "count": quad_count * 6, "type": "SCALAR"})
        primitives.append({"attributes": {"POSITION": first, "NORMAL": first + 1}, "indices": first + 2,
                           "material": material_index})
        color = ASPHALT if name == "Asphalt" else STONE
        materials.append({"name": name, "pbrMetallicRoughness": {"baseColorFactor": color}})

    # one buffer: positions, normals, indices
    data = bytes(positions) + bytes(normals) + bytes(indices)
    gltf = {
        "asset": {"version": "2.0", "generator": "qjsfx examples/circuit/tools/make-bridge.py"},
        "buffers": [{"byteLength": len(data),
                     "uri": "data:application/octet-stream;base64," + base64.b64encode(data).decode()}],
        "bufferViews": [
            {"buffer": 0, "byteOffset": 0, "byteLength": len(positions), "target": 34962},
            {"buffer": 0, "byteOffset": len(positions), "byteLength": len(normals), "target": 34962},
            {"buffer": 0, "byteOffset": len(positions) + len(normals), "byteLength": len(indices), "target": 34963},
        ],
        "accessors": accessors,
        "materials": materials,
        "meshes": [{"name": "Bridge", "primitives": primitives}],
        "nodes": [{"name": "Bridge", "mesh": 0}],
        "scenes": [{"nodes": [0]}],
        "scene": 0,
    }

    with open(OUTPUT, "w", encoding="utf-8", newline="\n") as file:
        json.dump(gltf, file)
    print(f"{OUTPUT}: {vertex_count} vertices")


main()
