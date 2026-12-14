/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Comes from qjsx.

// qjsfx build: compiles the project into a .qjspkg package.
//
// Package content (zip, entries stored):
//   manifest.json          format, name, buildId, created, compiler, bytecode
//                          (version), main, window, desktop, plugins, libraries[], natives[], scripts[],
//                          bytes[] ({ path, size, hash } of each file imported as bytes),
//                          icon (ICON_ENTRY when the project has one)
//   bytecode/<name>.qbc    bytecode without debug info (what qjsfx-run runs):
//                          no source text, positions nor variable names; the
//                          module name and the function numbers stay
//   debug/<name>.json      debug sidecar of the script
//   names.bin              the names the bytecode is linked to (see linkModules)
//   icon.png               the icon of the game ("icon" of qjsfx.json, icon.js)
//   src/<path>             exact copy of the compiled source
//   bytes/<path>           a file imported with { type: "bytes" }, as it is,
//                          aligned on 8 bytes (qjsfx:bytes); <path> is its
//                          module name: its path in the project, or
//                          "<library>/..." for a file of a library, taken from
//                          the .qjslib when a module of the package imports it
//
// The modules of the package:
//   - the modules of the program: every file of 'sources', named by its path
//     in the project ("src/main.js");
//   - the library modules they import ("stdlib/path"), and those these
//     import in turn, taken from the .qjslib libraries (the standard one and
//     those of 'libraries', see qjsfx:library). qjsfx-run has no compiler
//     and no JS of its own: it finds them in the package like any other
//     module.
// Then every imported name is checked, and the top-level declarations that
// nothing uses are left out of every module (qjsfx:prune).
// Every import is followed when the package is built, which is why 'import()'
// is refused (qjsfx:compile). A name that is neither a module of the program
// nor of a library is a native module (sys/..., qjsfx/...): it is listed in
// manifest.natives and must exist in qjsfx-run.
//
// manifest.bytecode is the version of the bytecode of the package: qjsfx-run
// refuses a package that holds another version than the one its engine
// reads. A library made by another compiler is not refused: it holds its
// sources, so its modules are compiled again (a note says so).
//
// The package appended to an executable (qjsfx build --executable,
// buildForExecutable()) has neither debug/ nor src/, and its manifest's
// scripts no 'debug' nor 'source' (user, 2026-12-08): only the debugger
// reads them, and the player has none; the sources stay out of the game
// given away. It is not written as a .qjspkg.
//
// Identifiers (those of a script are in qjsfx:compile):
//   package buildId = first 32 hex digits of sha256 over the scripts' ids,
//   the main module and the hashes of the files imported as bytes
import * as fs from "sys/fs";
import { join, resolve } from "stdlib/path";
import { sha256 } from "sys/crypto";
import { writeZip } from "qjsfx:zip";
import { matchFiles } from "qjsfx:glob";
import { loadProject, PROJECT_FILE } from "qjsfx:project";
import { readIcon, ICON_ENTRY } from "qjsfx:icon";
import { hex, encodeText } from "qjsfx:util";
import { compileModule, compilerId, BYTECODE_VERSION } from "qjsfx:compile";
import { link, engineNames } from "sys/compiler";
import { checkImports, pruneModules } from "qjsfx:prune";
import { readBytesFile, bytesModule, bytesEntry } from "qjsfx:bytes";
import { pluginOf } from "qjsfx:plugins";
import {
    readLibrary, libraryModule, libraryBytesFile, libraryOf, isNativeModule, bareNameError, madeByThisCompiler,
    standardLibraryFile, STANDARD_LIBRARY, NATIVE_PREFIXES,
} from "qjsfx:library";

export const PACKAGE_FORMAT = 1;

// Entry of the names of the package (see linkModules), and its alignment in
// the archive: the engine uses it where the package lies.
export const NAMES_ENTRY = "names.bin";
const NAMES_ALIGNMENT = 8;

/**
 * Links the modules of the package (sys/compiler link()): every name they
 * use gets one number for the whole package, their bytecode is written with
 * these numbers ('bytecode' of each module is replaced) and the names go in
 * one entry. qjsfx-run then runs the bytecode where the package lies and
 * makes none of these names again. Returns the entry of the names.
 */
