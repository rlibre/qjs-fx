# Graphics

Everything a program shows goes through `g`, the drawing object its
`draw(g)` function receives at each frame, and through the module
`qjsfx/graphics`, which makes the things `g` draws: images, fonts, gradients
and 3D models. This page covers the 2D drawing; the 3D has its own page,
[3d.md](3d.md).

The full reference (every argument, default and error) is in the typings VS
Code shows for `qjsfx/graphics`.

## Immediate mode

Drawing is in immediate mode, as in LÖVE: every frame is drawn from nothing
by `draw(g)`, and nothing drawn stays from one frame to the next. A program
keeps its own state (positions, scores...) and draws all of it again each
time (see [program.md](program.md) for `load`, `update` and `draw`).

- Coordinates are in pixels, from the top left of the window, y down.
- Colors are numbers from 0 to 1 (red, green, blue, and an optional alpha:
  1 opaque, 0 invisible).
- Angles are in radians; a positive angle turns clockwise on the screen, 0
  points to the right.

```js
import { newFont } from "qjsfx/graphics";
import fontFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };

let font;
let time = 0;

export function load() {
    font = newFont(fontFile, 20);
}

export function update(dt) {
    time += dt;
}

export function draw(g) {
    g.clear(0.08, 0.09, 0.12);

    // a square turning in the middle of the window
    g.push();
    g.translate(g.width / 2, g.height / 2);
    g.rotate(time);
    g.color(0.95, 0.75, 0.2);
    g.rectangle(-50, -50, 100, 100, 12);
    g.pop();

    g.font(font);
    g.color(1, 1, 1);
    g.print("Hello", 10, 10);
}
```

### What each frame starts with

Some settings of `g` start again at each frame, others are kept until the
program changes them:

| Setting | At the start of each frame |
| --- | --- |
| color (`g.color`) | white, opaque |
| gradient (`g.gradient`) | none: shapes take the color |
| transform (`translate`, `rotate`, `scale`) | none, nothing saved by `push` |
| clip (`g.clip`) | the whole window |
| blend mode (`g.blend`) | `"alpha"` |
| shader (`g.shader`) | qjsfx's own |
| background (`g.clear`) | black |
| font (`g.font`) | kept from the previous frame |
| 3D camera and light (`g.camera`, `g.light`) | kept from the previous frame |

### The size of the window

- `g.width`, `g.height`: the size of the window this frame, in pixels. Read
  them in each `draw` rather than keeping them: the window may change size.
