/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

/**
 * Drawing: images, fonts, 3D models, and `g`, the drawing object a program's
 * `draw(g)` receives at each frame.
 *
 * Drawing is in IMMEDIATE mode, as LÖVE: every frame is drawn from nothing by
 * `draw(g)`; nothing drawn stays. Coordinates are in pixels from the top left
 * of the window, colors are 0..1, angles in radians.
 *
 * In a frame, the 3D (`g.model()`) is drawn first, with depth, then the 2D
 * over it, whatever the order of the calls.
 *
 * @example
 * import { newImage, newFont } from "qjsfx/graphics";
 * import shipFile from "./ship.png" with { type: "bytes" };
 * import fontFile from "./OpenSans-Regular.ttf" with { type: "bytes" };
 *
 * let ship, font;
 *
 * export function load() {
 *     ship = newImage(shipFile);
 *     font = newFont(fontFile, 20);
 * }
 *
 * export function draw(g) {
 *     g.clear(0, 0, 0.1);
 *     g.draw(ship, g.width / 2, g.height / 2);
 *     g.font(font);
 *     g.print("Hello", 10, 10);
 * }
 *
 * @module qjsfx/graphics
 */
declare module "qjsfx/graphics" {
    /**
     * The functions the main module of a program may export: the runtime
     * calls them (each is optional). A program can name the type of its
     * functions with it, in a JSDoc comment:
     *
     * ```js
     * /** @type {import("qjsfx/graphics").Game["draw"]} *\/
     * export function draw(g) { ... }
     * ```
     *
     * Their results are not used: an `async` one is not waited for.
     */
    interface Game {
        /**
         * Once, at start, before the first frame.
         */
        load?(): void;

        /**
         * At each frame, before `draw`: `dt` seconds since the previous one.
         */
        update?(dt: number): void;

        /**
         * At each frame: draws it with `g` (see {@link Graphics}).
         */
        draw?(g: Graphics): void;

        /**
         * A key went down, or repeats while it is held (`repeat` true).
         *
         * @param key its name in the keyboard's layout, in lower case: `"a"`,
         *   `"space"`, `"return"`, `"left"`, `"escape"`... (SDL's names; on a
         *   French keyboard the number row keeps the digits: `"1"`, `"2"`...).
         * @param scancode its name by POSITION, as on a QWERTY keyboard (the
         *   key of A on a French keyboard is `"q"`): for controls that must
         *   not depend on the layout (W A S D).
         */
        keypressed?(key: string, scancode: string, repeat: boolean): void;

        /**
         * A key went up (names as {@link keypressed}).
         */
        keyreleased?(key: string, scancode: string): void;

        /**
         * A mouse button went down: 1 left, 2 right, 3 middle; (x, y) in pixels
         * from the top left of the window.
         */
        mousepressed?(x: number, y: number, button: number): void;

        /**
         * A mouse button went up.
         */
        mousereleased?(x: number, y: number, button: number): void;

        /**
         * The mouse moved.
         */
        mousemoved?(x: number, y: number): void;

        /**
         * The wheel turned: `dy` notches away from the user (positive) or
         * towards, `dx` to the right; fractions on a touchpad.
         */
        wheelmoved?(dx: number, dy: number): void;

        /**
         * Text was typed (between `startTextInput()` and `stopTextInput()` of
         * `qjsfx/input`): the characters as text, accents and dead keys
         * resolved.
         */
        textinput?(text: string): void;
    }

    /**
     * A gradient, as the web canvas's: made by {@link newLinearGradient},
     * {@link newRadialGradient} or {@link newConicGradient}, given its color
     * stops, then painted with by `g.gradient()`. Its positions are those of
     * the drawing (the transform applies, as to the shapes).
     */
    class Gradient {
        /**
         * Made by newLinearGradient, newRadialGradient or newConicGradient only.
         */
        private constructor();

        /**
         * A color stop at `offset` (0 the start, 1 the end): before the
         * first stop and after the last, their colors; between two, their
         * mix. Stops of the same offset keep their order (a sharp change).
         *
         * @param color `[red, green, blue, alpha?]`, 0..1 each.
         * @throws RangeError for an offset out of 0..1; TypeError for a
         *   color that is not 3 or 4 numbers.
         */
        addColorStop(offset: number, color: [number, number, number] | [number, number, number, number]): void;
    }

