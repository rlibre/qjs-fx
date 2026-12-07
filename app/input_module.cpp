/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

#include "input_module.h"

#include <string.h>

#include "jsbind.h"
#include "memory.h"
#include "modules.h"

namespace {

// The state the module reads (setInputState).
InputState *current = nullptr;

/**
 * The index of the key 'name' among the keys down, by layout name
 * ('byPosition' false) or by position; -1 if not down.
 */
int findKey(const InputState *state, const char *name, bool byPosition) {
    for (int i = 0; i < state->keyCount; i++) {
        const char *held = byPosition ? state->scancodes[i] : state->keys[i];
        if (strcmp(held, name) == 0) {
            return i;
        }
    }

    return -1;
}

/**
 * True if one of 'names' (strings; anything else is a TypeError) is down,
 * by layout or by position.
 */
bool anyKeyDown(js::Args names, bool byPosition, const char *function) {
    bool found = false;

    for (int i = 0; i < names.count && !found; i++) {
        // a name, as text
        if (!JS_IsString(names[i])) {
            js::fail<js::TypeError>("%s: the names of the keys must be strings", function);
            return false;
        }

        const char *name = JS_ToCString(names.ctx, names[i]);
        if (name == nullptr) {
            return false;
        }

        // down?
        found = current != nullptr && findKey(current, name, byPosition) >= 0;
        JS_FreeCString(names.ctx, name);
    }

    return found;
}

/**
 * isKeyDown(...names): by the keyboard's layout.
 */
bool isKeyDownFunction(js::Args names) {
    return anyKeyDown(names, false, "isKeyDown");
}

/**
 * isScancodeDown(...names): by position.
 */
bool isScancodeDownFunction(js::Args names) {
    return anyKeyDown(names, true, "isScancodeDown");
}

/**
 * isMouseDown(button): 1 left, 2 right, 3 middle (others: false).
 */
bool isMouseDownFunction(int button) {
    bool known = button >= 1 && button <= 31;
    return known && current != nullptr && (current->mouseButtons & (1 << (button - 1))) != 0;
}

/**
 * mouseX(): pixels from the left of the window.
 */
double mouseXFunction() {
    return current != nullptr ? current->mouseX : 0.0;
}

/**
 * mouseY(): pixels from the top of the window.
 */
double mouseYFunction() {
    return current != nullptr ? current->mouseY : 0.0;
}

/**
 * startTextInput(): textinput(text) is called from now.
 */
void startTextInputFunction() {
    if (current != nullptr) {
        setTextInput(current->exchange, true);
    }
}

/**
 * stopTextInput(): textinput(text) is no longer called.
 */
void stopTextInputFunction() {
    if (current != nullptr) {
        setTextInput(current->exchange, false);
    }
}

/**
 * setCursor(name): the mouse cursor over the window, by its name in CSS:
 * "default", "pointer", "text", "none" (hidden) (anything else: a TypeError).
 */
void setCursorFunction(js::Str name) {
    // its name, as the exchange knows it
    static const char *const NAMES[CURSOR_COUNT] = { "default", "pointer", "text", "none" };
    int found = -1;
    for (int i = 0; i < CURSOR_COUNT && found < 0; i++) {
        if (strcmp(name.data(), NAMES[i]) == 0) {
            found = i;
        }
    }

    if (found < 0) {
        js::fail<js::TypeError>("setCursor: unknown cursor \"%s\" (default, pointer, text, none)", name.data());
        return;
    }

    // to the render thread, which shows it
    if (current != nullptr) {
        setMouseCursor(current->exchange, (MouseCursor)found);
    }
}

/**
 * setMouseConfined(confined): the mouse kept in the window (true) or free.
 */
void setMouseConfinedFunction(bool confined) {
    if (current != nullptr) {
        setMouseConfined(current->exchange, confined);
    }
}

/**
 * getClipboard(): the clipboard's text ("" when empty or not text).
 */
js::Value getClipboardFunction() {
    JSContext *ctx = js::context();
    char *text = current != nullptr ? clipboardText(current->exchange) : memory::copyText("", 0);
    JSValue value = JS_NewString(ctx, text);
    memory::release(text);
    return js::Value(ctx, value);
}

/**
 * setClipboard(text): puts 'text' in the clipboard.
 */
void setClipboardFunction(js::Str text) {
    if (current != nullptr) {
        setClipboardText(current->exchange, text.data());
    }
}

} // namespace

/**
 * The "qjsfx/input" module.
 */
JS_MODULE(input, module) {
    JS_FUNCTION_AS(module, isKeyDownFunction, "isKeyDown");
    JS_FUNCTION_AS(module, isScancodeDownFunction, "isScancodeDown");
    JS_FUNCTION_AS(module, isMouseDownFunction, "isMouseDown");
    JS_FUNCTION_AS(module, mouseXFunction, "mouseX");
    JS_FUNCTION_AS(module, mouseYFunction, "mouseY");
    JS_FUNCTION_AS(module, startTextInputFunction, "startTextInput");
    JS_FUNCTION_AS(module, stopTextInputFunction, "stopTextInput");
    JS_FUNCTION_AS(module, setCursorFunction, "setCursor");
    JS_FUNCTION_AS(module, setMouseConfinedFunction, "setMouseConfined");
    JS_FUNCTION_AS(module, getClipboardFunction, "getClipboard");
    JS_FUNCTION_AS(module, setClipboardFunction, "setClipboard");
}

/**
 * An empty state.
 */
void resetInput(InputState *state, FrameExchange *exchange) {
    memset(state, 0, sizeof(*state));
    state->exchange = exchange;
}

/**
 * The state the module reads.
 */
void setInputState(InputState *state) {
    current = state;
}

/**
 * A key went down or up. A key down already held (its repeat) changes
 * nothing; one up is taken out, the last key taking its place.
 */
void inputKey(InputState *state, const KeyEvent *event, bool down) {
    int index = findKey(state, event->scancode, true);

    // down: added, when not held already and there is room
    if (down) {
        bool canAdd = index < 0 && state->keyCount < INPUT_MAX_KEYS;
        if (canAdd) {
            memcpy(state->keys[state->keyCount], event->key, KEY_NAME_SIZE);
            memcpy(state->scancodes[state->keyCount], event->scancode, KEY_NAME_SIZE);
            state->keyCount++;
        }

        return;
    }

    // up: taken out
    if (index < 0) {
        return;
    }

    int last = state->keyCount - 1;
    memcpy(state->keys[index], state->keys[last], KEY_NAME_SIZE);
    memcpy(state->scancodes[index], state->scancodes[last], KEY_NAME_SIZE);
    state->keyCount--;
}

/**
 * The mouse moved, or a button went down or up.
 */
void inputMouse(InputState *state, const MouseEvent *event, bool down) {
    state->mouseX = event->x;
    state->mouseY = event->y;

    bool isButton = event->button >= 1 && event->button <= 31;
    if (!isButton) {
        return;
    }

    int bit = 1 << (event->button - 1);
    if (down) {
        state->mouseButtons |= bit;
    } else {
        state->mouseButtons &= ~bit;
    }
}

/**
 * Registers the module.
 */
void registerInputModule() {
    rt::registerNativeModule("qjsfx/input", &jsNewModule_input);
}
