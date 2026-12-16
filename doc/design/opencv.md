# The plugin opencv

Origin: the vision in `ideas/vision.md`. User documentation:
[the guide's page](../guide/opencv.md). The plugins themselves:
[plugins](plugins.md).

## What it is

`plugin/opencv` gives OpenCV 4.14 (modules `core`, `imgproc`, `objdetect`) with the API
of `cv2`, OpenCV's module for Python: the same functions, the arguments in
the same order with the same defaults, the same constants. Images and
matrices are NDArrays of `qjsfx/ndarray`. A program that knows `cv2` knows
it; the documentation of OpenCV for Python applies.

The binding is generated from OpenCV's own headers, by OpenCV's own parser,
as `cv2` is.

## Where things are

| What | Where |
|---|---|
| OpenCV's sources, its static build | `3rdparty/opencv-src/opencv-4.14.0`, `3rdparty/opencv-src/build-static` |
| The parser's driver: headers to JSON | `tools/opencv/parse_headers.py` |
| What is bound | `tools/opencv/bindings.json` |
| The generator: JSON to C++ and typings | `tools/opencv/generate.js` |
| The conversions, written by hand | `plugins/opencv/opencv_convert.h`, `.cpp` |
| The generated functions, classes, constants | `plugins/opencv/generated/opencv_functions.cpp` |
| The plugin's module and description | `plugins/opencv/opencv_plugin.cpp` |
| Its typings (generated) | `plugins/opencv/opencv.d.ts` |
| Its build | `pluginProject("opencv", ...)` in `premake5.lua` |
| Its tests | `tests/opencv` |

## The chain

```
OpenCV's headers
  -> python -I tools/opencv/parse_headers.py <opencv> temp/opencv-decls.json core imgproc objdetect
       (OpenCV's modules/python/src2/hdr_parser.py, the declarations marked
        CV_EXPORTS_W / CV_WRAP, with the macros cv2's CMake gives it)
  -> qjsfx exec tools/opencv/generate.js temp/opencv-decls.json tools/opencv/bindings.json plugins/opencv
       (generated/opencv_functions.cpp, opencv.d.ts)
  -> the plugin's build: opencv.dll (.so), OpenCV linked statically
```

The generated files are kept in the repository: building qjsfx needs neither
Python nor the generator. They are made again only for another version of
OpenCV or another choice of bindings. Python is needed then.

`tools/opencv/bindings.json` chooses:

- the headers whose functions are bound (`core.hpp`, `imgproc.hpp`,
  `objdetect.hpp`) and those whose constants are (`base.hpp` for the borders
  and norms, `types.hpp`, `utility.hpp`, `persistence.hpp`...);
- the classes whose objects the plugin gives (`CLAHE`, `LineSegmentDetector`,
  `GeneralizedHoughBallard`, `GeneralizedHoughGuil`, `FileStorage`,
  `FileNode`, `CascadeClassifier`);
- `fileArguments` and `guards` (see [No file reaches OpenCV](#no-file-reaches-opencv));
- `views`: the classes whose objects point into an object of another
  class (`FileNode` into `FileStorage`, see below);
- the functions, the methods (`FileStorage.open`) and the scopes of
  constants left out.

A function is bound when OpenCV marks it for its bindings and every type of
its variant is converted; the generator lists what it leaves out, and every
string argument it keeps (to check that none is a file name). A function
OpenCV renames for its bindings (`CV_WRAP_AS`: `integral2`, `sumElems`,
`detectMultiScale2`) has cv2's name.

## The generated code

For each function, one C++ function per variant, then a dispatcher that tries
the variants in their order (`cvjs::Call`):

1. the count of the arguments;
2. each argument read in `cv2`'s order: the inputs without a default, then the
   arrays the function writes (optional: given, the result is written into
   them), then the inputs with a default (given as C++ expressions, evaluated
   by the compiler: `Point(-1, -1)`, `BORDER_DEFAULT`);
3. a conversion that does not fit refuses the variant, its reason kept;
4. the call of OpenCV, inside a `try`: a `cv::Exception` becomes an `Error`
   with OpenCV's message and code;
5. the results: the function's own value, then what it writes (arrays, and
   what it returns through pointers, as `minMaxLoc`), one value or an array.

No variant fits: a `TypeError` with the first reason and the signatures of
`cv2`. The functions are bound with jsbind (`js::Value fn(js::Args)`), the
constants with `module.constant`.

A class (`jscv::CLAHE`...) holds its object by its `cv::Ptr`; its methods,
and those of its bases (`Algorithm`), are generated the same way with the
object as receiver; `dispose()` lets go of it. The functions that make them
(`createCLAHE`) return them; an object OpenCV gives by value (a `FileNode`)
is held by a new `Ptr`. A class with constructors (`CascadeClassifier`,
`FileStorage`) has `init()`, which jsbind calls with the arguments of `new`:
its variants fill the `Ptr`. An object passed as argument (`read(node)`) is
read by `Call::wrapper` (its JS class, not disposed) and given to OpenCV by
value or by its `Ptr`.

A view (`views` of `bindings.json`) points into its source without owning
it: a `cv::FileNode` keeps a raw pointer to the inside of its
`cv::FileStorage`. Its JS class holds the `Ptr` of its source too (as an
NDArray holds its block): the methods that give a view (those of the source,
`FileStorage.getNode`, `root`, `getFirstTopLevelNode`, and those of a view of
the same source, `FileNode.getNode`, `at`) set it (`keepSource`). A
function that would give a view without its source is left out. The
storage collected or disposed, its nodes still read it; released, its nodes
are refused by OpenCV's own checks. `FileStorage.open` is left out: it
would read new content under the nodes of the old; a new `FileStorage`
does it.

## No file reaches OpenCV

A program reaches the disk only through `sys/fs` and its permission `fs`.
OpenCV would open a file itself, outside it, so no file name reaches it:

- an argument OpenCV marks as a path (`CV_WRAP_FILE_PATH`, `/PATH` in the
  parser's declarations), or listed in `fileArguments` of `bindings.json` (a
  path OpenCV does not mark: `CascadeClassifier.convert`), leaves its variant
  out: `Algorithm.save`, `CascadeClassifier.load`,
  `CascadeClassifier(filename)`;
- unless `guards` names a function of `opencv_convert.h` for that variant:
  `FileStorage(filename, flags)` keeps its argument, which holds
  the text of the file in memory mode, and `cvjs::fileStorageInMemory`
  throws an `Error` before the call without `FileStorage_MEMORY`.

The generator prints the string arguments it keeps: a module added to the
bindings (`imgcodecs`...) is checked against that list.

## The conversions (written by hand)

The equivalent of `cv2_convert.cpp`:

- **An NDArray in**: a `cv::Mat` over its memory, without copy, when its
  numbers lie as a Mat needs: 1 dimension (a column), 2 (one channel), 3 with
  the channels side by side, more with the last numbers side by side. A
  region keeps whole rows: no copy. A channel does not: a contiguous copy is
  made for an input (held until the end of the call), and refused for an
  output.
- **A number or a list of numbers** where an array is expected: a column of
  `float64` (`cv2` does the same with a number or a tuple).
- **The arrays out**: an empty `cv::Mat` whose allocator is the NDArray
  allocator (`cvjs::ndarrayAllocator`, on the model of `cv2`'s
  `NumpyAllocator` and of OpenCV's `StdMatAllocator`): the memory OpenCV
  allocates is an `nd::Block`, given to JS as an NDArray without copy. A
  `dst` given is a Mat over its memory: when OpenCV keeps its size and type,
  the NDArray given is returned; else the new one. A Mat of another
  allocator (a function that assigns a Mat of its own) is copied.
- **The simple types**: `Size` `{ width, height }`, `Point` `{ x, y }`,
  `Rect` `{ x, y, width, height }`, `Scalar` a number or up to 4 numbers,
  `RotatedRect` `{ center, size, angle }`, `TermCriteria`
  `{ type, maxCount, epsilon }`, `Moments` an object of its 24 numbers, lists
  of numbers, of points, of rectangles and of strings; an enum is an integer.
- **The integers** (an `int`, a `size_t`, the fields of a `Size`, a
  `Point`, a `Rect`, `type` and `maxCount` of a `TermCriteria`, the lists
  of them) are whole and of an int's range (`intOf`): a fraction, `NaN`
  or an infinity refuses the variant, as `cv2` refuses a float there.
- **The strings** are read whole (`textOf`, `JS_ToCStringLen`); one
  holding `\0` refuses the variant: OpenCV reads its strings as C strings
  (`FileStorage`) and would cut it there.

The plugin compiles the engine's `ndarray.cpp` (whose memory goes through the
engine's table) and gets from the table the NDArray of a JS value
(`ndarrayOf`), a new JS NDArray of a view (`newNDArray`) and the constructor
`NDArray` (`ndarrayConstructor`, exported again as `cv.NDArray`): the
plugin interface version 2.

## Its build

OpenCV 4.14.0 is built once by CMake with MinGW gcc, static, `core`,
`imgproc`, `objdetect` and what it needs (`calib3d`, `features2d`, `flann`),
IPP and every optional part off (nothing downloaded):
`doc/guide/getting-started.md` gives the command. The plugin links these
archives and OpenCV's zlib, with C++ exceptions and RTTI (OpenCV needs them;
the other plugins have neither). It imports only `KERNEL32` and `ole32`
(`CoCreateGuid`). `opencv.dll`: 14.4 MB.

## Measured (2026-12-14, Release, Iris Xe laptop, a Logitech C920)

The example of the guide (the camera in 1280 x 720 at 30 fps, `cvtColor` to
gray, Otsu's `threshold`, `findContours`, `contourArea`, `boundingRect`, and
`replacePixels` of the frame): 3.4 to 4.2 ms a frame on the JS thread, at
30 fps.

## Not bound

- The functions taking a file name (see above), `FileStorage.write` of an
  `int64`, `HuMoments` (a `Moments` as input), `wrapperEMD`.
- The classes not listed in `bindings.json`, the namespaces inside `cv`
  (`cv.utils`, `cv.samples`, `cv.ipp`).
- The functions of `calib3d` and `features2d` (built, for `objdetect`, not
  bound), the other modules (video, dnn...): added to the build, to the
  parser's modules and to `bindings.json`.