    /**
     * An image, made by {@link newImage}. Drawn by `g.draw()`.
     *
     * Its pixels live on the GPU; dropping the object frees them once no
     * frame draws it any more.
     */
    class Image {
        /**
         * Made by {@link newImage} only.
         */
        private constructor();

        /**
         * Its width in pixels.
         */
        readonly width: number;

        /**
         * Its height in pixels.
         */
        readonly height: number;

        /**
         * Replaces its pixels: all of them, or those of the rectangle
         * `rect` only. `pixels` are RGBA bytes, not premultiplied, row by
         * row (as {@link newImage} takes them), `width` x `height` pixels of
         * the image or of `rect`. They are copied: the program may change
         * them at once. The frames built from now draw the new pixels.
         *
         * @param rect the pixels replaced, all four given; the whole image
         * without it.
         * @throws RangeError when `rect` is not within the image, or when
         * `pixels` holds fewer bytes than needed.
         */
        replacePixels(pixels: Uint8Array, rect?: { x: number; y: number; width: number; height: number }): void;
    }

    /**
     * A font at one size, made by {@link newFont}. Chosen by `g.font()`,
     * drawn by `g.print()`.
     */
    class Font {
        /**
         * Made by {@link newFont} only.
         */
        private constructor();

        /**
         * From one line to the next, in pixels.
         */
        readonly lineHeight: number;

        /**
         * The width of `text` in pixels, as `g.print()` draws it (kerning
         * included).
         */
        width(text: string): number;
    }

    /**
     * A 3D model, made by {@link newModel}. Drawn by `g.model()`.
     *
     * Its vertices live on the GPU; dropping the object frees them once no
     * frame draws it any more.
     */
    class Model {
        /**
         * Made by {@link newModel} only.
         */
        private constructor();

        /**
         * The bounds of its vertices, in its own units (the glTF file's).
         */
        readonly minX: number;
        readonly minY: number;
        readonly minZ: number;
        readonly maxX: number;
        readonly maxY: number;
        readonly maxZ: number;
    }

    /**
     * The drawing object of a frame, given to `draw(g)`.
     *
     * 2D: a current color and a current transform (moved, turned, scaled by
     * `translate`, `rotate`, `scale`, saved and restored by `push` / `pop`)
     * apply to what follows; they start again (white, no transform) at each
     * frame. The edges of rectangles, discs and lines are smoothed.
     *
     * 3D: a camera and a light, kept from frame to frame until changed;
     * models drawn with depth, before the 2D.
     */
    class Graphics {
        /**
         * Given to `draw(g)` only.
         */
        private constructor();

        /**
         * The width of the window this frame, in pixels.
         */
        readonly width: number;

        /**
         * The height of the window this frame, in pixels.
         */
        readonly height: number;

        /**
         * The display scale of the window this frame, as the web's
         * `devicePixelRatio`: 1.5 on a screen set to 150 %. It changes when
         * the window moves to another screen. `width`, `height` and what is
         * drawn stay in pixels of the screen; stdlib/ui works in pixels of
         * this ratio (its components keep their size on every screen).
         */
        readonly devicePixelRatio: number;

        /**
         * The number of the frame being built (the one `update` and `draw`
         * fill now), as `frameTimes()` gives them: from 1, growing by 1 a
         * frame, not started again by a new program in the same qjsfx-run.
         */
        readonly frameNumber: number;

        /**
         * The background of the frame (0..1 each). Black when not called.
         */
        clear(red: number, green: number, blue: number): void;

        /**
         * The color of what follows (0..1 each; `alpha` 1 opaque, 0
         * invisible). Images and text are tinted by it: white draws them as
         * they are.
         */
        color(red: number, green: number, blue: number, alpha?: number): void;

        /**
         * The shapes that follow (rectangles, discs, lines, arcs) painted
         * with `gradient`, until `g.color()`; text and images keep the color.
         * Back to white at each frame.
         */
        gradient(gradient: Gradient): void;

