/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "package_manifest.h"

#include <stdio.h>

#include "memory.h"
#include "quickjs.h"

/**
 * The text of property 'name' of 'object' into 'out' ('size' bytes, always
 * ended); 'out' unchanged when it is not a string.
 */
static void readText(JSContext *ctx, JSValueConst object, const char *name, char *out, size_t size) {
    JSValue value = JS_GetPropertyStr(ctx, object, name);
    const char *text = JS_IsString(value) ? JS_ToCString(ctx, value) : nullptr;
    if (text != nullptr) {
        snprintf(out, size, "%s", text);
        JS_FreeCString(ctx, text);
    }

    JS_FreeValue(ctx, value);
}

/**
 * The integer property 'name' of 'object' into *out, unchanged when it is
 * not a number.
 */
static void readInteger(JSContext *ctx, JSValueConst object, const char *name, int *out) {
    JSValue value = JS_GetPropertyStr(ctx, object, name);
    if (JS_IsNumber(value)) {
        JS_ToInt32(ctx, out, value);
    }

    JS_FreeValue(ctx, value);
}

/**
 * The boolean property 'name' of 'object' into *out, unchanged when it is
 * not a boolean.
 */
static void readBoolean(JSContext *ctx, JSValueConst object, const char *name, bool *out) {
    JSValue value = JS_GetPropertyStr(ctx, object, name);
    if (JS_IsBool(value)) {
        *out = JS_ToBool(ctx, value) != 0;
    }

    JS_FreeValue(ctx, value);
}

/**
 * The build id and the window of a package: its manifest parsed from a
 * zero-terminated copy (JS_ParseJSON needs one).
 */
void readManifest(const package::Reader *reader, char *buildId, size_t size, WindowSettings *window,
                  PackageIcon *icon) {
    buildId[0] = 0;
    *window = defaultWindowSettings();
    if (icon != nullptr) {
        *icon = PackageIcon{ nullptr, 0 };
    }

    const package::Entry *entry = reader->find("manifest.json");
    if (entry == nullptr) {
        return;
    }

    // parse a zero-terminated copy of it: JS_ParseJSON needs one
    char *text = memory::copyText((const char *)entry->data, entry->size);
    JSRuntime *runtime = JS_NewRuntime();
    JSContext *ctx = JS_NewContext(runtime);
    JSValue manifest = JS_ParseJSON(ctx, text, entry->size, "manifest.json");

    // the build id, then the window (qjsfx build writes every setting)
    readText(ctx, manifest, "buildId", buildId, size);
    JSValue settings = JS_GetPropertyStr(ctx, manifest, "window");
    if (JS_IsObject(settings)) {
        readText(ctx, settings, "title", window->title, sizeof(window->title));
        readInteger(ctx, settings, "width", &window->width);
        readInteger(ctx, settings, "height", &window->height);
        readBoolean(ctx, settings, "resizable", &window->resizable);
        readBoolean(ctx, settings, "fullscreen", &window->fullscreen);
        readBoolean(ctx, settings, "vsync", &window->vsync);
        readInteger(ctx, settings, "msaa", &window->msaa);
        readBoolean(ctx, settings, "lowLatency", &window->lowLatency);
    }

    JS_FreeValue(ctx, settings);

    // the icon: the entry the manifest names, if the package has it
    char iconEntry[128] = "";
    readText(ctx, manifest, "icon", iconEntry, sizeof(iconEntry));
    const package::Entry *iconFile = iconEntry[0] != 0 ? reader->find(iconEntry) : nullptr;
    if (icon != nullptr && iconFile != nullptr) {
        *icon = PackageIcon{ iconFile->data, iconFile->size };
    }

    JS_FreeValue(ctx, manifest);
    JS_FreeContext(ctx);
    JS_FreeRuntime(runtime);
    memory::release(text);
}

