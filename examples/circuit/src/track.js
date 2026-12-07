/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The track: a figure of eight of Kenney's road tiles, its northern loop
// passing over its southern one on a bridge. Each tile is a model placed by
// a matrix; the road of every tile is described in the tile's OWN frame
// (its model's coordinates: x 0..3 west to east, z -3..0 north to south),
// so that a point of the world is brought into it by the inverse matrix:
//   - its height (where the ball rolls);
//   - its band between the curbs (where the ball bounces).
// Measured on the models (2026-12-07): the asphalt lies 0.75 to 2.25 from
// the tile's edge (a curve: at those radii from its corner), at height 0.6
// on the ground, 1.7 raised; a ramp climbs from 0.6 (east) to 1.7 (west).
// The bridge is ours (models/bridge.gltf, tools/make-bridge.py: none of
// the pack's crossing tiles leaves the road under it free), drawn over a
// straight tile.
import { newModel } from "qjsfx/graphics";
import { identity, translate, rotateY, invert, transformPoint } from "qjsfx/math3d";
import straightFile from "./tiles/roadTile_162.gltf" with { type: "model" };
import curveFile from "./tiles/roadTile_153.gltf" with { type: "model" };
import rampFile from "./tiles/roadTile_161.gltf" with { type: "model" };
import grassFile from "./tiles/roadTile_163.gltf" with { type: "model" };
import bridgeFile from "./models/bridge.gltf" with { type: "model" };

// The track seen from above, north at the top, one character per tile:
//   '-' '|'   a road east-west, north-south
//   'r' '7' 'L' 'J'   a curve, by the sides it joins: r south-east,
//             7 west-south, L north-east, J north-west
//   'A' 'V'   a ramp north-south, high at its south end (A) or north (V)
//   'X'       the bridge: north-south up, east-west under it
//   '.'       grass
export const TRACK = [
    "r--7....",
    "|..A....",
    "L--X--7.",
    "...V..|.",
    "...L--J.",
];

// Where the ball starts, and the cells a lap must pass, in any order,
// before coming back to the start (column, row).
export const START = { column: 1, row: 2 };
export const CHECKPOINTS = [{ column: 0, row: 0 }, { column: 6, row: 4 }];

// Sizes.
export const TILE = 3;
const ROAD_NEAR = 0.75;     // the curbs, from the tile's edge (or the curve's corner)
const ROAD_FAR = 2.25;
const GROUND = 0.6;         // heights of the asphalt
const RAISED = 1.7;
const RAMP_SLOPE = (RAISED - GROUND) / TILE;
const BRIDGE_LEVEL = (GROUND + RAISED) / 2;   // above it, a ball on the bridge tile is on the bridge

// How each character is drawn and rolled on: its models, their turn about
// the vertical axis (counter-clockwise seen from above), the shape of its
// road. The straight and ramp models run east-west (the ramp high at the
// west), the curve joins north and east, the bridge runs north-south.
const QUARTER = Math.PI / 2;
const KINDS = {
    "-": { models: ["straight"], turn: 0, road: "straight" },
    "|": { models: ["straight"], turn: QUARTER, road: "straight" },
    "L": { models: ["curve"], turn: 0, road: "curve" },
    "J": { models: ["curve"], turn: QUARTER, road: "curve" },
    "7": { models: ["curve"], turn: 2 * QUARTER, road: "curve" },
    "r": { models: ["curve"], turn: 3 * QUARTER, road: "curve" },
    "A": { models: ["ramp"], turn: QUARTER, road: "ramp" },
    "V": { models: ["ramp"], turn: 3 * QUARTER, road: "ramp" },
    "X": { models: ["straight", "bridge"], turn: 0, road: "crossing" },
    ".": { models: ["grass"], turn: 0, road: null },
};

// Reused for every question (no array nor object made per frame).
const point = new Float32Array(3);
const local = new Float32Array(3);
const shifted = new Float32Array(3);
const worldA = new Float32Array(3);
const worldB = new Float32Array(3);
const correction = { x: 0, z: 0, nx: 0, nz: 0 };

/**
 * The matrix of a tile in cell (column, row), turned by 'turn' about its
 * center.
 */
function tileMatrix(column, row, turn) {
    // the center of the cell (rows go south: +z)
    const matrix = identity(new Float32Array(16));
    translate(matrix, matrix, column * TILE + TILE / 2, 0, row * TILE + TILE / 2);

    // turned, after the model's center (1.5, -1.5) is brought to the origin
    rotateY(matrix, matrix, turn);
    translate(matrix, matrix, -TILE / 2, 0, TILE / 2);
    return matrix;
}