        /**
         * A filled rectangle, its top left at (x, y), its corners rounded by
         * `radius` pixels (default 0: square; at most half its smaller side).
         * A border: a rectangle under another one, smaller by its width.
         */
        rectangle(x: number, y: number, width: number, height: number, radius?: number): void;

        /**
         * What follows is drawn only in the rectangle (x, y, width, height)
         * of the window, in pixels (the transform does not apply to it);
         * `g.clip()` without arguments: the whole window again. The 2D only
         * (not the models). Back to the whole window at each frame.
         *
         * @throws TypeError when some of the four numbers are missing.
         */
        clip(x: number, y: number, width: number, height: number): void;
        clip(): void;

        /**
         * A filled disc.
         */
        circle(x: number, y: number, radius: number): void;

        /**
         * An arc around (x, y): a band `width` pixels wide centered on
         * `radius`, from the angle `from` to `to` (radians, the direction of
         * `rotate`: clockwise on the screen, 0 to the right; either order; a
         * turn or more draws a whole ring). Its ends are cut square across
         * the band; its edges are smoothed.
         */
        arc(x: number, y: number, radius: number, from: number, to: number, width?: number): void;

        /**
         * A line from (x1, y1) to (x2, y2), `width` pixels thick (default 1),
         * square ends.
         */
        line(x1: number, y1: number, x2: number, y2: number, width?: number): void;

        /**
         * An image with its CENTER at (x, y), turned by `angle` radians
         * (clockwise on the screen, default 0) and scaled by `scale` (default
         * 1). Its edges are smoothed only with `"msaa": 4` in the window
         * settings of `qjsfx.json`.
         */
        draw(image: Image, x: number, y: number, angle?: number, scale?: number): void;

        /**
         * Triangles of the program's vertices, in one call: a mesh, a
         * polygon, light (with `blend("add")`). `positions` holds x, y of
         * each vertex (pixels; the transform applies). `colors`, if given,
         * holds r, g, b, a (0..1) of each vertex, multiplied by the current
         * color (without it: the current color); the color is blended
         * across each triangle. `indices`, if given, names three vertices a
         * triangle (a vertex may be in several); without it the vertices go
         * three by three. The clip and the blend mode apply; the edges are
         * smoothed only with msaa.
         *
         * @param colors null or left out: the current color.
         * @param indices null or left out: three vertices a triangle.
         * @throws TypeError when an array is not of its kind.
         * @throws RangeError when the lengths do not match (2 numbers a
         * vertex, 4 colors' numbers a vertex, 3 indices a triangle) or an
         * index names no vertex.
         */
        triangles(positions: Float32Array, colors?: Float32Array | null, indices?: Uint16Array | Uint32Array | null): void;

        /**
         * A line of text in the current font, (x, y) the top left of the line.
         * Nothing without a font (`g.font()`).
         */
        print(text: string, x: number, y: number): void;

        /**
         * The font of what `print()` draws next, kept from frame to frame.
         *
         * @throws TypeError if `font` is not a {@link Font}.
         */
        font(font: Font): void;

        /**
         * How what follows mixes with what is already drawn under it, until
         * the next call or `pop()`; each frame starts in `"alpha"`. Shapes,
         * images and text alike (not the 3D models).
         *
         * - `"alpha"`: it covers what is under it, as far as it is opaque
         *   (paint);
         * - `"add"`: its color is added to what is under it, toward white
         *   (light: glows, fire, sparks);
         * - `"multiply"`: what is under it is multiplied by its color (a
         *   tinted glass: white changes nothing, black darkens all).
         *
         * @throws TypeError for another mode.
         */
        blend(mode: "alpha" | "add" | "multiply"): void;

        /**
         * Draws what follows (shapes, images, text, triangles) with a shader
         * of the program, until the next call or `pop()`; each frame starts
         * with qjsfx's own. The 3D models are not concerned.
         *
         * @param shader null: qjsfx's own shader again.
         * @param params the numbers the shader reads as `params` (16
         *   `vec4f`: `params[0].x` is `params[0]` here), 64 at most, the
         *   others 0. null or left out: all 0.
         * @param images the images the shader reads as `image0` .. `image2`,
         *   3 at most; null in the array or left out: white.
         * @throws TypeError when an argument is not of its kind.
         * @throws RangeError for more than 64 params or 3 images.
         */
        shader(shader: Shader | null, params?: Float32Array | null, images?: (Image | null)[] | null): void;