function linkModules(modules) {
    // one numbering of the names for all the modules
    const linked = link(modules.map(module => module.bytecode));

    // each module gets its bytecode written with these numbers
    modules.forEach((module, index) => {
        module.bytecode = linked.modules[index];
    });

    return { name: NAMES_ENTRY, data: linked.names, align: NAMES_ALIGNMENT };
}

/**
 * A module of the program, compiled from its file: what goes into the
 * package ('script' is its record in the manifest).
 */
function programModule(directory, path) {
    // compile its file
    const source = fs.readFileSync(join(directory, path), "utf8");
    const compiled = compileModule(path, source);

    // its record of the manifest, named by its path
    const script = {
        path,
        module: true,
        buildId: compiled.buildId,
        sourceHash: compiled.sourceHash,
        bytecode: `bytecode/${path}.qbc`,
        debug: `debug/${path}.json`,
        source: `src/${path}`,
    };

    return {
        script,
        source,
        bytecode: compiled.bytecode,
        sidecar: compiled.sidecar,
        imports: compiled.imports,
        warnings: compiled.warnings,
        outline: compiled.outline,
    };
}

/**
 * A module of a library, as it goes into the package: same shape as
 * programModule(); its record says which library it comes from.
 */
function packagedLibraryModule(library, name) {
    // the module, compiled again when the library cannot give it as it is
    const module = libraryModule(library, name);

    // its record of the manifest, with the library it comes from
    const script = {
        path: name,
        module: true,
        library: library.name,
        buildId: module.buildId,
        sourceHash: module.sourceHash,
        bytecode: `bytecode/${name}.qbc`,
        debug: `debug/${name}.json`,
        source: `src/${name}.js`,
    };

    return {
        script,
        source: module.source,
        bytecode: module.bytecode,
        sidecar: module.sidecar,
        imports: module.imports,
        warnings: module.warnings,
        outline: module.outline,
    };
}

/**
 * The modules of the package as qjsfx:prune reads them: the compiled ones,
 * then the files imported as bytes, modules that export 'default' only.
 */
function modulesWithBytes(packaged, bytesFiles) {
    const modules = new Map(packaged);

    for (const name of bytesFiles.keys()) {
        modules.set(name, bytesModule(name));
    }

    return modules;
}

/**
 * Leaves out of the modules of the package the top-level declarations
 * nothing uses (qjsfx:prune): each module that changes is compiled again from
 * its source with them replaced by spaces; the package keeps its original
 * source (the positions are the same), which the debugger shows. The
 * exports of the main module 'main' are used (qjsfx-run calls them). Returns
 * the notes that say what was left out. A module of bytes never changes.
 */
function leaveOutUnused(packaged, bytesFiles, main) {
    const notes = [];

    for (const change of pruneModules(modulesWithBytes(packaged, bytesFiles), main)) {
        // compile the module again from its pruned source
        const module = packaged.get(change.name);
        const compiled = compileModule(change.name, change.source);
        module.bytecode = compiled.bytecode;
        module.script.buildId = compiled.buildId;
        module.sidecar = { ...compiled.sidecar, sourceHash: module.script.sourceHash };

        // say what was left out
        if (change.removed.length > 0) {
            notes.push(`${change.name}: left out, not used: ${change.removed.join(", ")}`);
        }
    }

    return notes;
}

/**
 * The libraries the program may import, Map(name -> library): the standard
 * one, when its file is there, then those of 'libraries' in qjsfx.json.
 */
function loadLibraries(project) {
    // the files: the standard library first, when there
    const files = project.libraries.map(path => resolve(project.directory, path));
    const standard = standardLibraryFile();
    if (fs.existsSync(standard)) {
        files.unshift(standard);
    }

    const libraries = new Map();

    for (const file of files) {
        // read it: its name must not be a native prefix
        const library = readLibrary(file);
        if (NATIVE_PREFIXES.includes(library.name)) {
            throw new Error(`${file}: a library cannot be named '${library.name}', the prefix of the native modules`);
        }

        // nor the name of another library
        const sameName = libraries.get(library.name);
        if (sameName !== undefined) {
            throw new Error(`two libraries are named '${library.name}': ${sameName.file} and ${file}`);
        }

        libraries.set(library.name, library);
    }

    return libraries;
}

