/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// qjsfx build --executable: a game as ONE executable file (user,
// 2026-12-05). A copy of the player (qjsfx-player, next to the tool), the
// package of the game appended, then a trailer the player reads at start
// (player/player_main.cpp):
//
//   [ the player ][ the package ][ "QJSFXPKG" | package size, 8 bytes LE ]
//
// The executable is written to <project>/build/<name>[.exe]. Its package
// has no debug information nor sources, and is not written apart
// (qjsfx:build buildForExecutable). The plugins the game declares are copied
// beside it, into <project>/build/plugins/ (qjsfx:plugins): the player loads
// them from there.
import * as fs from "sys/fs";
import { join, dirname, basename } from "stdlib/path";
import { setIcon } from "sys/executable";
import { pluginLibraryFile, PLUGINS_FOLDER } from "qjsfx:plugins";

const TRAILER_MAGIC = "QJSFXPKG";
const TRAILER_SIZE = 16;

// Where the executables are written, in the project.
const EXECUTABLE_FOLDER = "build";

/**
 * The name of an executable on this system: ".exe" on Windows.
 */
function executableName(name) {
    return process.platform === "win32" ? `${name}.exe` : name;
}

/**
 * The player next to the tool (process.argv[0] is its full path).
 */
export function playerFile() {
    return join(dirname(process.argv[0]), executableName("qjsfx-player"));
}

/**
 * The libraries of the plugins 'plugins' declares (name -> version), next to
 * the tool. Throws an Error naming the first one missing.
 */
function pluginLibraries(plugins) {
    const libraries = Object.keys(plugins).map(name => ({ name, file: pluginLibraryFile(name) }));

    for (const library of libraries) {
        if (!fs.existsSync(library.file)) {
            throw new Error(`no plugin '${library.name}' next to the tool (${library.file})`);
        }
    }

    return libraries.map(library => library.file);
}

/**
 * Copies the libraries 'libraries' into the folder of the plugins of an
 * executable written in 'folder'.
 */
function copyPlugins(libraries, folder) {
    if (libraries.length === 0) {
        return;
    }

    const target = join(folder, PLUGINS_FOLDER);
    fs.mkdirSync(target, { recursive: true });

    for (const library of libraries) {
        fs.writeFileSync(join(target, basename(library)), fs.readFileSync(library));
    }
}

/**
 * Writes the executable of the project 'project' (loadProject) from the
 * bytes of its package 'packageBytes', with the icon 'icon' (readIcon()'s;
 * null: the player's, qjsfx's), and the plugins it declares beside it.
 * Returns { file, size }.
 */
export function makeExecutable(project, packageBytes, icon = null) {
    // the player, and the plugins: all there before anything is written
    const player = playerFile();
    if (!fs.existsSync(player)) {
        throw new Error(`no player next to the tool (${player})`);
    }

    const plugins = pluginLibraries(project.plugins);

    // its copy in the build folder of the project, given the game's icon:
    // Windows writes it into the resources of the file, so before the
    // package is appended (sys/executable)
    const folder = join(project.directory, EXECUTABLE_FOLDER);
    fs.mkdirSync(folder, { recursive: true });
    const file = join(folder, executableName(project.name));
    fs.writeFileSync(file, fs.readFileSync(player));
    if (icon !== null) {
        setIcon(file, icon.data, icon.side);
    }

    const playerBytes = fs.readFileSync(file);

    // the trailer: the magic, then the size of the package (64 bits, little
    // endian)
    const trailer = new Uint8Array(TRAILER_SIZE);
    trailer.set(new TextEncoder().encode(TRAILER_MAGIC), 0);
    new DataView(trailer.buffer).setBigUint64(8, BigInt(packageBytes.length), true);

    // the three, one after the other
    const size = playerBytes.length + packageBytes.length + TRAILER_SIZE;
    const executable = new Uint8Array(size);
    executable.set(playerBytes, 0);
    executable.set(packageBytes, playerBytes.length);
    executable.set(trailer, playerBytes.length + packageBytes.length);

    // written over the copy, its plugins beside it
    fs.writeFileSync(file, executable);
    copyPlugins(plugins, folder);
    return { file, size };
}