        /**
         * Saves the current transform, blend mode and shader (32 at most).
         *
         * @throws RangeError when 32 are saved already.
         */
        push(): void;

        /**
         * Restores the transform, blend mode and shader saved last.
         *
         * @throws RangeError when none is saved.
         */
        pop(): void;

        /**
         * Moves what follows by (x, y) pixels.
         */
        translate(x: number, y: number): void;

        /**
         * Turns what follows by `angle` radians, clockwise on the screen,
         * around the current origin.
         */
        rotate(angle: number): void;

        /**
         * Scales what follows (`sy` default `sx`).
         */
        scale(sx: number, sy?: number): void;

        /**
         * The camera of the 3D: two 4 x 4 matrices, column-major, as
         * `qjsfx/math3d` makes them (`lookAt` for the view, `perspective` or
         * `ortho` for the projection). Kept from frame to frame. Without it,
         * both are the identity.
         *
         * @throws TypeError if they are not Float32Arrays of 16.
         */
        camera(view: Float32Array, projection: Float32Array): void;

        /**
         * The light of the 3D: one directional light, (x, y, z) the direction
         * it TRAVELS (made of length 1: `0, -1, 0` falls straight down), and
         * `ambient` the part of light every face gets, lit or not (0..1,
         * default 0.35). Kept from frame to frame.
         *
         * @throws RangeError for a direction of length 0 or an ambient part
         *   out of 0..1.
         */
        light(x: number, y: number, z: number, ambient?: number): void;

        /**
         * Draws a model placed by `matrix` (a 4 x 4 matrix, column-major, from
         * `qjsfx/math3d`; default the identity: where its file put it), lit by
         * the light, seen by the camera. Its faces are drawn from the front
         * only: a matrix that mirrors (a negative scale) hides them.
         *
         * @throws TypeError if `matrix` is not a Float32Array of 16.
         */
        model(model: Model, matrix?: Float32Array): void;
    }

    /**
     * The image of a PNG file given as its bytes (8 or 16 bits per channel,
     * any color type; 16384 pixels a side at most).
     *
     * @param png the bytes of the file, as an import gives them:
     *   `import file from "./ship.png" with { type: "bytes" };`
     * @throws Error with the reason when the file is not a PNG it can read.
     */
    function newImage(png: Uint8Array): Image;

    /**
     * An image of `width` x `height` pixels made from `pixels`: RGBA bytes
     * (not premultiplied), row after row from the top; transparent without
     * them.
     *
     * @throws RangeError for a size out of 1..16384, or too few bytes.
     */
    function newImage(width: number, height: number, pixels?: Uint8Array): Image;

    /**
     * The font of a TTF or OTF file given as its bytes, at `size` pixels per
     * em (1..1000). The bytes are kept as long as the font.
     *
     * @param file as an import gives them:
     *   `import file from "./OpenSans-Regular.ttf" with { type: "bytes" };`
     * @throws Error with the reason when the file is not a font FreeType can
     *   read; RangeError for a size out of 1..1000.
     */
    function newFont(file: Uint8Array, size: number): Font;

    /**
     * The 3D model of a glTF 2.0 file imported with `{ type: "model" }`:
     * `qjsfx build` converts it (the meshes of its scene, their colors;
     * textures and animations are refused by the build).
     *
     * @param file as the import gives it:
     *   `import roadFile from "./road.gltf" with { type: "model" };`
     * @throws Error when the bytes are not such a model (a file imported with
     *   `{ type: "bytes" }`, for instance).
     */
    function newModel(file: Uint8Array): Model;

    /**
     * A shader of the program, made by {@link newShader}. Chosen by
     * `g.shader()`.
     *
     * Dropping the object frees it once no frame draws with it any more.
     */
    class Shader {
        /**
         * Made by {@link newShader} only.
         */
        private constructor();
    }