/**
 * The world point (x, z) in the frame of 'tile', into 'local'.
 */
function toLocal(tile, x, z) {
    point[0] = x;
    point[1] = 0;
    point[2] = z;
    transformPoint(local, tile.inverse, point);
}

/**
 * The tiles of the track (load() makes it once).
 */
export class Track {
    constructor() {
        const models = {
            straight: newModel(straightFile),
            curve: newModel(curveFile),
            ramp: newModel(rampFile),
            grass: newModel(grassFile),
            bridge: newModel(bridgeFile),
        };

        this.columns = TRACK[0].length;
        this.rows = TRACK.length;
        this.tiles = [];

        TRACK.forEach((line, row) => {
            [...line].forEach((character, column) => {
                const kind = KINDS[character];
                const matrix = tileMatrix(column, row, kind.turn);
                const inverse = invert(new Float32Array(16), matrix);
                const tileModels = kind.models.map(name => models[name]);
                this.tiles.push({ models: tileModels, matrix, inverse, road: kind.road, column, row });
            });
        });
    }

    /**
     * The tile under the point (x, z) of the world; null outside the track.
     */
    tileAt(x, z) {
        const column = Math.floor(x / TILE);
        const row = Math.floor(z / TILE);
        const inside = column >= 0 && column < this.columns && row >= 0 && row < this.rows;
        return inside ? this.tiles[row * this.columns + column] : null;
    }

    /**
     * The world center of a cell.
     */
    cellCenter(cell) {
        return { x: cell.column * TILE + TILE / 2, z: cell.row * TILE + TILE / 2 };
    }

    /**
     * Whether a ball at height 'y' (its lowest point) on 'tile' rolls on the
     * bridge rather than under it.
     */
    onBridge(tile, y) {
        return tile.road === "crossing" && y > BRIDGE_LEVEL;
    }

    /**
     * The height of the road of 'tile' at the world point (x, z); 'bridge':
     * on the bridge of a crossing.
     */
    heightAt(tile, x, z, bridge) {
        toLocal(tile, x, z);

        if (tile.road === "ramp") {
            return RAISED - local[0] * RAMP_SLOPE;
        }

        return bridge ? RAISED : GROUND;
    }

    /**
     * Keeps a ball of 'radius' at the world point (x, z) on 'tile' between
     * the curbs. Returns null when it is inside, else { x, z, nx, nz }: the
     * point brought back inside and the world direction (length 1) pointing
     * back inside, along which its speed bounces (the same object at each
     * call: read it at once).
     */
    keepOnRoad(tile, x, z, radius, bridge) {
        toLocal(tile, x, z);
        const lowest = ROAD_NEAR + radius;
        const highest = ROAD_FAR - radius;

        // across the road, in the tile's frame: the distance from its north
        // edge (east-west roads), from its west edge (the bridge), from its
        // corner (curves), and the local direction of that distance
        let across;
        let directionX;
        let directionZ;

        if (tile.road === "curve") {
            const fromCornerX = local[0] - TILE;
            const fromCornerZ = local[2] + TILE;
            across = Math.hypot(fromCornerX, fromCornerZ);
            directionX = across > 0 ? fromCornerX / across : 1;
            directionZ = across > 0 ? fromCornerZ / across : 0;
        } else if (tile.road === "crossing" && bridge) {
            across = local[0];
            directionX = 1;
            directionZ = 0;
        } else {
            across = local[2] + TILE;
            directionX = 0;
            directionZ = 1;
        }

        // inside: nothing to do
        if (across >= lowest && across <= highest) {
            return null;
        }

        // brought back to the curb, inward
        const target = across < lowest ? lowest : highest;
        const inward = across < lowest ? 1 : -1;
        shifted[0] = local[0] + directionX * (target - across);
        shifted[1] = 0;
        shifted[2] = local[2] + directionZ * (target - across);

        // into the world: the point, and the inward direction (the tile's
        // matrix only turns and moves: a direction is the difference of two
        // points)
        transformPoint(worldA, tile.matrix, shifted);
        shifted[0] += directionX * inward;
        shifted[2] += directionZ * inward;
        transformPoint(worldB, tile.matrix, shifted);
        correction.x = worldA[0];
        correction.z = worldA[2];
        correction.nx = worldB[0] - worldA[0];
        correction.nz = worldB[2] - worldA[2];
        return correction;
    }

    /**
     * Draws the tiles.
     */
    draw(g) {
        for (const tile of this.tiles) {
            for (const model of tile.models) {
                g.model(model, tile.matrix);
            }
        }
    }
}
