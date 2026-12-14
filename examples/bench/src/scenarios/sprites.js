/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Scenario "sprites": N images drawn by g.draw each frame. qjsfx draws in
// immediate mode: every sprite is a call of g.draw at every frame, even a
// sprite that does not move (no sprite is kept from a frame to the next).
// The size is the count of sprites. The scene (places, phases, speeds) comes
// from the seeded generator: the same at each run with the same seed.
import { newImage } from "qjsfx/graphics";
import { WINDOW_HEIGHT, WINDOW_WIDTH } from "../window.js";

// The side of the images, pixels.
const IMAGE_SIZE = 32;

// The images of the variants "textures-...".
const TEXTURE_COUNT = 8;

// The radius of the circles the animated sprites go round, pixels.
const ORBIT = 40;

// The images, made once by prepare(): a white disc with a soft edge (as the
// first version), and TEXTURE_COUNT discs of other colors and rings.
let disc = null;
const textures = [];

/**
 * The pixels of a disc of IMAGE_SIZE pixels, its edge soft over one pixel,
 * in the color (red, green, blue: 0..255), with 'rings' dark rings (0: none).
 */
function discPixels(red, green, blue, rings) {
    const pixels = new Uint8Array(IMAGE_SIZE * IMAGE_SIZE * 4);
    const half = IMAGE_SIZE / 2;

    for (let y = 0; y < IMAGE_SIZE; y++) {
        for (let x = 0; x < IMAGE_SIZE; x++) {
            // the distance to the center, 1 at the edge
            const distance = Math.hypot(x + 0.5 - half, y + 0.5 - half) / half;

            // the rings: every 1 / rings of the radius, darker
            const inRing = rings > 0 && Math.floor(distance * rings * 2) % 2 === 1;
            const shade = inRing ? 0.5 : 1;

            // the color, then the opacity: 1 inside, down to 0 over the last pixel
            const at = (y * IMAGE_SIZE + x) * 4;
            pixels[at] = red * shade;
            pixels[at + 1] = green * shade;
            pixels[at + 2] = blue * shade;
            pixels[at + 3] = 255 * Math.min(1, Math.max(0, (1 - distance) * half));
        }
    }

    return pixels;
}

/**
 * The images of the scenario (in load(): their textures are made on the GPU
 * at their first frame, in a warm-up).
 */
function prepare() {
    disc = newImage(IMAGE_SIZE, IMAGE_SIZE, discPixels(255, 255, 255, 0));

    for (let i = 0; i < TEXTURE_COUNT; i++) {
        // hues around the circle, more rings for each
        const hue = (i / TEXTURE_COUNT) * Math.PI * 2;
        const red = 128 + 127 * Math.cos(hue);
        const green = 128 + 127 * Math.cos(hue + 2.1);
        const blue = 128 + 127 * Math.cos(hue + 4.2);
        textures.push(newImage(IMAGE_SIZE, IMAGE_SIZE, discPixels(red, green, blue, i)));
    }
}

/**
 * The scene of 'count' sprites: places in the window, phases and speeds of
 * their turn, from 'random'.
 */
function newScene(count, random) {
    const scene = {
        count,
        x: new Float64Array(count),
        y: new Float64Array(count),
        phase: new Float64Array(count),
        speed: new Float64Array(count),
        time: 0,
    };

    for (let i = 0; i < count; i++) {
        scene.x[i] = random() * WINDOW_WIDTH;
        scene.y[i] = random() * WINDOW_HEIGHT;
        scene.phase[i] = random() * Math.PI * 2;
        scene.speed[i] = 0.5 + random() * 2;
    }

    return scene;
}

/**
 * The checksum of a scene: its places summed (the same scene for the same
 * seed: the same number).
 */
function sceneChecksum(scene) {
    let sum = 0;

    for (let i = 0; i < scene.count; i++) {
        sum += scene.x[i] + scene.y[i];
    }

    return Math.round(sum);
}

/**
 * The sprites where they are, not turned, white, at 'scale'.
 */
function drawStill(g, scene, scale) {
    g.color(1, 1, 1, 0.8);

    for (let i = 0; i < scene.count; i++) {
        g.draw(disc, scene.x[i], scene.y[i], 0, scale);
    }
}

/**
 * The sprites going round their place and turning (the first version's).
 */