    /**
     * A shader of the program, from its WGSL: an `effect` function that
     * gets the color of each pixel as qjsfx draws it and returns the color
     * to draw (as LÖVE's `effect`):
     *
     * ```wgsl
     * fn effect(color: vec4f, uv: vec2f, pixel: vec2f) -> vec4f {
     *     return color * vec4f(1.0, 0.5 + 0.5 * sin(params[0].x), 1.0, 1.0);
     * }
     * ```
     *
     * - `color`: the color of the pixel (the texture times the current
     *   color, the edge of the shape smoothed), premultiplied by its alpha;
     * - `uv`: 0..1 across the shape (its box, the square around a disc or a
     *   ring), or the texture's coordinates of an image or text;
     * - `pixel`: the pixel in the window (its middle), pixels from the top
     *   left.
     *
     * The code may use `params` (`array<vec4f, 16>`: the numbers given to
     * `g.shader()`), `screen` (`vec2f`: the window's size, pixels),
     * `texel(uv)` (the image being drawn, read anywhere) and `image0(uv)`,
     * `image1(uv)`, `image2(uv)` (the images given to `g.shader()`; white
     * without). The names starting with `qx` or `QX_` are qjsfx's own.
     *
     * The code may come as a string, or from a `.wgsl` file of the project:
     * `import waterCode from "./water.wgsl" with { type: "text" };`.
     *
     * @throws SyntaxError when the WGSL does not compile, with the
     *   compiler's message (its lines are those of `code`).
     */
    function newShader(code: string): Shader;

    /**
     * A linear gradient from (x1, y1) (offset 0) to (x2, y2) (offset 1).
     */
    function newLinearGradient(x1: number, y1: number, x2: number, y2: number): Gradient;

    /**
     * A radial gradient from the center (x, y) (offset 0) to `radius`
     * (offset 1).
     */
    function newRadialGradient(x: number, y: number, radius: number): Gradient;

    /**
     * A conic gradient around (x, y), from `startAngle` (radians, 0 to the
     * right, the direction of `rotate`: clockwise on the screen) (offset 0)
     * round a whole turn (offset 1).
     */
    function newConicGradient(x: number, y: number, startAngle: number): Gradient;

    /**
     * The times of a frame drawn, in milliseconds (see `frameTimes`).
     */
    interface FrameTime {
        /** Its number (`g.frameNumber` while it was built). */
        frame: number;
        /**
         * The time since the previous frame began to be drawn: the frame
         * time as the screen sees it. 0 for the first frame of the program.
         */
        intervalMs: number;
        /** `update(dt)` + `draw(g)`, on the thread of the program. */
        jsMs: number;
        /**
         * Its drawing on the render thread, wall time: the commands made
         * and sent to the GPU, the image presented, and any wait for the GPU
         * or the vertical blank. Not the GPU's own time, which qjsfx does
         * not measure. Its parts follow (their sum is a little less).
         */
        renderMs: number;
        /**
         * The wait for the window's next image: the vertical blank with
         * vsync, or the GPU still drawing the previous frame (qjsfx lets
         * the GPU hold one frame at most).
         */
        acquireMs: number;
        /** The images' textures, the vertices and indices written for the GPU. */
        uploadMs: number;
        /** The drawing commands recorded (one draw call per batch), then submitted. */
        encodeMs: number;
        /** The image presented. */
        presentMs: number;
        /**
         * The frame's batches: one draw call each. A batch ends when the
         * image, the clip, the blend mode or the shader changes from one
         * drawing to the next.
         */
        batches: number;
    }

    /**
     * The times of the frames drawn since the last call (since the program
     * started for the first one), the oldest first; `lost` counts those
     * overwritten before being read (the last 512 are kept: call it at each
     * frame). While the render thread draws a frame the program builds the
     * next one: the frames come here one or two frames late.
     *
     * @example
     * export function update(dt) {
     *     for (const time of frameTimes().frames) {
     *         intervals.push(time.intervalMs);
     *     }
     * }
     */
    function frameTimes(): { frames: FrameTime[]; lost: number };
}
