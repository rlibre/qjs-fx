/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The three cameras of the circuit:
//   1  free: around the track; dragging with the left button turns it, the
//      wheel brings it closer or further;
//   2  isometric: a fixed parallel view from the south-east corner;
//   3  following the marble: behind it, looking where it goes, or (space)
//      at a fixed distance, from above and to the side, as in the old
//      marble games.
// Each frame the camera gives the matrices of g.camera() and the direction
// "ahead" on the ground, along which the arrows push the marble.
import { lookAt, perspective, ortho } from "qjsfx/math3d";

export const CAMERA_FREE = 1;
export const CAMERA_ISOMETRIC = 2;
export const CAMERA_FOLLOW = 3;

// The free camera.
const FIELD_OF_VIEW = Math.PI / 3;
const MIN_DISTANCE = 8;
const MAX_DISTANCE = 80;
const TURN_PER_PIXEL = 0.008;
const ZOOM_PER_NOTCH = 0.9;

// The isometric camera: from the corner, 35.26 degrees above the ground.
const ISOMETRIC_DISTANCE = 40;
const ISOMETRIC_ELEVATION = Math.atan(1 / Math.SQRT2);
const ISOMETRIC_HALF_HEIGHT = 12;

// The following camera: behind (its distance, its height, how fast it
// swings round behind the marble), or fixed (its offset from the marble).
const BEHIND_DISTANCE = 4.5;
const BEHIND_HEIGHT = 2.2;
const BEHIND_SWING = 3;
const BEHIND_MIN_SPEED = 0.3;
const FIXED_OFFSET = [5, 7, 7];
const FOLLOW_FIELD_OF_VIEW = Math.PI / 3.5;

export class Cameras {
    /**
     * The cameras of a track whose center is (centerX, centerZ).
     */
    constructor(centerX, centerZ) {
        this.mode = CAMERA_FOLLOW;
        this.behind = true;
        this.center = new Float32Array([centerX, 0, centerZ]);
        this.orbit = { angle: 0.6, pitch: 0.75, distance: 34 };
        this.heading = Math.PI / 2;      // where the "behind" camera looks, about y (0: towards +z; at first east)
        this.view = new Float32Array(16);
        this.projection = new Float32Array(16);
        this.eye = new Float32Array(3);
        this.target = new Float32Array(3);
        this.up = new Float32Array([0, 1, 0]);
        this.aheadX = 0;                 // "ahead" on the ground, length 1
        this.aheadZ = -1;
    }

    /**
     * The name of the camera shown, for the screen.
     */
    name() {
        if (this.mode === CAMERA_FREE) {
            return "libre (glisser, molette)";
        }

        if (this.mode === CAMERA_ISOMETRIC) {
            return "isométrique";
        }

        return this.behind ? "derrière la bille (espace)" : "au-dessus de la bille (espace)";
    }

    /**
     * Space: the following camera between behind and above.
     */
    toggleFollow() {
        if (this.mode === CAMERA_FOLLOW) {
            this.behind = !this.behind;
        }
    }

    /**
     * A drag of (dx, dy) pixels turns the free camera.
     */
    drag(dx, dy) {
        if (this.mode !== CAMERA_FREE) {
            return;
        }

        this.orbit.angle -= dx * TURN_PER_PIXEL;
        this.orbit.pitch = Math.min(1.5, Math.max(0.1, this.orbit.pitch + dy * TURN_PER_PIXEL));
    }

    /**
     * The wheel brings the free camera closer or further.
     */
    zoom(notches) {
        const distance = this.orbit.distance * Math.pow(ZOOM_PER_NOTCH, notches);
        this.orbit.distance = Math.min(MAX_DISTANCE, Math.max(MIN_DISTANCE, distance));
    }

    /**
     * The camera of this frame, 'ball' followed, for a window of 'aspect'
     * (width / height), 'dt' seconds after the previous one.
     */
    update(ball, aspect, dt) {
        if (this.mode === CAMERA_FREE) {
            this.placeFree(aspect);
        } else if (this.mode === CAMERA_ISOMETRIC) {
            this.placeIsometric(aspect);
        } else {
            this.placeFollowing(ball, aspect, dt);
        }

        // "ahead": from the eye towards the target, on the ground
        const dx = this.target[0] - this.eye[0];
        const dz = this.target[2] - this.eye[2];
        const length = Math.hypot(dx, dz);
        if (length > 0) {
            this.aheadX = dx / length;
            this.aheadZ = dz / length;
        }
    }

    /**
     * On a sphere around the track's center.
     */
    placeFree(aspect) {
        const { angle, pitch, distance } = this.orbit;
        this.target.set(this.center);
        this.eye[0] = this.center[0] + Math.cos(pitch) * Math.sin(angle) * distance;
        this.eye[1] = Math.sin(pitch) * distance;
        this.eye[2] = this.center[2] + Math.cos(pitch) * Math.cos(angle) * distance;
        lookAt(this.view, this.eye, this.target, this.up);
        perspective(this.projection, FIELD_OF_VIEW, aspect, 0.5, 300);
    }

    /**
     * From the south-east corner, parallel.
     */
    placeIsometric(aspect) {
        const across = ISOMETRIC_DISTANCE * Math.cos(ISOMETRIC_ELEVATION) / Math.SQRT2;
        this.target.set(this.center);
        this.eye[0] = this.center[0] + across;
        this.eye[1] = ISOMETRIC_DISTANCE * Math.sin(ISOMETRIC_ELEVATION);
        this.eye[2] = this.center[2] + across;
        lookAt(this.view, this.eye, this.target, this.up);
        const half = ISOMETRIC_HALF_HEIGHT;
        ortho(this.projection, -half * aspect, half * aspect, -half, half, 1, 200);
    }

    /**
     * Behind the marble (swinging round to where it rolls) or above it.
     */
    placeFollowing(ball, aspect, dt) {
        this.target[0] = ball.x;
        this.target[1] = ball.y;
        this.target[2] = ball.z;

        if (this.behind) {
            // the heading turns towards the marble's way, when it rolls
            if (ball.speed() > BEHIND_MIN_SPEED) {
                const wanted = Math.atan2(ball.vx, ball.vz);
                let turn = wanted - this.heading;
                turn = Math.atan2(Math.sin(turn), Math.cos(turn));
                this.heading += turn * Math.min(1, BEHIND_SWING * dt);
            }

            this.eye[0] = ball.x - Math.sin(this.heading) * BEHIND_DISTANCE;
            this.eye[1] = ball.y + BEHIND_HEIGHT;
            this.eye[2] = ball.z - Math.cos(this.heading) * BEHIND_DISTANCE;
        } else {
            this.eye[0] = ball.x + FIXED_OFFSET[0];
            this.eye[1] = ball.y + FIXED_OFFSET[1];
            this.eye[2] = ball.z + FIXED_OFFSET[2];
        }

        lookAt(this.view, this.eye, this.target, this.up);
        perspective(this.projection, FOLLOW_FIELD_OF_VIEW, aspect, 0.2, 300);
    }
}
