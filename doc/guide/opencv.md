# OpenCV

The plugin `opencv` brings OpenCV 4, the library of image processing and
computer vision, to qjsfx programs: color conversions, filters, thresholds,
morphology, edges, contours, measures of shapes, histograms, geometric
transforms. It gives the modules `core` and `imgproc` of OpenCV.

```js
import * as cv from "plugin/opencv";
```

A program declares and grants the plugin in its `qjsfx.json` (see
[plugins](plugins.md)):

```json
{
    "plugins": { "opencv": "1.0" },
    "desktop": { "permissions": { "plugins": ["opencv"] } }
}
```

The full reference, with OpenCV's own description of each function, is in the
typings VS Code shows for `plugin/opencv`.

## The same API as OpenCV for Python

`plugin/opencv` has the functions, the names, the order of the arguments, the
default values and the constants of `cv2`, OpenCV's module for Python. The
documentation and the examples of OpenCV for Python apply as they are, with
these translations:

| Python (`cv2`, numpy) | JavaScript (`plugin/opencv`) |
|---|---|
| `import cv2` | `import * as cv from "plugin/opencv"` |
| a numpy array | an [NDArray](ndarray.md) |
| `np.zeros((h, w), np.uint8)` | `new NDArray([h, w], "uint8")` |
| `img[y:y+h, x:x+w]` | `img.region({ x, y, width: w, height: h })` |
| `(5, 5)` for a size | `{ width: 5, height: 5 }` |
| `(x, y)` for a point | `{ x, y }` |
| `(x, y, w, h)` for a rectangle | `{ x, y, width, height }` |
| `(255, 0, 0)` for a color or a scalar | `[255, 0, 0]` |
| `ret, th = cv2.threshold(...)` | `const [ret, th] = cv.threshold(...)` |
| `borderType=cv2.BORDER_REFLECT` | the argument at its place; those before it left at their default with `undefined` |
| `cv2.error` | an `Error` with OpenCV's message |

`cv.NDArray` is the `NDArray` of `qjsfx/ndarray`, for a program that imports
only OpenCV.

## Arrays in, arrays out

Every image or matrix OpenCV takes or returns is an NDArray. An image is an
array of shape `[height, width]` (gray), `[height, width, 3]` or
`[height, width, 4]`, as the camera gives it.

```js
const gray = cv.cvtColor(frame.pixels, cv.COLOR_RGBA2GRAY);
const blurred = cv.GaussianBlur(gray, { width: 5, height: 5 }, 1.5);
const edges = cv.Canny(blurred, 50, 150);
```

A function that returns one result returns it; a function that returns
several returns them in an array, the function's own value first, in the
order of `cv2`:

```js
const [level, binary] = cv.threshold(gray, 0, 255, cv.THRESH_BINARY | cv.THRESH_OTSU);
const [contours, hierarchy] = cv.findContours(binary, cv.RETR_EXTERNAL, cv.CHAIN_APPROX_SIMPLE);
```

A contour is an NDArray of `int32` of shape `[N, 1, 2]`: its N points, as
OpenCV gives them. The functions of shapes take it as it is:

```js
for (const contour of contours) {
    const area = cv.contourArea(contour);
    const box = cv.boundingRect(contour);       // { x, y, width, height }
}
```

### Reusing the arrays of the results

The image a function writes is an optional argument, after the images it
reads (`dst` in OpenCV's documentation). Given, the function writes into it
instead of making a new array, and returns it: a program that processes every
frame then makes no new image per frame.

```js
let gray = null;
let blurred = null;

export function update(dt) {
    const frame = camera.read();
    if (!frame) {
        return;
    }

    gray = cv.cvtColor(frame.pixels, cv.COLOR_RGBA2GRAY, gray);
    blurred = cv.GaussianBlur(gray, { width: 5, height: 5 }, 1.5, blurred);
}
```

The first time, `gray` is `null`: the function makes the array, and the next
calls reuse it. An array of another shape or dtype than the result is
replaced by a new one, as OpenCV does.

### Regions and channels

A region (`image.region(rect)`) is read and written by OpenCV in place: a
filter applied to a region changes that part of the image only.

```js
const box = cv.boundingRect(contour);
const piece = frame.pixels.region(box);
cv.GaussianBlur(piece, { width: 15, height: 15 }, 5, piece);    // blurs that part only
```

A channel (`image.channel("red")`) is taken by copying it, and cannot receive
a result: give a `copy()` of it, or a new array, as the place of a result.

## Colors

The images of qjsfx have their channels in the order red, green, blue (and
alpha): the conversions of colors use the codes of that order,
`cv.COLOR_RGBA2GRAY`, `cv.COLOR_RGB2HSV`, `cv.COLOR_GRAY2RGBA`... An image
whose channels are in another order (blue first, as OpenCV's examples in
Python have them) is converted with `cv.cvtColor(image, cv.COLOR_BGR2RGB)`.

## Objects

Some of OpenCV's tools are objects made by a function and used by their
methods, as in Python:

```js
const clahe = cv.createCLAHE(2.0, { width: 8, height: 8 });
const equalized = clahe.apply(gray);
```

An object is freed by the garbage collector, or at once by `dispose()`.

## Errors

A wrong argument (a type, a shape, a dtype OpenCV does not take) throws a
`TypeError` that names the function and the argument. An error of OpenCV
itself throws an `Error` whose message is OpenCV's, as `cv2.error` in Python.

## An example: finding objects in the video

The video of the camera, with the objects that stand out from the background
framed in green.

```js
import { listCameras, openCamera } from "qjsfx/camera";
import { newImage } from "qjsfx/graphics";
import * as cv from "plugin/opencv";

const WIDTH = 1280;
const HEIGHT = 720;
const SMALLEST_AREA = 500;          // pixels: smaller contours are noise

let camera;
let video;
let frame = null;
let gray = null;
let binary = null;
let boxes = [];

export function load() {
    const [first] = listCameras();
    camera = openCamera(first.id, { width: WIDTH, height: HEIGHT, fps: 30, format: "rgba" });
    video = newImage(WIDTH, HEIGHT);
}

export function update(dt) {
    frame = camera.read(frame?.pixels);
    if (!frame) {
        return;
    }

    video.replacePixels(frame.pixels);

    // gray, then black and white at the level Otsu's method finds
    gray = cv.cvtColor(frame.pixels, cv.COLOR_RGBA2GRAY, gray);
    const [level, thresholded] = cv.threshold(gray, 0, 255, cv.THRESH_BINARY | cv.THRESH_OTSU, binary);
    binary = thresholded;

    // the outer contours large enough, as rectangles
    const [contours] = cv.findContours(binary, cv.RETR_EXTERNAL, cv.CHAIN_APPROX_SIMPLE);
    const large = contours.filter(contour => cv.contourArea(contour) >= SMALLEST_AREA);
    boxes = large.map(contour => cv.boundingRect(contour));
}

export function draw(g) {
    g.draw(video, WIDTH / 2, HEIGHT / 2);

    g.color(0.2, 0.9, 0.3, 0.35);
    for (const box of boxes) {
        g.rectangle(box.x, box.y, box.width, box.height);
    }
}
```

The window is the size of the video (`"window": { "width": 1280, "height":
720 }` in `qjsfx.json`), so that the rectangles found in the image are at
their place on the screen.
