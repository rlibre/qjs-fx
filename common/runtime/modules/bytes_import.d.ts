/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Comes from qjsx.

// The types of the files a program imports: as bytes ({ type: "bytes" }:
// images, fonts, sounds, any data) or as 3D models ({ type: "model" }), so
// that the editor knows them. Not modules of the runtime: wildcard
// declarations, one per extension (TypeScript has no other way).

/**
 * A file of the project imported as bytes:
 *
 * ```js
 * import shipFile from "./ship.png" with { type: "bytes" };
 * import fontFile from "./OpenSans-Regular.ttf" with { type: "bytes" };
 * import boomFile from "./boom.wav" with { type: "bytes" };
 * ```
 *
 * The file is copied into the package by `qjsfx build`, and the array is
 * made over it where the package lies (nothing copied). Read only: never
 * write into the array (the runtime does not stop the write). Only an
 * imported file goes into the package.
 *
 * Give it to `newImage()` (PNG), `newFont()` (TTF, OTF) of `qjsfx/graphics`,
 * `newSound()` (WAV, OGG, MP3, FLAC) of `qjsfx/audio`, or read it yourself.
 * Any file may be imported this way; the common extensions are declared
 * here. For another one, declare it the same way in a `.d.ts` of the
 * project.
 */
declare module "*.bin" {
    /** The bytes of the file. */
    const bytes: Uint8Array;
    export default bytes;
}

declare module "*.png" {
    /** The bytes of the PNG file, for `newImage()`. */
    const bytes: Uint8Array;
    export default bytes;
}

declare module "*.ttf" {
    /** The bytes of the font file, for `newFont()`. */
    const bytes: Uint8Array;
    export default bytes;
}

declare module "*.otf" {
    /** The bytes of the font file, for `newFont()`. */
    const bytes: Uint8Array;
    export default bytes;
}

declare module "*.wav" {
    /** The bytes of the sound file, for `newSound()`. */
    const bytes: Uint8Array;
    export default bytes;
}

declare module "*.ogg" {
    /** The bytes of the sound file, for `newSound()`. */
    const bytes: Uint8Array;
    export default bytes;
}

declare module "*.mp3" {
    /** The bytes of the sound file, for `newSound()`. */
    const bytes: Uint8Array;
    export default bytes;
}

declare module "*.flac" {
    /** The bytes of the sound file, for `newSound()`. */
    const bytes: Uint8Array;
    export default bytes;
}

/**
 * A glTF 2.0 file of the project imported as a 3D model:
 *
 * ```js
 * import roadFile from "./road.gltf" with { type: "model" };
 * const road = newModel(roadFile);
 * ```
 *
 * `qjsfx build` converts it (the meshes of its scene, their colors; its
 * .bin files next to it are read too) into the format `newModel()` of
 * `qjsfx/graphics` reads, and the package holds that. Textures, skins and
 * animations are refused by the build, with the reason.
 */
declare module "*.gltf" {
    /** The model, converted, for `newModel()`. */
    const model: Uint8Array;
    export default model;
}

/**
 * A binary glTF 2.0 file imported as a 3D model (see `*.gltf`).
 */
declare module "*.glb" {
    /** The model, converted, for `newModel()`. */
    const model: Uint8Array;
    export default model;
}

/**
 * A file of the project imported as text (UTF-8):
 *
 * ```js
 * import waterCode from "./water.wgsl" with { type: "text" };
 * ```
 *
 * The file is copied into the package by `qjsfx build`; the import gives its
 * text. Give a `.wgsl` file to `newShader()` of `qjsfx/graphics`. For
 * another extension, declare it the same way in a `.d.ts` of the project.
 */
declare module "*.wgsl" {
    /** The text of the file. */
    const text: string;
    export default text;
}
