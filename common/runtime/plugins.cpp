/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The native plugins (see plugins.h).
#include "plugins.h"
#include "executable_path.h"
#include "files.h"
#include "jsbind.h"
#include "memory.h"
#include "paths.h"
#include "permissions.h"
#include "qjsfx_plugin.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace plugins {

namespace {

// The prefix of the import names of the plugins' modules.
const char *const MODULE_PREFIX = "plugin/";

// The folder of the plugins, next to the executable.
const char *const FOLDER_NAME = "plugins";

// The file of a plugin: <name><extension>.
#if defined(_WIN32)
const char *const LIBRARY_EXTENSION = ".dll";
#else
const char *const LIBRARY_EXTENSION = ".so";
#endif

// Bytes of an error message, its zero included.
constexpr size_t MESSAGE_SIZE = 1024;

// Bytes of the system's reason when a library cannot be opened.
constexpr size_t REASON_SIZE = 512;

// At most this many plugins loaded in a process.
constexpr int MAX_PLUGINS = 16;

// A plugin loaded: kept for the whole process.
struct LoadedPlugin {
    char              *name;         // its name ("opencv"); owned
    const QjsfxPlugin *description;  // what its entry function returned; static in the plugin
};

LoadedPlugin loaded[MAX_PLUGINS];    // the plugins loaded (JS thread of a run)
int          loadedCount = 0;        // entries used in loaded

// The NDArray functions of the table (setNDArrayFunctions); null without
// qjsfx/ndarray.
NDArrayOfFunction          *ndarrayOfFunction = nullptr;
NewNDArrayFunction         *newNDArrayFunction = nullptr;
NDArrayConstructorFunction *ndarrayConstructorFunction = nullptr;

// A version "major.minor".
struct Version {
    long major;  // first number
    long minor;  // second number
};

/**
 * Throws an Error whose message is formatted from 'format' (printf). Returns
 * nullptr, for the callers that return a module.
 */
JSModuleDef *throwPluginError(JSContext *ctx, const char *format, ...) {
    char *message = (char *)memory::allocate(MESSAGE_SIZE);
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(message, MESSAGE_SIZE, format, arguments);
    va_end(arguments);

    JS_Throw(ctx, js::makeError(ctx, message));
    memory::release(message);
    return nullptr;
}

/**
 * The table given to the plugins: the engine's memory functions and its
 * QuickJS functions (qjsfx_plugin_functions.h).
 */
QjsfxHost makeHost() {
    QjsfxHost host = {};
    host.abi = QJSFX_PLUGIN_ABI;
    host.allocate = &memory::allocate;
    host.reallocate = &memory::reallocate;
    host.release = &memory::release;
    host.ndarrayOf = ndarrayOfFunction;
    host.newNDArray = newNDArrayFunction;
    host.ndarrayConstructor = ndarrayConstructorFunction;

    // each function of the list, its member of the same name
#define QJSFX_FUNCTION(result, name, parameters, arguments) host.name = &name;
#define QJSFX_THROW(name) host.name = &name;
#include "qjsfx_plugin_functions.h"
#undef QJSFX_FUNCTION
#undef QJSFX_THROW

    return host;
}

/**
 * The table given to the plugins, made on first use; static for the whole
 * process, as the plugins keep it.
 */
const QjsfxHost *hostTable() {
    static const QjsfxHost host = makeHost();
    return &host;
}

/**
 * The folder of the plugins, next to the executable (made on first use,
 * kept for the process), or nullptr if the system cannot tell where the
 * executable is.
 */
const char *pluginFolder() {
    static char *folder = nullptr;
    if (folder != nullptr) {
        return folder;
    }

    // the executable's folder, then plugins/ in it
    char *executable = sys::executablePath();
    if (executable == nullptr) {
        return nullptr;
    }

    char *executableFolder = paths::folder(executable);
    folder = paths::join(executableFolder, FOLDER_NAME);
    memory::release(executableFolder);
    memory::release(executable);
    return folder;
}

/**
 * The name of the plugin of the module 'name' ("plugin/opencv/core" ->
 * "opencv"; memory::, freed by the caller).
 */
char *pluginNameOf(const char *name) {
    const char *start = name + strlen(MODULE_PREFIX);
    const char *slash = strchr(start, '/');
    size_t length = slash != nullptr ? (size_t)(slash - start) : strlen(start);
    return memory::copyText(start, length);
}

/**
 * Reads "major.minor" into *version. False if 'text' is not so written.
 */
bool parseVersion(const char *text, Version *version) {
    // the major number, then a dot
    char *afterMajor = nullptr;
    version->major = strtol(text, &afterMajor, 10);
    bool hasMajor = afterMajor != text && *afterMajor == '.';
    if (!hasMajor) {
        return false;
    }

    // the minor number, then the end
    const char *minorText = afterMajor + 1;
    char *afterMinor = nullptr;
    version->minor = strtol(minorText, &afterMinor, 10);
    return afterMinor != minorText && *afterMinor == 0;
}

/**
 * True when the two layouts of quickjs.h are the same.
 */
bool sameLayout(const QjsfxLayout *a, const QjsfxLayout *b) {
    bool sameValue = a->valueSize == b->valueSize && a->nanBoxing == b->nanBoxing;
    return sameValue && a->immortalReferences == b->immortalReferences;
}

/**
 * The plugin 'name' if it is loaded already, else nullptr.
 */
const QjsfxPlugin *findLoaded(const char *name) {
    for (int i = 0; i < loadedCount; i++) {
        if (strcmp(loaded[i].name, name) == 0) {
            return loaded[i].description;
        }
    }

    return nullptr;
}

/**
 * 1. its file, plugins/<name><extension> next to the executable;
 * 2. opened, its entry function found and called with the table;
 * 3. its description checked: this engine's interface, its own name;
 * 4. kept for the whole process.
 * Returns its description, or nullptr with an Error pending.
 */
const QjsfxPlugin *loadPlugin(JSContext *ctx, const char *name) {
    // its file
    const char *folder = pluginFolder();
    if (folder == nullptr) {
        throwPluginError(ctx, "the plugin '%s' cannot be found: the folder of the executable is unknown", name);
        return nullptr;
    }

    char *fileName = (char *)memory::allocate(strlen(name) + strlen(LIBRARY_EXTENSION) + 1);
    sprintf(fileName, "%s%s", name, LIBRARY_EXTENSION);
    char *path = paths::join(folder, fileName);
    memory::release(fileName);

    files::Status status;
    bool exists = files::stat(path, &status) && status.isFile;
    if (!exists) {
        throwPluginError(ctx, "the plugin '%s' is not installed: no file %s", name, path);
        memory::release(path);
        return nullptr;
    }

    // opened; its entry function
    char *reason = (char *)memory::allocate(REASON_SIZE);
    void *library = files::openLibrary(path, reason, REASON_SIZE);
    if (library == nullptr) {
        throwPluginError(ctx, "the plugin '%s' cannot be loaded (%s): %s", name, path, reason);
        memory::release(reason);
        memory::release(path);
        return nullptr;
    }

    memory::release(reason);
    QjsfxPluginEntry *entry = (QjsfxPluginEntry *)files::librarySymbol(library, QJSFX_PLUGIN_ENTRY_NAME);
    if (entry == nullptr) {
        throwPluginError(ctx, "%s is not a plugin of qjsfx (it has no %s)", path, QJSFX_PLUGIN_ENTRY_NAME);
        memory::release(path);
        return nullptr;
    }

    // its description, made for this engine
    const QjsfxPlugin *description = entry(hostTable());
    QjsfxLayout layout = QJSFX_LAYOUT;
    bool sameInterface = description->abi == QJSFX_PLUGIN_ABI && sameLayout(&description->layout, &layout);
    if (!sameInterface) {
        throwPluginError(ctx, "the plugin '%s' was built for another version of qjsfx (plugin interface %u, "
                              "this qjsfx %u): it must be rebuilt with this qjsfx", name,
                         (unsigned)description->abi, (unsigned)QJSFX_PLUGIN_ABI);
        memory::release(path);
        return nullptr;
    }

    bool sameName = description->name != nullptr && strcmp(description->name, name) == 0;
    if (!sameName) {
        throwPluginError(ctx, "%s is the plugin '%s', not '%s'", path,
                         description->name != nullptr ? description->name : "", name);
        memory::release(path);
        return nullptr;
    }

    memory::release(path);

    // kept for the whole process
    if (loadedCount == MAX_PLUGINS) {
        throwPluginError(ctx, "the plugin '%s' cannot be loaded: %d plugins are loaded already", name, MAX_PLUGINS);
        return nullptr;
    }

    loaded[loadedCount] = LoadedPlugin{ memory::copyText(name, strlen(name)), description };
    loadedCount++;
    return description;
}

/**
 * Checks the version of the plugin 'description' against the one the
 * program declared ('declaredText'). False with an Error pending.
 */
bool checkVersion(JSContext *ctx, const QjsfxPlugin *description, const char *declaredText) {
    // both versions readable
    Version declared;
    if (!parseVersion(declaredText, &declared)) {
        throwPluginError(ctx, "the version of the plugin '%s' in 'plugins' of qjsfx.json must be \"major.minor\" "
                              "(\"%s\")", description->name, declaredText);
        return false;
    }

    Version found;
    if (!parseVersion(description->version, &found)) {
        throwPluginError(ctx, "the plugin '%s' has a wrong version (\"%s\")", description->name,
                         description->version);
        return false;
    }

    // the same major version, a minor at least as high
    bool compatible = found.major == declared.major && found.minor >= declared.minor;
    if (!compatible) {
        throwPluginError(ctx, "the plugin '%s' is version %s, the program needs %ld.%ld or a later %ld.x",
                         description->name, description->version, declared.major, declared.minor, declared.major);
        return false;
    }

    return true;
}

/**
 * The version the program declared for the plugin 'name' in its manifest
 * (memory::, freed by the caller), or nullptr if it does not declare it.
 */
char *declaredVersion(JSContext *ctx, JSValueConst declared, const char *name) {
    if (!JS_IsObject(declared)) {
        return nullptr;
    }

    JSValue value = JS_GetPropertyStr(ctx, declared, name);
    const char *text = JS_IsString(value) ? JS_ToCString(ctx, value) : nullptr;
    char *copy = text != nullptr ? memory::copyText(text, strlen(text)) : nullptr;
    JS_FreeCString(ctx, text);
    JS_FreeValue(ctx, value);
    return copy;
}

/**
 * The module 'moduleName' of a plugin checked for the program (see
 * plugins.h), its plugin named 'name'.
 */
JSModuleDef *loadPluginModule(JSContext *ctx, const char *moduleName, const char *name, JSValueConst declared) {
    // declared by the program
    char *version = declaredVersion(ctx, declared, name);
    if (version == nullptr) {
        return throwPluginError(ctx, "the plugin '%s' is not declared in 'plugins' of qjsfx.json", name);
    }

    // granted to it (no permissions: the tool's own commands, everything)
    const rt::Permissions *permissions = rt::permissions();
    bool granted = permissions == nullptr || permissions->mayUsePlugin(name);
    if (!granted) {
        memory::release(version);
        return throwPluginError(ctx, "the plugin '%s' is not granted: allow it in \"desktop.permissions.plugins\" of "
                                     "qjsfx.json, or with --allow-plugins of qjsfx-run", name);
    }

    // loaded, in the version needed
    const QjsfxPlugin *description = findLoaded(name);
    if (description == nullptr) {
        description = loadPlugin(ctx, name);
    }

    bool usable = description != nullptr && checkVersion(ctx, description, version);
    memory::release(version);
    if (!usable) {
        return nullptr;
    }

    // its module of that name
    for (int i = 0; i < description->moduleCount; i++) {
        const QjsfxModule *module = &description->modules[i];
        if (strcmp(module->name, moduleName) == 0) {
            return module->create(ctx, moduleName);
        }
    }

    return throwPluginError(ctx, "the plugin '%s' has no module '%s'", name, moduleName);
}

} // namespace

