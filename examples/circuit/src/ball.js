/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The marble: pushed by the player, it keeps its speed (a little friction),
// slows going up a ramp and speeds down it, bounces on the curbs, and turns
// as it rolls. Its movement is in the ground's plane (x, z); its height
// follows the road. Everything here reuses its arrays: nothing is made per
// frame.
import { newModel } from "qjsfx/graphics";
import { identity, translate, rotateX, rotateY, multiply, scale } from "qjsfx/math3d";
import ballFile from "./models/ball.gltf" with { type: "model" };

// The marble and how it moves (units per second, per second squared).
const RADIUS = 0.3;
const PUSH = 12;
const FRICTION = 0.5;           // the speed lost per second, as a fraction (e^-FRICTION)
const GRAVITY = 7;              // along a slope: a rolling ball, 5/7 of g
const BOUNCE = 0.5;             // the speed kept across a curb after a bounce
const STEP = 1 / 240;           // the physics advances in steps of at most this
const MAX_FRAME = 1 / 20;       // a longer frame (a pause, the debugger) is cut to this
const SLOPE_PROBE = 0.05;       // the distance of the height differences giving the slope

export class Ball {
    /**
     * A marble at rest at the world point (x, z) of 'track'.
     */
    constructor(track, x, z) {
        this.track = track;
        this.model = newModel(ballFile);
        this.x = x;
        this.z = z;
        this.vx = 0;
        this.vz = 0;
        this.bridge = false;
        this.tile = track.tileAt(x, z);
        this.y = track.heightAt(this.tile, x, z, false) + RADIUS;

        // its turning, and what draw() builds from it
        this.turning = identity(new Float32Array(16));
        this.roll = new Float32Array(16);
        this.matrix = new Float32Array(16);
    }

    /**
     * Its speed (units per second).
     */
    speed() {
        return Math.hypot(this.vx, this.vz);
    }

    /**
     * Moves it by 'dt' seconds, pushed along (pushX, pushZ) (length 0 to 1).
     */
    update(dt, pushX, pushZ) {
        let left = Math.min(dt, MAX_FRAME);

        while (left > 0) {
            const step = Math.min(left, STEP);
            this.advance(step, pushX, pushZ);
            left -= step;
        }
    }

    /**
     * One step: the forces, the move, the curbs, the height, the rolling.
     */
    advance(dt, pushX, pushZ) {
        const track = this.track;

        // the push, and the slope pulling it down (the road's height around it)
        const slopeX = (track.heightAt(this.tile, this.x + SLOPE_PROBE, this.z, this.bridge)
                        - track.heightAt(this.tile, this.x - SLOPE_PROBE, this.z, this.bridge)) / (2 * SLOPE_PROBE);
        const slopeZ = (track.heightAt(this.tile, this.x, this.z + SLOPE_PROBE, this.bridge)
                        - track.heightAt(this.tile, this.x, this.z - SLOPE_PROBE, this.bridge)) / (2 * SLOPE_PROBE);
        this.vx += (pushX * PUSH - slopeX * GRAVITY) * dt;
        this.vz += (pushZ * PUSH - slopeZ * GRAVITY) * dt;

        const kept = Math.exp(-FRICTION * dt);
        this.vx *= kept;
        this.vz *= kept;

        // the move; off the track (it should not be), back where it was
        const fromX = this.x;
        const fromZ = this.z;
        this.x += this.vx * dt;
        this.z += this.vz * dt;

        const tile = track.tileAt(this.x, this.z);
        if (tile === null || tile.road === null) {
            this.x = fromX;
            this.z = fromZ;
            this.vx = -this.vx;
            this.vz = -this.vz;
            return;
        }

        // a new tile: on the bridge or under it is decided as it enters
        if (tile !== this.tile) {
            this.tile = tile;
            this.bridge = track.onBridge(tile, this.y - RADIUS);
        }

        // the curbs: back inside, the speed across them turned back and lowered
        const bounce = track.keepOnRoad(tile, this.x, this.z, RADIUS, this.bridge);
        if (bounce !== null) {
            this.x = bounce.x;
            this.z = bounce.z;
            const across = this.vx * bounce.nx + this.vz * bounce.nz;
            if (across < 0) {
                this.vx -= (1 + BOUNCE) * across * bounce.nx;
                this.vz -= (1 + BOUNCE) * across * bounce.nz;
            }
        }

        // on the road, then turned by the distance it rolled
        this.y = track.heightAt(tile, this.x, this.z, this.bridge) + RADIUS;
        this.rollBy(this.x - fromX, this.z - fromZ);
    }

    /**
     * Turns it as it rolls (dx, dz): about the horizontal axis across its
     * way, by the distance over its radius. The way is brought onto z by a
     * turn about y, the roll is about x, then the way is turned back.
     */
    rollBy(dx, dz) {
        const distance = Math.hypot(dx, dz);
        if (distance === 0) {
            return;
        }

        const heading = Math.atan2(dx, dz);
        identity(this.roll);
        rotateY(this.roll, this.roll, heading);
        rotateX(this.roll, this.roll, distance / RADIUS);
        rotateY(this.roll, this.roll, -heading);
        multiply(this.turning, this.roll, this.turning);
        this.straighten();
    }

    /**
     * Keeps its turning a pure rotation: the float errors of many products
     * would slowly stretch it (its three columns made of length 1 and
     * perpendicular again).
     */
    straighten() {
        const m = this.turning;

        // x axis: length 1
        let length = Math.hypot(m[0], m[1], m[2]);
        m[0] /= length;
        m[1] /= length;
        m[2] /= length;

        // y axis: without its part along x, length 1
        const along = m[4] * m[0] + m[5] * m[1] + m[6] * m[2];
        m[4] -= along * m[0];
        m[5] -= along * m[1];
        m[6] -= along * m[2];
        length = Math.hypot(m[4], m[5], m[6]);
        m[4] /= length;
        m[5] /= length;
        m[6] /= length;

        // z axis: x cross y
        m[8] = m[1] * m[6] - m[2] * m[5];
        m[9] = m[2] * m[4] - m[0] * m[6];
        m[10] = m[0] * m[5] - m[1] * m[4];
    }

    /**
     * Draws it: placed, turned, at its size (the model is of radius 1).
     */
    draw(g) {
        identity(this.matrix);
        translate(this.matrix, this.matrix, this.x, this.y, this.z);
        multiply(this.matrix, this.matrix, this.turning);
        scale(this.matrix, this.matrix, RADIUS, RADIUS, RADIUS);
        g.model(this.model, this.matrix);
    }
}