/**
 * What 'importer' imports, when it is not already in the package: a native
 * module (sys/..., qjsfx/..., plugin/...), added to 'natives' (nothing is
 * returned), or a module of a library, returned to be added. Anything else is
 * an error, and so is the module of a plugin the program does not declare
 * ('plugins': the "plugins" of qjsfx.json).
 */
function importedModule(importer, imported, libraries, natives, plugins) {
    const where = `${importer.script.path} imports '${imported.specifier}'`;

    // the module of a plugin: its plugin declared by the program
    const plugin = pluginOf(imported.name);
    const isUndeclaredPlugin = plugin !== undefined && !Object.hasOwn(plugins, plugin);
    if (isUndeclaredPlugin) {
        throw new Error(`${where}: the plugin '${plugin}' is not declared ('plugins' in ${PROJECT_FILE})`);
    }

    // a native module: qjsfx-run has it (an unknown one fails when the
    // package starts)
    if (isNativeModule(imported.name)) {
        natives.add(imported.name);
        return undefined;
    }

    const libraryName = libraryOf(imported.name);
    const library = libraries.get(libraryName);

    // a module of a known library
    if (library !== undefined) {
        if (!library.modules.has(imported.name)) {
            throw new Error(`${where}: the library '${library.name}' (${library.file}) has no such module`);
        }

        return packagedLibraryModule(library, imported.name);
    }

    // a relative import can only be a module of the program: not found
    if (imported.specifier.startsWith(".")) {
        throw new Error(`${where}: no module '${imported.name}' among the sources`);
    }

    // "<library>/<module>" of a library that is not there
    if (libraryName === STANDARD_LIBRARY) {
        throw new Error(`${where}: the standard library was not found (${standardLibraryFile()})`);
    }

    if (libraryName !== undefined) {
        throw new Error(`${where}: not a module of the program, and no library '${libraryName}' is declared ('libraries' in ${PROJECT_FILE})`);
    }

    // a name without '/': no such module
    throw bareNameError(where, imported.name);
}

/**
 * An import of bytes of 'importer' (qjsfx:bytes): adds its file to
 * 'bytesFiles' (Map(module name -> file)), read once. The engine keeps one
 * module per name: a module of the package cannot also be imported as bytes.
 * A module of the program reads the file in the project 'directory' (named
 * by its path); a library module takes it from its .qjslib ('libraries').
 */
function addBytesFile(directory, importer, imported, packaged, libraries, bytesFiles) {
    // not a module
    if (packaged.has(imported.name)) {
        throw new Error(`${imported.place}: '${imported.name}' is a module of the package, it cannot be imported as bytes`);
    }

    // already read
    if (bytesFiles.has(imported.name)) {
        return;
    }

    // the file, from the library of the importer or from the project
    const libraryName = importer.script.library;
    const file = libraryName !== undefined
        ? libraryBytesFile(libraries.get(libraryName), imported)
        : readBytesFile(directory, imported.name, imported);
    bytesFiles.set(imported.name, file);
}

/**
 * Removes the oldest packages of the project, keeping 'keep' of them.
 */
function prune(output, name, keep, current) {
    // the packages of the project (<name>-<12 hex digits>.qjspkg), newest first
    const escapedName = name.replace(/[.]/g, "\\.");
    const pattern = new RegExp(`^${escapedName}-[0-9a-f]{12}\\.qjspkg$`);
    const packages = fs.readdirSync(output)
        .filter(file => pattern.test(file))
        .map(file => ({ file: join(output, file), time: fs.statSync(join(output, file)).mtimeMs }))
        .sort((a, b) => b.time - a.time);

    // remove those after the first 'keep' (at least one kept), never the current one
    for (const old of packages.slice(Math.max(keep, 1))) {
        if (old.file !== current) {
            fs.unlinkSync(old.file);
        }
    }
}

/**
 * A script's record of the manifest without its debug sidecar and source
 * (the package of an executable has neither).
 */
function recordWithoutDebug(script) {
    const { debug, source, ...kept } = script;
    return kept;
}