- `g.devicePixelRatio`: the display scale of the screen the window is on, as
  the web's `devicePixelRatio` (1.5 on a screen set to 150 %). See
  [Pixels and the display scale](#pixels-and-the-display-scale).

## Background and color

`g.clear(red, green, blue)` sets the background of the whole frame. It does
not paint over what was drawn before it: wherever it is called in `draw`,
the frame starts from that color. Without it, the background is black.

`g.color(red, green, blue, alpha = 1)` sets the color of everything that
follows: shapes, text, and images, which it tints. White draws images and
text as they are; an alpha under 1 makes them translucent.

### Blend modes

`g.blend(mode)` sets how what follows (shapes, images, text) mixes with
what is already drawn under it, until the next `g.blend` or `g.pop()`:

| Mode | What it does | For |
|---|---|---|
| `"alpha"` | covers what is under it, as far as it is opaque: paint | almost everything; each frame starts in this mode |
| `"add"` | adds its color to what is under it, toward white: light | glows, fire, sparks, light on a surface |
| `"multiply"` | multiplies what is under it by its color: a tinted glass (white changes nothing, black darkens all) | shadows, tints |

The alpha of the color still counts: in `"add"`, a color at alpha 0.5 adds
half of itself. Another mode throws a `TypeError`. The 3D models are not
concerned.

Wrap a change of mode in `g.push()` and `g.pop()`: the mode before comes
back by itself, and what is drawn after (the interface of `stdlib/ui`, for
example) is not drawn as light by mistake.

```js
export function draw(g) {
    drawScene(g);

    // glows over the scene
    g.push();
    g.blend("add");
    g.color(1, 0.6, 0.2, 0.5);
    g.circle(320, 240, 60);
    g.pop();
}
```

## Shapes

All shapes are filled with the current color (or the current gradient, see
[Gradients](#gradients)); their edges are smoothed.

| Call | Draws |
| --- | --- |
| `g.rectangle(x, y, width, height, radius = 0)` | a rectangle, its top left at (x, y), its corners rounded by `radius` pixels (at most half its smaller side) |
| `g.circle(x, y, radius)` | a disc centered on (x, y) |
| `g.line(x1, y1, x2, y2, width = 1)` | a line `width` pixels thick, square ends |
| `g.arc(x, y, radius, from, to, width = 1)` | a band `width` pixels wide, centered on the circle of `radius` around (x, y), from the angle `from` to `to` |

There is no outline mode. A border is a rectangle drawn under another one,
smaller by the width of the border:

```js
export function draw(g) {
    // a panel with a 2-pixel border and rounded corners
    g.color(0.6, 0.65, 0.8);
    g.rectangle(100, 100, 240, 120, 12);
    g.color(0.12, 0.13, 0.2);
    g.rectangle(102, 102, 236, 116, 10);
}
```

### Arcs

The angles of `g.arc` go clockwise on the screen from 0 to the right, in
either order; a whole turn or more draws a complete ring. The ends of the
band are cut square. A progress ring, for instance:

```js
export function draw(g) {
    const progress = 0.7;   // 0..1
    const start = -Math.PI / 2;   // the top

    // the track, a whole ring, then the part done over it
    g.color(1, 1, 1, 0.15);
    g.arc(200, 200, 60, 0, Math.PI * 2, 10);
    g.color(0.3, 0.8, 0.95);
    g.arc(200, 200, 60, start, start + progress * Math.PI * 2, 10);
}
```

### Triangles

`g.triangles(positions, colors, indices)` draws triangles of the program's
own vertices, all in one call: a mesh, a polygon, a deformed grid, light
drawn with `g.blend("add")`.

- `positions`: a `Float32Array` of x, y for each vertex, in pixels; the
  current transform applies.
- `colors` (or `null`): a `Float32Array` of r, g, b, a (0..1) for each
  vertex, multiplied by the current color (`g.color`), and blended across
  each triangle. Without it, every vertex has the current color.
- `indices` (or `null`): a `Uint16Array` or a `Uint32Array`, three vertices
  for each triangle; a vertex may be in several triangles (a grid of N x M
  vertices needs N x M positions, not six per square). Without it, the
  vertices go three by three.

The clip and the blend mode apply; the edges are smoothed only with
`"msaa": 4`, as those of images. Lengths that do not match (2 numbers a
vertex, 4 numbers of color a vertex, 3 indices a triangle) or an index that
names no vertex throw a `RangeError`; an array of another kind throws a
`TypeError`.

```js
// a square of two triangles, its corners red, green, blue and white
const positions = new Float32Array([100, 100, 300, 100, 300, 300, 100, 300]);
const colors = new Float32Array([1, 0, 0, 1,  0, 1, 0, 1,  0, 0, 1, 1,  1, 1, 1, 1]);
const indices = new Uint16Array([0, 1, 2,  0, 2, 3]);

export function draw(g) {
    g.triangles(positions, colors, indices);
}
```

Fill the arrays once and change their numbers in place each frame: the
call reads them as they are, without copying them first.

## Transforms

A current transform applies to everything drawn after it (shapes, images,
text, and the positions of gradients):

- `g.translate(x, y)` moves what follows by (x, y) pixels.
- `g.rotate(angle)` turns what follows by `angle` radians, clockwise on the
  screen, around the current origin.
- `g.scale(sx, sy = sx)` scales what follows.
- `g.push()` saves the current transform, blend mode (see
  [Blend modes](#blend-modes)) and shader (see [Shaders](#shaders)),
  `g.pop()` restores the ones saved last. At
  most 32 can be saved: one more `push` throws a `RangeError`, and so does a
  `pop` with nothing saved.

`push` and `pop` save the transform, the blend mode and the shader only:
not the color, the gradient or the font.

Transforms combine in the order of the calls: the usual way to draw a thing
turned about its own center is to move the origin there, then turn.

```js
export function draw(g) {
    for (let i = 0; i < 6; i++) {
        g.push();
        g.translate(g.width / 2, g.height / 2);
        g.rotate(i * Math.PI / 3);
        g.translate(140, 0);
        g.color(0.3, 0.8, 0.95);
        g.circle(0, 0, 14);
        g.pop();
    }
}
```

## Clipping

`g.clip(x, y, width, height)` limits what follows to that rectangle of the
window; `g.clip()` without arguments gives back the whole window. The
rectangle is in pixels of the window: the transform does not apply to it.
It clips the 2D only, not the 3D models. Some of the four numbers missing
is a `TypeError`.

```js
let scrolled = 0;   // pixels, moved by the wheel elsewhere

export function draw(g) {
    // a scrolling list: only the inside of its box is drawn
    g.clip(20, 60, 300, 200);
    for (let i = 0; i < 20; i++) {
        g.color(0.2 + (i % 2) * 0.1, 0.25, 0.4);
        g.rectangle(20, 60 + i * 24 - scrolled, 300, 24);
    }
    g.clip();
}
```

## Images

An image is made once, usually in `load()`, by `newImage` in one of two
ways:

- `newImage(png)`: the image of a PNG file given as its bytes (8 or 16 bits
  per channel, any color type, 16384 pixels a side at most). Import the file `with { type: "bytes" }`
  (see [project.md](project.md)). A file it cannot read throws an `Error`
  with the reason.
- `newImage(width, height, pixels)`: an image made from RGBA bytes, 4 per
  pixel, not premultiplied, row after row from the top. Without `pixels`
  the image is transparent. A size out of 1..16384, or too few bytes, throws
  a `RangeError`.

An image has `width` and `height` (pixels). Its pixels live on the GPU;
dropping the object frees them once no frame draws it any more.

`g.draw(image, x, y, angle = 0, scale = 1)` draws an image with its CENTER
at (x, y), turned by `angle` radians around it (clockwise on the screen) and
scaled by `scale`. The current color tints it, the current transform
applies.

```js
import { newImage } from "qjsfx/graphics";
import shipFile from "./images/ship.png" with { type: "bytes" };

const SIZE = 32;

let ship;
let dot;

/**
 * A white disc of SIZE x SIZE pixels, as RGBA bytes.
 */
function discPixels() {
    const pixels = new Uint8Array(SIZE * SIZE * 4);
    const radius = SIZE / 2;

    for (let y = 0; y < SIZE; y++) {
        for (let x = 0; x < SIZE; x++) {
            const distance = Math.hypot(x + 0.5 - radius, y + 0.5 - radius);
            const coverage = Math.min(1, Math.max(0, radius - distance));
            const at = (y * SIZE + x) * 4;
            pixels[at] = 255;
            pixels[at + 1] = 255;
            pixels[at + 2] = 255;
            pixels[at + 3] = 255 * coverage;
        }
    }

    return pixels;
}

export function load() {
    ship = newImage(shipFile);
    dot = newImage(SIZE, SIZE, discPixels());
}

export function draw(g) {
    g.draw(ship, 200, 150, Math.PI / 4);

    // the same white image tinted, half its size
    g.color(1, 0.4, 0.4);
    g.draw(dot, 300, 150, 0, 0.5);
}
```

The edges of an image's quad are smoothed only with `"msaa": 4` (see
[Smoothing](#smoothing-the-shader-and-msaa)); an image whose own pixels fade
out at its border, as the disc above, looks smooth either way.

### Replacing the pixels of an image

`image.replacePixels(pixels, rect)` gives an image new pixels, without
making a new image: an image the program computes and changes as it runs (a
light map, a terrain dug, a texture made by the program). `pixels` are RGBA
bytes, as `newImage` takes them:

- `image.replacePixels(pixels)`: all its pixels, `width` x `height` of them;
- `image.replacePixels(pixels, { x, y, width, height })`: only those of
  that rectangle, and `pixels` holds `width` x `height` of them. Only that
  part goes to the GPU.

The bytes are copied at the call: the program may write them again at once.
The frames built from then on draw the new pixels, whenever the call is made
(in `load()`, `update()`, `draw()` or an event). A rectangle not within the
image (the four numbers are needed) or too few bytes throw a `RangeError`.

`pixels` may also be an [NDArray](ndarray.md) of `uint8`, a whole image or
a region of one: of shape `[height, width]` or `[height, width, 1]` (gray),
`[height, width, 3]` (RGB) or `[height, width, 4]` (RGBA, not premultiplied).
Its shape gives the size of the pixels replaced: those of the image, or of
`rect`. A frame of the camera and an image computed by OpenCV are drawn so,
copied once at the call as the bytes are:

```js
frame = camera.read(frame?.pixels);
if (frame) {
    video.replacePixels(frame.pixels);
}
```

```js
const WIDTH = 160;
const HEIGHT = 90;
const pixels = new Uint8Array(WIDTH * HEIGHT * 4);
let light;

export function load() {
    light = newImage(WIDTH, HEIGHT, pixels);
}

export function update(dt) {
    computeLight(pixels);       // the program writes its bytes
    light.replacePixels(pixels);
}

export function draw(g) {
    // drawn over the whole window: the GPU smooths it as it scales it up
    g.draw(light, g.width / 2, g.height / 2, 0, g.width / WIDTH);
}
```

## Fonts and text

`newFont(file, size)` opens a TTF or OTF font, given as the bytes of its
file, at `size` pixels per em (1 to 1000). A file FreeType cannot read
throws an `Error`; a size out of range, a `RangeError`. The bytes are kept
as long as the font. Make one font per size you need, once:

```js
import { newFont } from "qjsfx/graphics";
import regularFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };
import boldFile from "./fonts/OpenSans-Bold.ttf" with { type: "bytes" };

let small;
let title;

export function load() {
    small = newFont(regularFile, 16);
    title = newFont(boldFile, 48);
}

export function draw(g) {
    // a title centered in the window
    const text = "Game over";
    g.font(title);
    g.color(1, 0.86, 0.47);
    g.print(text, (g.width - title.width(text)) / 2, g.height / 3);

    // two lines, one under the other
    g.font(small);
    g.color(0.8, 0.8, 0.85);
    g.print("Space: play again", 20, g.height - 2 * small.lineHeight - 10);
    g.print("Escape: quit", 20, g.height - small.lineHeight - 10);
}
```

- `g.font(font)` chooses the font of what `g.print` draws next. It is kept
  from frame to frame. Something else than a font is a `TypeError`.
- `g.print(text, x, y)` draws one line of text in the current font, (x, y)
  being the top left of the line, in the current color. Nothing is drawn
  until a font was chosen. For several lines, call it once per line, moving
  down by `font.lineHeight`.
- `font.width(text)` is the width of `text` in pixels as `g.print` draws it,
  kerning included: use it to center or align text.
- `font.lineHeight` is the distance from one line to the next, in pixels.

Text is UTF-8: any character the font has can be drawn (accents, symbols).
Kerning comes from the font's GPOS table, else from its older `kern` table.

### Scaled or turned text

Text drawn upright at scale 1 uses hinted glyphs placed on whole pixels: the
sharpest result at the font's size. When the current transform scales or
turns the text (`g.scale`, `g.rotate`), its glyphs are drawn from signed
distance fields instead, which stay sharp at any scale or angle. The layout
does not change: the advances and the kerning are those of the font's size,
so `font.width` multiplied by the scale is still the width drawn. These
glyphs are not hinted: at the same size they look a little softer than the
upright ones, so a font made at the size it is shown remains the best
choice for most text.

```js
import { newFont } from "qjsfx/graphics";
import fontFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };

let font;

export function load() {
    font = newFont(fontFile, 20);
}

export function draw(g) {
    g.font(font);

    // a label turned with a sign, still sharp
    g.push();
    g.translate(300, 200);
    g.rotate(-0.2);
    g.scale(2);
    g.print("Bonus!", 0, 0);
    g.pop();
}
```

## Gradients

A gradient paints shapes with colors that vary across them, as the web
canvas's gradients do. Three functions make one:

| Function | Offset 0 | Offset 1 |
| --- | --- | --- |
| `newLinearGradient(x1, y1, x2, y2)` | at (x1, y1) | at (x2, y2) |
| `newRadialGradient(x, y, radius)` | at the center (x, y) | at `radius` from it |
| `newConicGradient(x, y, startAngle)` | at `startAngle` around (x, y) (radians, clockwise from the right) | a whole turn later |

`gradient.addColorStop(offset, color)` adds a color stop, `offset` from 0
to 1 and `color` an array `[red, green, blue]` or `[red, green, blue,
alpha]`. Before the first stop and after the last, their colors; between
two stops, their mix. Two stops at the same offset make a sharp change (they
keep the order they were added in). An offset out of 0..1 is a
`RangeError`; a color that is not 3 or 4 numbers, a `TypeError`. A gradient
without stops is transparent.

`g.gradient(gradient)` paints the shapes that follow (rectangles, discs,
lines, arcs) with it, until the next `g.color()`. Text and images are not
painted with it: they keep the current color.

The positions of a gradient are in the coordinates of the drawing: the
current transform applies to them as to the shapes. A gradient made around
(0, 0) and drawn after `g.translate` follows the shape it paints:

```js
import { newLinearGradient, newRadialGradient } from "qjsfx/graphics";

const BALL_RADIUS = 12;

let sky;
let chrome;
let ballX = 200;   // moved by update() elsewhere
let ballY = 150;

export function load() {
    // from the top of the window to y = 600
    sky = newLinearGradient(0, 0, 0, 600);
    sky.addColorStop(0, [0.16, 0.06, 0.28]);
    sky.addColorStop(1, [0.03, 0.05, 0.12]);

    // a ball lit from its top left, around (0, 0)
    chrome = newRadialGradient(-3, -4, BALL_RADIUS * 1.5);
    chrome.addColorStop(0, [1, 1, 1]);
    chrome.addColorStop(0.3, [0.85, 0.88, 0.95]);
    chrome.addColorStop(1, [0.2, 0.22, 0.3]);
}

export function draw(g) {
    g.gradient(sky);
    g.rectangle(0, 0, g.width, g.height);

    // a shadow in a plain color, then the ball
    g.color(0, 0, 0, 0.35);
    g.circle(ballX + 4, ballY + 5, BALL_RADIUS);
    g.push();
    g.translate(ballX, ballY);
    g.gradient(chrome);
    g.circle(0, 0, BALL_RADIUS);
    g.pop();
}
```

Make gradients once and keep them, as the demos do (in `load()`, or the
first time they are needed, again only when what they depend on changes,
the size of the window for instance). Their stops become a small texture the
first time they are drawn, made again after a new stop.

For a conic gradient that goes all the way round without a seam, give the
last stop (offset 1) the color of the first.

## Shaders

A shader of the program changes the color of every pixel qjsfx draws, as
LÖVE's `setShader`: it is written in WGSL (the shading language of
WebGPU), as an `effect` function.

```js
import { newShader } from "qjsfx/graphics";

const PULSE = `
fn effect(color: vec4f, uv: vec2f, pixel: vec2f) -> vec4f {
    let time = params[0].x;
    let glow = 0.5 + 0.5 * sin(time * 3.0 + uv.x * 12.0);
    return color * vec4f(1.0, glow, glow, 1.0);
}`;

let pulse;
let time = 0;

export function load() {
    pulse = newShader(PULSE);
}

export function update(dt) {
    time += dt;
}

export function draw(g) {
    g.shader(pulse, new Float32Array([time]));
    g.rectangle(100, 100, 300, 120, 12);
    g.shader(null);
}
```

`newShader(code)` compiles the WGSL at once: an error throws a
`SyntaxError` with the compiler's message, whose lines are those of
`code`. The code may also come from a `.wgsl` file of the project,
imported as text (see [Importing files](project.md#as-text)):

```js
import pulseCode from "./shaders/pulse.wgsl" with { type: "text" };
```

The `effect` function gets, for each pixel:

| Argument | What it is |
|---|---|
| `color: vec4f` | the color qjsfx would draw: the texture times the current color, the edge of the shape smoothed, premultiplied by its alpha |
| `uv: vec2f` | 0..1 across the shape drawn (its box, the square around a disc or a ring), or the texture's coordinates for an image or text |
| `pixel: vec2f` | the pixel in the window (its middle), pixels from the top left |

and returns the color to draw (premultiplied: its red, green and blue
times its alpha). It may also use:

| Name | What it is |
|---|---|
| `params` | `array<vec4f, 16>`: the 64 numbers given to `g.shader` (`params[0].x` is the first, `params[0].y` the second, `params[1].x` the fifth...) |
| `screen` | `vec2f`: the window's size, pixels |
| `texel(uv)` | the image being drawn, read anywhere (for an outline, a ripple, a blur) |
| `image0(uv)`, `image1(uv)`, `image2(uv)` | the images given to `g.shader`, read anywhere; white without |

The names starting with `qx` or `QX_` are qjsfx's own: do not use them.

`g.shader(shader, params, images)` draws what follows with the shader
(shapes, images, text, triangles; not the 3D models), until the next
`g.shader` or `g.pop()`; `g.shader(null)` comes back to qjsfx's own. Each
frame starts with qjsfx's own. `params` is a `Float32Array` of 64 numbers at
most (the others are 0); `images` an array of 3 images at most. Both are
taken at the call: change them for the next call, not for the one made.
`g.push()` and `g.pop()` save and restore the shader with the transform and
the blend mode; the blend mode applies to what the shader returns.

## Smoothing: the shader and msaa

The edges of rectangles, discs, lines and arcs are smoothed by the shader,
from the distance of each pixel to the edge of the shape: no setting is
needed. Text carries its own smoothing in its glyphs.

Images and 3D models are not shapes: the edges of their triangles are
smoothed only by multisampling, asked for in the window settings of
`qjsfx.json` (see [project.md](project.md)):

```json
{
    "name": "circuit",
    "window": { "title": "Circuit", "msaa": 4 }
}
```

`"msaa"` is 1 (the default: none) or 4. It costs GPU time, notably on
integrated GPUs: use it when turned images or 3D models show stepped edges.

## Pixels and the display scale

Everything `g` draws is in pixels of the screen, and `g.width` and
`g.height` count them. On a screen set to 150 %, a 100-pixel rectangle is
smaller than on a screen at 100 %: games keep the screen's pixels, and
choose themselves how to use them.

`g.devicePixelRatio` tells the display scale (1.5 at 150 %); it changes when
the window moves to another screen. The interface of [ui.md](ui.md) uses it:
it works in pixels of that ratio and draws scaled by it, so that its
components keep their size on every screen. A program can do the same for
its own drawing:

```js
import { newFont } from "qjsfx/graphics";
import fontFile from "./fonts/OpenSans-Regular.ttf" with { type: "bytes" };

let font;

export function load() {
    font = newFont(fontFile, 16);
}

export function draw(g) {
    const ratio = g.devicePixelRatio;
    const width = g.width / ratio;    // the room, in scaled pixels
    const height = g.height / ratio;

    g.push();
    g.scale(ratio);
    g.font(font);
    g.print("Score: 120", 16, 16);    // sharp: scaled text is drawn from distance fields
    g.rectangle(width - 116, 16, 100, 24, 6);
    g.pop();
}
```

Two things stay in pixels of the window whatever the transform: the
rectangle of `g.clip`, and the positions of the mouse (see
[input.md](input.md)). Multiply or divide them by the ratio.

## Frame times

While the program builds a frame (its `update` and `draw`), the render
thread draws the one before: the two overlap. `frameTimes()` gives what the
render thread measured of the frames drawn since its last call, the oldest
first, each `{ frame, intervalMs, jsMs, renderMs, acquireMs, uploadMs,
encodeMs, presentMs, batches }`:

- `frame`: its number, the `g.frameNumber` it was built with;
- `intervalMs`: the time since the previous frame began to be drawn, the
  frame time as the screen sees it (0 for the first frame of the program);
- `jsMs`: `update` + `draw`;
- `renderMs`: its drawing on the render thread, wall time: the commands
  made and sent to the GPU, the image presented, and any wait for the GPU or
  the vertical blank. Not the GPU's own time, which qjsfx does not measure.
  Its parts:
  - `acquireMs`: the wait for the window's next image: the vertical blank
    with vsync, else the GPU still drawing the previous frame (qjsfx lets the
    GPU hold one frame at most): a long wait here means the GPU limits;
  - `uploadMs`: the images' textures, the vertices and indices written for
    the GPU;
  - `encodeMs`: the drawing commands recorded, one draw call per batch, then
    submitted: the CPU's cost of the draw calls;
  - `presentMs`: the image presented;
- `batches`: the frame's batches, one draw call each. A batch goes on while
  the drawings that follow each other use the same image, clip, blend mode
  and shader: drawing sprites grouped by image makes few batches.

The last 512 frames are kept: call it at each frame (`lost` counts those
overwritten before being read). A frame's times come one or two frames after
it was built. The [benchmarks](benchmarks.md) are built on it.

```js
import { frameTimes } from "qjsfx/graphics";

const intervals = [];

export function update() {
    for (const time of frameTimes().frames) {
        intervals.push(time.intervalMs);
    }
}
```

## 3D

The same `g` draws 3D models: `g.camera(view, projection)`, `g.light(x, y,
z, ambient)` and `g.model(model, matrix)`, with models made by `newModel`
from glTF files and matrices from `qjsfx/math3d`. In a frame, all the 3D is
drawn first, with depth, then the 2D over it, whatever the order of the
calls. See [3d.md](3d.md).
