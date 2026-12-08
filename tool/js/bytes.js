/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Comes from qjsx.

// Imports of bytes: a program imports a file of the project as its bytes,
//
//   import ship from "./images/ship.png" with { type: "bytes" };
//
// and gets a Uint8Array over them ('default', the only export). The file is
// copied as it is into the package, entry "bytes/<module name>", stored and
// aligned on 8 bytes: qjsfx-run makes the array over the entry where the
// package lies, without copying it (common/runtime/program.cpp). Images
// (PNG) and fonts come in this way, and are decoded by qjsfx-run
// (newImage(bytes), newFont(bytes, size)). The module is named like the modules of the
// program, by its path in the project, resolved against its importer.
//
// The manifest lists the files under "bytes": [{ path, size, hash }], and
// their content is part of the build id of the package.
//
// A module of a library imports bytes the same way: "./font.ttf" in the
// module "ui/theme" is the module "ui/font.ttf".
// 'qjsfx mklib' reads the file next to the source of the module (the same
// relative specifier, resolved against the source file) and stores it in the
// .qjslib, entry "bytes/<module name>", aligned like here; the manifest of
// the library lists it (qjsfx:library). 'qjsfx build' takes it from there, and
// only for a library module that is in the package: a file that no packaged
// module imports never goes into a package. Its name must stay in the
// library ("ui/...").
//
// A 3D model is imported the same way with { type: "model" } (qjsfx:model):
// its glTF file is converted here and the package holds the converted bytes,
// under the same entry name; newModel(bytes) reads them.
//
// A text (user, 2026-12-08: the WGSL of a shader) is imported the same way
// with { type: "text" }: the file goes into the package as it is, and
// qjsfx-run gives a string of its UTF-8 instead of an array.
//
// qjsx also had { type: "image" } (PNG converted by the tool for its small
// displays): not in qjsfx, qjsfx-run decodes the PNG itself.
//
// Known limit: the bytes are read-only, but nothing says so to the program
// (the engine has no immutable ArrayBuffer): writing into the array is an
// error that is not detected.
import * as fs from "sys/fs";
import { join } from "stdlib/path";
import { sha256 } from "sys/crypto";
import { hex } from "qjsfx:util";
import { MODEL_TYPE, convertModel } from "qjsfx:model";

// The values of the attribute 'type' that import a file: as its bytes, as
// a 3D model converted at build (qjsfx:model), or as its text.
export const BYTES_TYPE = "bytes";
const TEXT_TYPE = "text";
const IMPORT_TYPES = [BYTES_TYPE, MODEL_TYPE, TEXT_TYPE];

// Prefix of the entries of the package that hold the files, and their
// alignment in the archive (qjsfx-run reads them where the package lies).
export const BYTES_PREFIX = "bytes/";
export const BYTES_ALIGNMENT = 8;

// The outline of a module of bytes (see tool/compiler_module.cpp),
// for qjsfx:prune: it exports 'default' only, declares and imports nothing.
const BYTES_OUTLINE = {
    statements: [],
    imports: [],
    exports: [{ exported: "default", local: "*default*", module: null, start: 0, end: 0 }],
    requests: [],
    hasEval: false,
};

/**
 * What the import attributes of an import ask for: null for a module (no
 * 'with' clause: 'attributes' null), else the type of the file
 * (IMPORT_TYPES).
 * Any other attribute or type is an error at 'place' ("file:line:column").
 */
export function importType(attributes, place) {
    // no 'with' clause: a module
    if (attributes === null) {
        return null;
    }

    // 'type' is the only attribute
    const known = IMPORT_TYPES.map(type => `"${type}"`).join(" or ");
    for (const key of Object.keys(attributes)) {
        if (key !== "type") {
            throw new Error(`${place}: unsupported import attribute '${key}' (the only one is type: ${known})`);
        }
    }

    // and one of the known types its value
    if (!IMPORT_TYPES.includes(attributes.type)) {
        throw new Error(`${place}: unsupported import type '${attributes.type}' (known: ${known})`);
    }

    return attributes.type;
}

/**
 * The file of an import of bytes ({ specifier, name, type,
 * place } of compileModule().imports) in the project 'directory', at 'path'
 * in the project: the module name for a program (named by their paths), the
 * path next to the source file for a library (see the top of the file).
 * Returns { name, data, record }: 'name' is the module name, 'data' the
 * bytes of the file, 'record' its record of the
 * manifest of a package ({ path: the module name, size, hash }). The
 * specifier must be relative, the file inside the project.
 */
export function readBytesFile(directory, path, imported) {
    // "./file.bin" or "../file.bin", relative to its importer
    if (!imported.specifier.startsWith(".")) {
        throw new Error(`${imported.place}: an import of bytes names a file relative to its module ("./file.bin"), not '${imported.specifier}'`);
    }

    // a path that goes up out of the project is refused (the normalizer
    // keeps the ".." it cannot resolve)
    const leavesProject = path.split("/").includes("..");
    if (leavesProject) {
        throw new Error(`${imported.place}: '${imported.specifier}' is outside the project`);
    }

    // the file must exist
    const file = join(directory, path);
    const isFile = fs.existsSync(file) && fs.statSync(file).isFile();
    if (!isFile) {
        throw new Error(`${imported.place}: no file '${path}' for this import of bytes`);
    }

    // its bytes, as they are (a model: converted), and what the manifest
    // says of them
    const fileData = fs.readFileSync(file);
    const isModel = imported.type === MODEL_TYPE;
    const data = isModel ? convertModel(directory, path, fileData, imported.place) : fileData;
    return bytesFile(imported.name, data, hex(sha256(data)));
}

/**
 * A file imported as bytes, as readBytesFile() gives it: { name, data,
 * record }, from its module name, its bytes and their sha256 in hex.
 */
export function bytesFile(name, data, hash) {
    const record = { path: name, size: data.length, hash };
    return { name, data, record };
}

/**
 * A module of bytes as qjsfx:prune reads the modules of a package: no source,
 * no import, 'default' as its only export.
 */
export function bytesModule(name) {
    return { script: { path: name }, source: "", imports: [], outline: BYTES_OUTLINE };
}

/**
 * The entry of the package that holds a file read by readBytesFile().
 */
export function bytesEntry(bytesFile) {
    return { name: `${BYTES_PREFIX}${bytesFile.name}`, data: bytesFile.data, align: BYTES_ALIGNMENT };
}
