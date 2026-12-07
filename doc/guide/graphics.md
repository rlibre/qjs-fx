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

## Transforms

A current transform applies to everything drawn after it (shapes, images,
text, and the positions of gradients):

- `g.translate(x, y)` moves what follows by (x, y) pixels.
- `g.rotate(angle)` turns what follows by `angle` radians, clockwise on the
  screen, around the current origin.
- `g.scale(sx, sy = sx)` scales what follows.
- `g.push()` saves the current transform, `g.pop()` restores the one saved
  last. At most 32 can be saved: one more `push` throws a `RangeError`, and
  so does a `pop` with nothing saved.

`push` and `pop` save the transform only: not the color, the gradient or
the font.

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

## 3D

The same `g` draws 3D models: `g.camera(view, projection)`, `g.light(x, y,
z, ambient)` and `g.model(model, matrix)`, with models made by `newModel`
from glTF files and matrices from `qjsfx/math3d`. In a frame, all the 3D is
drawn first, with depth, then the 2D over it, whatever the order of the
calls. See [3d.md](3d.md).