/**
 * "plugin/" followed by a name.
 */
bool isPluginModule(const char *name) {
    size_t prefixLength = strlen(MODULE_PREFIX);
    bool hasPrefix = strncmp(name, MODULE_PREFIX, prefixLength) == 0;
    return hasPrefix && name[prefixLength] != 0 && name[prefixLength] != '/';
}

/**
 * The plugin's name, then its module checked and created.
 */
JSModuleDef *loadModule(JSContext *ctx, const char *name, JSValueConst declared) {
    char *pluginName = pluginNameOf(name);
    JSModuleDef *module = loadPluginModule(ctx, name, pluginName, declared);
    memory::release(pluginName);
    return module;
}

/**
 * Kept for makeHost.
 */
void setNDArrayFunctions(NDArrayOfFunction *ndarrayOf, NewNDArrayFunction *newNDArray,
                         NDArrayConstructorFunction *ndarrayConstructor) {
    ndarrayOfFunction = ndarrayOf;
    newNDArrayFunction = newNDArray;
    ndarrayConstructorFunction = ndarrayConstructor;
}

/**
 * Each plugin loaded that asked to be told.
 */
void programEnding(JSContext *ctx) {
    for (int i = 0; i < loadedCount; i++) {
        const QjsfxPlugin *description = loaded[i].description;
        if (description->programEnding != nullptr) {
            description->programEnding(ctx);
        }
    }
}

} // namespace plugins
