/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

/**
 * The keyboard and the mouse as they are now: what is held, where the mouse
 * is; the text typed (start / stop) and the clipboard. The events
 * themselves come to the program's functions (`keypressed`, `mousepressed`...:
 * see `Game` in `qjsfx/graphics`).
 *
 * The state is updated just before each of those functions is called: in
 * `keypressed`, `isKeyDown()` of that key is already true.
 *
 * @example
 * import { isScancodeDown } from "qjsfx/input";
 *
 * export function update(dt) {
 *     // by position: Z Q S D on a French keyboard
 *     if (isScancodeDown("w", "up")) {
 *         player.y -= 100 * dt;
 *     }
 * }
 *
 * @module qjsfx/input
 */
declare module "qjsfx/input" {
    /**
     * True if one of the keys named is down, by the keyboard's layout (names
     * as `keypressed` gives them: `"a"`, `"space"`, `"left"`...).
     *
     * @throws TypeError if a name is not a string.
     */
    function isKeyDown(...names: string[]): boolean;

    /**
     * True if one of the keys named is down, by POSITION: named as on a
     * QWERTY keyboard (`"w"` is the key of Z on a French keyboard).
     *
     * @throws TypeError if a name is not a string.
     */
    function isScancodeDown(...names: string[]): boolean;

    /**
     * True while the mouse button is down: 1 left, 2 right, 3 middle.
     */
    function isMouseDown(button: number): boolean;

    /**
     * Where the mouse is, in pixels from the left of the window.
     */
    function mouseX(): number;

    /**
     * Where the mouse is, in pixels from the top of the window.
     */
    function mouseY(): number;

    /**
     * From now, the text typed comes to the program's `textinput(text)` (an
     * input method may show its window).
     */
    function startTextInput(): void;

    /**
     * No more `textinput(text)`.
     */
    function stopTextInput(): void;

    /**
     * The mouse cursor over the window, by its name in CSS: "default" (the
     * arrow), "pointer" (the hand of a link), "text" (the I-beam), "none"
     * (hidden: a game's mouse). The default again when the program ends. stdlib/ui sets it from the style
     * of the component under the mouse (its `cursor`).
     *
     * @param name a TypeError for another name.
     */
    function setCursor(name: "default" | "pointer" | "text" | "none"): void;

    /**
     * The mouse kept in the window (true) or free (false): it cannot leave
     * it, its position stays the window's (at an edge it stops). Let go
     * while the window has no focus (another window, Alt+Tab), kept again
     * when it comes back; free again when the program ends. With
     * `setCursor("none")`: a game's hidden mouse that does not get lost.
     */
    function setMouseConfined(confined: boolean): void;

    /**
     * The text of the system's clipboard; `""` when it is empty or holds no
     * text. Read without waiting: a copy kept up to date when the clipboard
     * changes or the window comes back to the front.
     */
    function getClipboard(): string;

    /**
     * Puts `text` in the system's clipboard (`getClipboard()` gives it back
     * at once).
     */
    function setClipboard(text: string): void;
}
