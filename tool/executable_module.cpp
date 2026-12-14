/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Module "sys/executable" of the tool: the icon of a game made by `qjsfx
// build --executable` (tool/js/executable.js), put into its copy of the
// player before the package is appended. Windows writes the resources of the
// file itself (BeginUpdateResource / UpdateResource / EndUpdateResource):
// the player's icon is made of RT_ICON 1 to ICON_IMAGES and the group
// RT_GROUP_ICON 1 that lists them (app/resources/qjsfx.rc, language
// neutral); the game's icon is one PNG, which takes RT_ICON 1 and the group
// alone, the other images removed. Elsewhere an executable has no icon of
// its own: the function does nothing.

#include <stdint.h>
#include <string.h>

#include "jsbind.h"
#include "memory.h"

#if defined(_WIN32)
#include <windows.h>
#endif

namespace {

#if defined(_WIN32)

// The images of the player's icon (tools/make-icon.ps1: 16 to 256 pixels).
constexpr int ICON_IMAGES = 9;

// The types of resource of an icon: its images, its group (RT_ICON and
// RT_GROUP_ICON, whose macros depend on UNICODE).
const WORD ICON_IMAGE_TYPE = 3;
const WORD ICON_GROUP_TYPE = 14;

// The language of the resources of qjsfx.rc.
const WORD NEUTRAL_LANGUAGE = MAKELANGID(LANG_NEUTRAL, SUBLANG_NEUTRAL);

// The group of an icon in a resource (GRPICONDIR and one GRPICONDIRENTRY):
// as Windows reads it, packed on 2 bytes.
#pragma pack(push, 2)
struct IconGroup {
    WORD               reserved;       // 0
    WORD               type;           // 1: an icon
    WORD               count;          // its images: 1 here
    BYTE               width;          // pixels; 0 for 256
    BYTE               height;
    BYTE               colorCount;     // 0: no palette
    BYTE               entryReserved;  // 0
    WORD               planes;         // 1
    WORD               bitCount;       // 32
    DWORD              bytesInRes;     // the size of its image
    WORD               id;             // the RT_ICON that holds its image
};
#pragma pack(pop)

/**
 * 'text' (UTF-8) as UTF-16, memory::allocate'd, freed by the caller; nullptr
 * when it is not valid UTF-8 (files.cpp has the same, private to it).
 */
wchar_t *wideText(const char *text) {
    int count = MultiByteToWideChar(CP_UTF8, 0, text, -1, nullptr, 0);
    if (count <= 0) {
        return nullptr;
    }

    wchar_t *wide = (wchar_t *)memory::allocate(count * sizeof(wchar_t));
    MultiByteToWideChar(CP_UTF8, 0, text, -1, wide, count);
    return wide;
}

#endif

/**
 * setIcon(path, png, side): the icon of the executable 'path' becomes the
 * PNG 'png' of 'side' pixels a side (checked by the tool: 16 to 256).
 * Throws an Error when Windows refuses; nothing elsewhere than on Windows.
 */
void setIcon(js::Str path, js::Bytes png, int side) {
#if defined(_WIN32)
    // the file, opened to have its resources written
    wchar_t *widePath = wideText(path.data());
    if (widePath == nullptr) {
        return (void)js::fail("setIcon: the path is not valid UTF-8");
    }

    HANDLE update = BeginUpdateResourceW(widePath, FALSE);
    memory::release(widePath);
    if (update == nullptr) {
        return (void)js::fail("setIcon: cannot open %s for its resources (error %lu)", path.data(), GetLastError());
    }

    // the image, then a group that lists it alone (256 is written 0)
    BYTE sideByte = side >= 256 ? 0 : (BYTE)side;
    IconGroup group = { 0, 1, 1, sideByte, sideByte, 0, 0, 1, 32, (DWORD)png.size(), 1 };
    bool imageWritten = UpdateResourceW(update, MAKEINTRESOURCEW(ICON_IMAGE_TYPE), MAKEINTRESOURCEW(1),
                                        NEUTRAL_LANGUAGE, png.data(), (DWORD)png.size());
    bool groupWritten = imageWritten && UpdateResourceW(update, MAKEINTRESOURCEW(ICON_GROUP_TYPE), MAKEINTRESOURCEW(1),
                                                        NEUTRAL_LANGUAGE, &group, sizeof(group));
    bool written = imageWritten && groupWritten;

    // the other images of the player's icon removed (a resource of no data
    // is removed); one that is not there is no error
    for (int id = 2; written && id <= ICON_IMAGES; id++) {
        UpdateResourceW(update, MAKEINTRESOURCEW(ICON_IMAGE_TYPE), MAKEINTRESOURCEW(id), NEUTRAL_LANGUAGE, nullptr, 0);
    }

    // written into the file, or everything dropped
    bool committed = EndUpdateResourceW(update, written ? FALSE : TRUE) && written;
    if (!committed) {
        return (void)js::fail("setIcon: cannot write the icon of %s (error %lu)", path.data(), GetLastError());
    }
#else
    (void)path;
    (void)png;
    (void)side;
#endif
}

} // namespace

/**
 * Module "sys/executable": setIcon().
 */
JS_MODULE(executable, module) {
    JS_FUNCTION(module, setIcon);
}
