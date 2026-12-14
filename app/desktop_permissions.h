/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Comes from qjsx.

// The permissions of a program run by qjsfx-run, on Deno's model (qjsx's
// doc/architecture.md 6.7): nothing is allowed unless granted, by the
// "desktop" section of its manifest, copied from qjsfx.json by qjsfx build
// (applyDesktopSection), plus the options of qjsfx-run if any:
//
//       "desktop": {
//           "rootFolder": "${userAppDataFolder}",
//           "permissions": { "read": ["${rootFolder}", "${executableFolder}/config"],
//                            "write": ["${rootFolder}"], "net": ["api.example.com:443"],
//                            "env": ["HOME"] }
//       }
//
//     each kind is a list or true (everything); a path starts with a
//     variable or is absolute. A root folder without "permissions" may be
//     read, not written.
//
// The root folder is the program's process.cwd() (relative fs paths resolve
// there); it comes from --qjsfx-root-folder=<folder>, else the environment
// variable QJSFX_ROOT_FOLDER, else "rootFolder" of the manifest. A root at
// the root of a file system ("/", "C:/") is refused.
#pragma once

#include <stddef.h>
#include <stdint.h>

#include "permissions.h"

namespace desktop {

// The root folder on the command line of qjsfx-run (before the package: the
// program does not see it).
const char *const ROOT_FOLDER_OPTION = "--qjsfx-root-folder=";

/**
 * Reads one option of qjsfx-run (given before the package) into
 * *permissions, or the root folder into *rootFolder (borrowed from 'word'):
 *   -A, --allow-all                      everything
 *   -R, --allow-read[=folder,...]        read (everywhere without a list)
 *   -W, --allow-write[=folder,...]       write
 *   -N, --allow-net[=host[:port],...]    network
 *   -E, --allow-env[=NAME,...]           environment variables
 *   --allow-plugins[=name,...]           plugins (all without a list)
 *   --allow-camera                       the cameras
 *   --qjsfx-root-folder=<folder>         root folder (process.cwd())
 * Returns false if 'word' is not one of them, or after printing why its
 * value is wrong (*known tells which).
 */
bool readRunOption(const char *word, rt::Permissions *permissions, const char **rootFolder, bool *known);

/**
 * Completes the permissions of a package run from the "desktop" section of
 * its manifest: root folder (option, then QJSFX_ROOT_FOLDER, then the
 * manifest), variables, granted kinds. 'programFolder' is
 * ${executableFolder}: the folder of the package file. False after printing
 * why: the run must not start.
 */
bool applyDesktopSection(const uint8_t *package, size_t size, const char *programFolder, const char *rootOption,
                         rt::Permissions *permissions);

/**
 * The folder of the file 'path' (its real path without the last component;
 * malloc'd, freed by the caller), or nullptr.
 */
char *folderOf(const char *path);

} // namespace desktop
