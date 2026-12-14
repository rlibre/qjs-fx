# NDArray

The module `qjsfx/ndarray` gives `NDArray`, an array of numbers of any number
of dimensions: an image is an array of `height` x `width` x channels, a
calibration matrix one of 3 x 3, a list of points one of N x 2. The camera
gives its frames as NDArrays, `image.replacePixels` draws them, and OpenCV
takes and returns them (see [camera](camera.md), [OpenCV](opencv.md)).

Computations on whole arrays are done by OpenCV's functions (`cv.add`,
`cv.multiply`, `cv.GaussianBlur`...), as on numpy arrays by `cv2`'s in
Python.

The full reference is in the typings VS Code shows for `qjsfx/ndarray`.

## Making an array

`new NDArray(shape, dtype)` makes an array filled with zeros. `shape` lists
its sizes, the first dimension first; `dtype` is the type of its numbers, and
is always given.

```js
import { NDArray } from "qjsfx/ndarray";

const frame = new NDArray([720, 1280, 4], "uint8");     // an RGBA image
const depth = new NDArray([480, 640], "float32");       // one number a pixel
```

| dtype | Numbers | `data` is a |
|---|---|---|
| `"uint8"` | 0 .. 255 | `Uint8Array` |
| `"int8"` | -128 .. 127 | `Int8Array` |
| `"uint16"` | 0 .. 65535 | `Uint16Array` |
| `"int16"` | -32768 .. 32767 | `Int16Array` |
| `"int32"` | 32-bit integers | `Int32Array` |
| `"float16"` | half precision | `Float16Array` |
| `"float32"` | single precision | `Float32Array` |
| `"float64"` | double precision | `Float64Array` |

`NDArray.from` makes an array from JavaScript data, which it **copies**:

```js
// nested lists: their nesting is the shape (here 3 x 3)
const K = NDArray.from([[800, 0, 640], [0, 800, 360], [0, 0, 1]], "float64");

// a typed array and a shape: the dtype is the typed array's
const points = NDArray.from(new Float32Array([10, 20, 30, 40]), [2, 2]);
```

An unknown dtype, a shape with a size below 1, or nested lists of uneven
lengths throw a `TypeError` or a `RangeError` that says which.

## Reading an array

| Property | What it is |
|---|---|
| `shape` | its sizes, a frozen array (`[720, 1280, 4]`) |
| `dtype` | the type of its numbers (`"uint8"`) |
| `ndim` | its number of dimensions (`shape.length`) |
| `size` | its number of numbers (the product of `shape`) |
| `strides` | how many bytes apart two neighbors are, in each dimension |
| `contiguous` | `true` when its numbers follow each other in memory, row after row |
| `data` | its numbers, as the typed array of its dtype |

`data` is the array's own memory: writing into it changes the array, without
any copy. It exists only for a contiguous array; on another one (a view, see
below) it throws an `Error` that says to call `copy()` first.

The numbers are in the order of the dimensions, the last one changing
fastest: in an image of shape `[height, width, 4]`, the pixel (x, y) starts at
`(y * width + x) * 4`.

```js
// a mask: white in the middle third, black elsewhere
const mask = new NDArray([720, 1280], "uint8");
const pixels = mask.data;

for (let y = 240; y < 480; y++) {
    pixels.fill(255, y * 1280 + 427, y * 1280 + 853);
}
```

To fill an array from JavaScript without a copy, make it with `new NDArray`
and write into its `data`; `NDArray.from` is for small data or data read from
a file.

## Views

A view is an NDArray that shows part of another one: it shares its memory,
nothing is copied, and writing into one changes the other. The memory lives
as long as one of them does.

- `array.region(rect)`: the rectangle `{ x, y, width, height }` of an image
  (an array of 2 or 3 dimensions), with all its channels. The rectangle is the
  one `cv.boundingRect` returns, so that a region found by OpenCV is taken as
  it is. A rectangle not within the image throws a `RangeError`.
- `array.channel(name)`: one channel of an image, as an array of
  `[height, width]`. `name` is `"red"`, `"green"`, `"blue"` or `"alpha"`, or
  the index of the channel for an array that is not an image (the two
  components of a motion field). A channel the array does not have throws a
  `RangeError`.
- `array.reshape(shape)`: the same numbers seen with another shape of the
  same size; one size may be `-1`, computed from the others. Only for a
  contiguous array.

```js
const box = cv.boundingRect(contour);
const piece = frame.region(box);       // the part of the frame around the object
const red = frame.channel("red");      // its red channel, a gray image
const flat = points.reshape([-1]);     // the 4 numbers in one dimension
```

A region keeps whole rows of its image: OpenCV reads and writes it directly. A
channel does not (its numbers are spaced by the other channels): OpenCV takes
it by copying it, and refuses it as the place of a result.

## Copies

- `array.copy()`: a new contiguous array with the same numbers.
- `array.toArray()`: nested JavaScript lists, the inverse of `NDArray.from`.
  For small arrays: printing them, or saving them as JSON.

```js
// a calibration saved, then read back
const text = JSON.stringify(K.toArray());
const again = NDArray.from(JSON.parse(text), "float64");
```

## Images

In qjsfx the channels of an image are always in the order red, green, blue
(and alpha): the camera gives them so, and the display reads them so. The
shape says what an image is:

| Shape | Image |
|---|---|
| `[height, width]` or `[height, width, 1]` | gray |
| `[height, width, 3]` | RGB |
| `[height, width, 4]` | RGBA, not premultiplied |

`image.replacePixels(array)` of `qjsfx/graphics` draws an NDArray of `uint8`
of one of these shapes (see [graphics](graphics.md#replacing-the-pixels-of-an-image)).
It copies the numbers once, at the call: the program, or OpenCV, may write
into the array again at once.

## Freeing an array

An array is freed by the garbage collector once nothing refers to it.
`array.dispose()` frees it at once: useful for large images made often. After
`dispose()`, using the array throws an `Error`, and the `data` taken from it
is empty. The memory itself is freed when the last view sharing it is
disposed or collected.

`String(array)` gives its shape and dtype (`NDArray(720, 1280, 4) uint8`),
which `console.log` prints.