/**
 * Compiles the project in 'directory' into the bytes of its package, with
 * the debug sidecars and the sources of its modules or not ('withDebug').
 * Returns { project, archive, buildId, icon (readIcon()'s: null without
 * one), scriptCount, warnings, notes }:
 *   - 'warnings' has one { file, kind, line, column } per use of eval() or of
 *     the Function constructor in a compiled module (qjsfx:compile,
 *     warningText);
 *   - 'notes' are sentences about what the build did besides compiling (a
 *     library compiled again because another compiler made it).
 */
function assemble(directory, withDebug) {
    // a program project (not a library)
    const project = loadProject(directory);
    if (project.modules !== undefined) {
        throw new Error(`${join(directory, PROJECT_FILE)} describes a library ('modules'): use 'qjsfx mklib'`);
    }

    // its icon, if any: checked before anything is compiled
    const icon = readIcon(project);

    // its sources, the main module among them
    const sources = matchFiles(directory, project.sources, project.exclude);
    if (!sources.includes(project.main)) {
        throw new Error(`the main module '${project.main}' is not among the sources (${project.sources.join(", ")})`);
    }

    // the libraries it may import
    const libraries = loadLibraries(project);

    // the modules of the program; none may bear the name of a library module
    const packaged = new Map();   // module name -> module, in package order

    for (const path of sources) {
        const library = libraries.get(libraryOf(path));
        const isLibraryModuleName = library !== undefined && library.modules.has(path);
        if (isLibraryModuleName) {
            throw new Error(`the source '${path}' has the name of a module of the library '${library.name}' (${library.file})`);
        }

        packaged.set(path, programModule(directory, path));
    }

    // follow the imports: add the library modules the program imports, then
    // those they import, until nothing is missing; a file imported as bytes
    // is read once and not followed
    const natives = new Set();
    const bytesFiles = new Map();   // module name -> file (qjsfx:bytes readBytesFile), in import order
    const toFollow = [...packaged.values()];

    while (toFollow.length > 0) {
        const importer = toFollow.shift();

        for (const imported of importer.imports) {
            // an import of bytes: its file
            if (imported.bytes) {
                addBytesFile(directory, importer, imported, packaged, libraries, bytesFiles);
                continue;
            }

            // a module, never a file imported as bytes elsewhere
            if (bytesFiles.has(imported.name)) {
                throw new Error(`${imported.place}: '${imported.name}' is imported as bytes elsewhere: add with { type: "bytes" }`);
            }

            const isKnown = packaged.has(imported.name) || natives.has(imported.name);
            if (isKnown) {
                continue;
            }

            const added = importedModule(importer, imported, libraries, natives, project.plugins);
            if (added !== undefined) {
                packaged.set(imported.name, added);
                toFollow.push(added);
            }
        }
    }

    // every imported name must exist (a file imported as bytes exports
    // 'default' only), then what nothing uses is left out
    checkImports(modulesWithBytes(packaged, bytesFiles));
    const prunedNotes = leaveOutUnused(packaged, bytesFiles, project.main);

    // link the modules: one table of names for the package, first entry
    // after the manifest
    const namesEntry = linkModules([...packaged.values()]);

    // the entries of the archive; two modules must not give the same entry
    const entries = [namesEntry];
    const entryNames = new Set([namesEntry.name]);
    const scripts = [];

    for (const module of packaged.values()) {
        const record = withDebug ? module.script : recordWithoutDebug(module.script);
        scripts.push(record);

        // its bytecode; its sidecar and source for the debugger
        const moduleEntries = [{ name: module.script.bytecode, data: module.bytecode }];
        if (withDebug) {
            moduleEntries.push({ name: module.script.debug, data: encodeText(JSON.stringify(module.sidecar, null, 1)) });
            moduleEntries.push({ name: module.script.source, data: encodeText(module.source) });
        }

        for (const entry of moduleEntries) {
            if (entryNames.has(entry.name)) {
                throw new Error(`two modules give the package entry '${entry.name}' (one of them is ${module.script.path})`);
            }

            entryNames.add(entry.name);
            entries.push(entry);
        }
    }

    // then the files imported as bytes, as they are (their own prefix: no
    // other entry has their name)
    const bytesRecords = [];

    for (const bytesFile of bytesFiles.values()) {
        bytesRecords.push(bytesFile.record);
        entries.push(bytesEntry(bytesFile));
    }

    // the icon, as it is
    if (icon !== null) {
        entries.push({ name: ICON_ENTRY, data: icon.data });
    }

    // the libraries actually used; one made by another compiler was compiled
    // again from its sources: say so
    const usedNames = new Set(scripts.map(script => script.library).filter(name => name !== undefined));
    const usedLibraries = [...usedNames].map(name => ({ name, version: libraries.get(name).version }));
    const notes = [...prunedNotes];

    for (const name of usedNames) {
        const library = libraries.get(name);
        if (!madeByThisCompiler(library)) {
            notes.push(`library '${name}' (${library.file}) was made by another compiler (${library.compiler}, `
                + `bytecode version ${library.bytecode}): its modules were compiled again from their sources`);
        }
    }

    // what the compiled modules ask of the compiler at run time
    const warnings = [];

    for (const module of packaged.values()) {
        warnings.push(...module.warnings.map(warning => ({ file: module.script.path, ...warning })));
    }

    // the build id covers what changes the program: scripts, main module,
    // files imported as bytes, its window, what it may reach on the PC
    let identity = scripts.map(script => `${script.path}:${script.buildId}`).join("\n") + `\nmain:${project.main}`;

    for (const record of bytesRecords) {
        identity += `\nbytes:${record.path}:${record.hash}`;
    }

    identity += `\nwindow:${JSON.stringify(project.window)}`;

    if (icon !== null) {
        identity += `\nicon:${hex(sha256(icon.data))}`;
    }

    if (project.desktop !== undefined) {
        identity += `\ndesktop:${JSON.stringify(project.desktop)}`;
    }

    identity += `\nplugins:${JSON.stringify(project.plugins)}`;

    const buildId = hex(sha256(identity)).slice(0, 32);

    // the manifest, first entry of the archive
    const manifest = {
        format: PACKAGE_FORMAT,
        name: project.name,
        buildId,
        created: new Date().toISOString(),
        compiler: compilerId(),
        bytecode: BYTECODE_VERSION,
        names: { entry: NAMES_ENTRY, engine: engineNames },   // the bytecode is linked to them
        main: project.main,
        window: project.window,   // title, width, height, resizable, fullscreen, vsync, msaa (all of them)
        desktop: project.desktop,   // root folder and permissions on the PC; left out when undefined
        plugins: project.plugins,   // the plugins the program imports: name -> "major.minor"
        libraries: usedLibraries,
        natives: [...natives].sort(),
        scripts,
        bytes: bytesRecords,   // the files imported as bytes, entries bytes/<path>
        icon: icon !== null ? ICON_ENTRY : undefined,   // the entry of the icon; left out without one
    };
    entries.unshift({ name: "manifest.json", data: encodeText(JSON.stringify(manifest, null, 1)) });

    const archive = writeZip(entries);
    return { project, archive, buildId, icon, scriptCount: scripts.length, warnings, notes };
}

/**
 * Builds the package of the project in 'directory', with what the debugger
 * reads, into its output folder (the oldest packages removed). Returns
 * { file, buildId, scriptCount, size, warnings, notes } ('warnings' and
 * 'notes' as assemble() gives them).
 */
export function build(directory) {
    const assembled = assemble(directory, true);
    const { project, archive, buildId } = assembled;

    // written, named by the build id, then the oldest packages removed
    const output = join(directory, project.output);
    fs.mkdirSync(output, { recursive: true });
    const file = join(output, `${project.name}-${buildId.slice(0, 12)}.qjspkg`);
    fs.writeFileSync(file, archive);
    prune(output, project.name, project.keep, file);

    return {
        file,
        buildId,
        scriptCount: assembled.scriptCount,
        size: archive.length,
        warnings: assembled.warnings,
        notes: assembled.notes,
    };
}

/**
 * The package of the project in 'directory' for an executable: without
 * debug sidecars nor sources, in memory only (no .qjspkg written). Returns
 * { project, archive, buildId, icon, scriptCount, warnings, notes } (see
 * assemble()).
 */
export function buildForExecutable(directory) {
    return assemble(directory, false);
}