function drawMoving(g, scene) {
    g.color(0.5, 0.6, 0.9, 0.8);

    for (let i = 0; i < scene.count; i++) {
        const angle = scene.phase[i] + scene.speed[i] * scene.time;
        g.draw(disc, scene.x[i] + Math.cos(angle) * ORBIT, scene.y[i] + Math.sin(angle) * ORBIT, angle, 0.5);
    }
}

/**
 * The sprites where they are, each its own color, changing with the time.
 */
function drawColored(g, scene) {
    for (let i = 0; i < scene.count; i++) {
        const angle = scene.phase[i] + scene.speed[i] * scene.time;
        g.color(0.5 + 0.5 * Math.cos(angle), 0.6, 0.5 + 0.5 * Math.sin(angle), 0.8);
        g.draw(disc, scene.x[i], scene.y[i]);
    }
}

/**
 * The sprites where they are, each with the image textures[image[i]], drawn
 * in the order 'order' (indexes of sprites).
 */
function drawTextured(g, scene, image, order) {
    g.color(1, 1, 1, 0.8);

    for (const i of order) {
        g.draw(textures[image[i]], scene.x[i], scene.y[i]);
    }
}

/**
 * A case of 'count' sprites drawn by 'drawScene(g, scene)', blended by
 * 'blend' ("alpha": the default), the scene's time moved by update(dt).
 */
function newSpriteCase(count, random, blend, drawScene) {
    const scene = newScene(count, random);

    return {
        update(dt) {
            scene.time += dt;
        },
        draw(g) {
            g.clear(0.05, 0.05, 0.08);
            g.blend(blend);
            drawScene(g, scene);
        },
        checksum() {
            return sceneChecksum(scene);
        },
    };
}

/**
 * A case of 'count' sprites of TEXTURE_COUNT images, each sprite's image
 * from 'random'; 'sorted': drawn grouped by image, else in the scene's
 * order (the images mixed).
 */
function newTexturedCase(count, random, sorted) {
    // the scene first (the same as the other variants'), then the image of
    // each sprite from the generator
    const image = new Uint8Array(count);
    const order = [];
    const spriteCase = newSpriteCase(count, random, "alpha", (g, scene) => drawTextured(g, scene, image, order));

    for (let i = 0; i < count; i++) {
        image[i] = Math.floor(random() * TEXTURE_COUNT);
        order.push(i);
    }

    // the order: the sprites by image (the scene's order within each), or
    // the scene's
    if (sorted) {
        order.sort((a, b) => image[a] - image[b] || a - b);
    }

    return spriteCase;
}

export const spritesScenario = {
    name: "sprites",
    unit: "sprites",
    needsGpu: true,
    defaultSizes: [100, 500, 1000, 5000, 10000, 20000, 50000, 100000],
    prepare,
    variants: [
        {
            name: "static",
            description: "still sprites, one white image of 32 px, alpha blending",
            create: (count, random) => newSpriteCase(count, random, "alpha", (g, scene) => drawStill(g, scene, 1)),
        },
        {
            name: "animated",
            description: "sprites going round and turning (the first version's), alpha blending",
            create: (count, random) => newSpriteCase(count, random, "alpha", drawMoving),
        },
        {
            name: "colors",
            description: "still sprites, g.color for each, changing with the time",
            create: (count, random) => newSpriteCase(count, random, "alpha", drawColored),
        },
        {
            name: "blend-add",
            description: "as animated, g.blend(\"add\")",
            create: (count, random) => newSpriteCase(count, random, "add", drawMoving),
        },
        {
            name: "blend-multiply",
            description: "as animated, g.blend(\"multiply\")",
            create: (count, random) => newSpriteCase(count, random, "multiply", drawMoving),
        },
        {
            name: "textures-sorted",
            description: `still sprites, ${TEXTURE_COUNT} images, drawn grouped by image`,
            create: (count, random) => newTexturedCase(count, random, true),
        },
        {
            name: "textures-mixed",
            description: `still sprites, ${TEXTURE_COUNT} images, drawn in random order of image`,
            create: (count, random) => newTexturedCase(count, random, false),
        },
        {
            name: "small",
            description: "as static, drawn at 8 px (scale 0.25)",
            create: (count, random) => newSpriteCase(count, random, "alpha", (g, scene) => drawStill(g, scene, 0.25)),
        },
        {
            name: "large",
            description: "as static, drawn at 128 px (scale 4): the GPU's fill rate",
            maxSize: 20000,
            create: (count, random) => newSpriteCase(count, random, "alpha", (g, scene) => drawStill(g, scene, 4)),
        },
    ],
};
