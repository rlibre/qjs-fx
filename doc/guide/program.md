# The program

A qjsfx program is driven by the runner: the main module exports functions, and the runner calls them when the program starts, at each frame and at each input event. This page lists these functions, says in which order they are called, how a program ends and what happens on an error.

## The functions the runner calls

The main module of the program (`main` in `qjsfx.json`, `src/main.js` by default) may export these functions. Each one is optional: the runner calls only those that exist.

| Function | When it is called |
|---|---|
| `load()` | once, after the main module has run, before the first frame |
| `update(dt)` | at each frame, before `draw`; `dt` is the time since the previous frame, in seconds |
| `draw(g)` | at each frame, after `update`; `g` is the drawing object (see [graphics](graphics.md)) |
| `keypressed(key, scancode, repeat)` | a key went down, or repeats while held (`repeat` is then `true`) |
| `keyreleased(key, scancode)` | a key went up |
| `mousepressed(x, y, button)` | a mouse button went down: `button` is 1 (left), 2 (right) or 3 (middle) |
| `mousereleased(x, y, button)` | a mouse button went up |
| `mousemoved(x, y)` | the mouse moved |
| `wheelmoved(dx, dy)` | the wheel turned: `dy` positive away from the user, `dx` positive to the right, in notches (fractions on a touchpad) |
| `textinput(text)` | text was typed, between `startTextInput()` and `stopTextInput()` of `qjsfx/input` |

- `key` is the name of the key in the keyboard's layout, in lower case: `"a"`, `"space"`, `"return"`, `"left"`, `"escape"`...
- `scancode` is the name of the key by its position, as on a QWERTY keyboard: the key of A on a French keyboard is `"q"`. Use it for controls that must not depend on the layout (W A S D).
- Mouse positions are in pixels from the top left of the window.

[Input](input.md) describes the keys, the mouse and text input in detail, and `qjsfx/input`, which tells the state of the keyboard and the mouse at any time.

The results of these functions are not used. An `async` function is not waited for: its frame or event is over when it returns its promise.

### A complete skeleton

```js
import { newFont } from "qjsfx/graphics";
import fontFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };

let font;
let lastKey = "";
let mouseX = 0;
let mouseY = 0;
let time = 0;

export function load() {
    font = newFont(fontFile, 20);
}

export function update(dt) {
    time += dt;
}

export function draw(g) {
    g.clear(0.1, 0.1, 0.12);
    g.color(0.3, 0.8, 0.95);
    g.circle(mouseX, mouseY, 10 + 5 * Math.sin(time * 4));
    g.color(1, 1, 1);
    g.font(font);
    g.print(`last key: ${lastKey}`, 10, 10);
}

export function keypressed(key, scancode, repeat) {
    if (!repeat) {
        lastKey = key;
    }
}

export function keyreleased(key, scancode) {
}

export function mousepressed(x, y, button) {
    console.log(`button ${button} at ${x}, ${y}`);
}

export function mousereleased(x, y, button) {
}

export function mousemoved(x, y) {
    mouseX = x;
    mouseY = y;
}

export function wheelmoved(dx, dy) {
}

export function textinput(text) {
}
```

### Types in VS Code

The typings name these functions in the type `Game` of `qjsfx/graphics`. A program can give their type to its functions in a JSDoc comment, so that VS Code knows the types of the arguments:

```js
/** @type {import("qjsfx/graphics").Game["draw"]} */
export function draw(g) {
    g.clear(0, 0, 0);
}
```

## Order of the calls

### At start

1. The modules of the program run, in the order of ES modules: the modules imported by the main module first, then the main module itself. Their top-level code runs once.
2. `load()` is called.
3. The frames begin. The first frame gets `dt` = 0.

The window has the size and settings of `qjsfx.json` from the first frame on (see [the project](project.md#window)).

### At each frame

The window asks the program for a frame, then the program:

1. calls `update(dt)`;
2. calls `draw(g)`, which draws the whole frame: nothing drawn stays from one frame to the next.

The frame is then shown. With `vsync` (the default), the pace of the frames is the refresh rate of the screen.

### Between frames

Input events are delivered as they arrive, each one to its function, between two frames: a key pressed during a frame reaches `keypressed` before the `update` of a following frame. The state of `qjsfx/input` is updated just before the function is called: in `keypressed`, `isKeyDown()` of that key is already `true`.

Timers (`setTimeout`, `setInterval`) and promise reactions also run between the calls of the runner, never in the middle of one.

By default, the next frame is asked for as soon as the previous one is taken to be shown, so building a frame overlaps with drawing the previous one. With `"lowLatency": true` in the window settings, the frame is asked for at the last moment, after the newest events were read: one frame less between a key and the screen.

## How a program ends

A program keeps running, frame after frame, until one of these happens:

- **`process.exit(code)`.** The program ends with `code` (default 0). The code running now stops at once: no `catch` or `finally` runs, and no timer, function or promise reaction runs any more. What was written to the output is flushed first. **`qjsfx-run` ends too**, its window closed, with this exit code, even when the program was sent by `qjsfx run` or `qjsfx debug`. A game made into one executable ends the same way.
- **An uncaught error** (see below). The program ends with code 1. The window of `qjsfx-run` stays open, ready for another program.
- **A stop by the tool**: `qjsfx run` or `qjsfx debug` sends a new program, or the debugger restarts it. The window stays open.
- **The window is closed** by the user. `qjsfx-run` ends.

```js
export function keypressed(key) {
    if (key === "escape") {
        process.exit(0);
    }
}
```

The exit code is given back where the program was started: `qjsfx run` exits with it, and `qjsfx-run --exit` ends with it when its program ends (see [tools](tools.md)).

## Errors

An exception that nothing catches, wherever it is thrown, ends the program with exit code 1:

- in the top-level code of a module, at start;
- in one of the exported functions (`load`, `update`, `draw`, an event function);
- in a timer callback;
- a promise rejected with no handler, reported as `Uncaught (in promise)`.

The error is printed on the error output. While `qjsfx run` or `qjsfx debug` runs the program, its output goes to the tool, so the error shows in the terminal of `qjsfx run` (or in the debug console of VS Code); otherwise it goes to the terminal that started `qjsfx-run`. With `qjsfx debug`, the debugger of VS Code can pause on exceptions and show where they were thrown (see [tools](tools.md#debugging-in-vs-code)).

Functions of the API throw ordinary errors (`TypeError`, `RangeError`, `Error` with a reason) when they are given wrong arguments: the typings list them for each function. A program catches them with `try` / `catch` like any other.

Some errors are found by the build instead, before the program runs: syntax errors (with file, line and column), an imported name that the other module does not export, a module or a file that does not exist, a dynamic `import()`. See [the project](project.md).

## Output

`console.log`, `console.info` and `console.debug` write one line to the standard output; `console.warn` and `console.error` to the error output. `process.stdout.write()` and `process.stderr.write()` write text as it is. While `qjsfx run` or `qjsfx debug` runs the program, the output goes to the tool; otherwise to the standard streams. See [system](system.md) for `process` and the other globals.
