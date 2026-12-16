# Getting started

This page builds qjsfx from its repository, creates a first project, builds it into a package and runs it. It ends with a first program that draws a disc and moves it with the keyboard.

## Building qjsfx

qjsfx is built with premake5, gcc, GNU make and CMake (the reference setup is MinGW-w64 gcc on Windows). The third-party libraries (SDL3, wgpu-native, FreeType, lodepng, SDL3_mixer, OpenCV) are in `3rdparty/` and are built or linked by the same build, except two: SDL3 and OpenCV.

Their sources are submodules of git, each at the tag of its release (SDL `release-3.4.22`, OpenCV `4.14.0`). After cloning the repository, get them once:

```sh
sh scripts/update-submodules.sh
```

Run it again after a pull that moves a submodule (`git submodule update --init --depth 1`, from the root of the repository).

The first is SDL3, which every executable links statically: it is built once from its sources, with CMake, before the first build of qjsfx (without it, the links fail). It is built without the parts qjsfx does not use (its 2D renderer, its GPU API, OpenGL and Vulkan, sensors, power, dialogs, tray), which makes each executable about 1 MB smaller; the gamepads and the camera stay:

```sh
cd 3rdparty/SDL3-src
cmake -S SDL3-3.4.22 -B build-static -G "Unix Makefiles" \
    -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release \
    -DSDL_STATIC=ON -DSDL_SHARED=OFF -DSDL_TEST_LIBRARY=OFF -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF     -DSDL_GPU=OFF -DSDL_RENDER=OFF -DSDL_SENSOR=OFF -DSDL_POWER=OFF     -DSDL_DIALOG=OFF -DSDL_TRAY=OFF -DSDL_OPENGL=OFF -DSDL_OPENGLES=OFF -DSDL_VULKAN=OFF
make -C build-static -j8
cd ../..
```

It makes `3rdparty/SDL3-src/build-static/libSDL3.a`.

The second is OpenCV 4, for the plugin `opencv` (see [OpenCV](opencv.md)), which links its modules `core`, `imgproc` and `objdetect` (with `calib3d`, `features2d` and `flann`, which `objdetect` needs) statically. It is built once the same way, without anything else of OpenCV, and without what its CMake would download (`-DWITH_IPP=OFF`):

```sh
cd 3rdparty/opencv-src
cmake -S opencv-4.14.0 -B build-static -G "Unix Makefiles" \
    -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
    -DBUILD_SHARED_LIBS=OFF -DBUILD_LIST=core,imgproc,objdetect,calib3d,features2d,flann \
    -DBUILD_TESTS=OFF -DBUILD_PERF_TESTS=OFF -DBUILD_EXAMPLES=OFF -DBUILD_DOCS=OFF -DBUILD_opencv_apps=OFF \
    -DBUILD_JAVA=OFF -DBUILD_opencv_python3=OFF -DBUILD_opencv_python2=OFF -DBUILD_opencv_js=OFF \
    -DWITH_IPP=OFF -DWITH_ITT=OFF -DWITH_OPENCL=OFF -DWITH_LAPACK=OFF -DWITH_EIGEN=OFF -DWITH_OPENMP=OFF \
    -DWITH_ADE=OFF -DWITH_PROTOBUF=OFF -DWITH_FFMPEG=OFF -DWITH_DSHOW=OFF -DWITH_MSMF=OFF -DWITH_WIN32UI=OFF \
    -DWITH_DIRECTX=OFF -DWITH_VTK=OFF -DWITH_GTK=OFF -DWITH_IMGCODEC_HDR=OFF -DWITH_KLEIDICV=OFF -DWITH_CAROTENE=OFF \
    -DWITH_FLATBUFFERS=OFF -DWITH_OBSENSOR=OFF -DOPENCV_GENERATE_PKGCONFIG=OFF -DCV_TRACE=OFF
make -C build-static -j8
cd ../..
```

It makes a `libopencv_<module>4140.a` a module in `3rdparty/opencv-src/build-static/lib`. Then, from the root of the repository:

```sh
premake5 gmake --cc=gcc --shell=posix
make -j8 -C build config=release
```

`config=debug` makes the Debug configuration instead (no optimization, debug info, checks for leaks). The executables are written to `bin/Release` (or `bin/Debug`):

| File | What it is |
|---|---|
| `qjsfx` | the tool: builds projects, makes libraries, runs and debugs programs in `qjsfx-run` |
| `qjsfx-run` | the runner: runs packages in a window |
| `qjsfx-player` | the player the tool copies to make a game into one executable (`qjsfx build --executable`) |
| `stdlib.qjslib` | the standard library (`stdlib/path`, `stdlib/ui`), made by the tool right after its own link |
| `plugins/` | the plugins (see [plugins](plugins.md)): `opencv.dll` and its typings, and the plugins of the tests |

The tool finds `stdlib.qjslib` and `qjsfx-player` next to itself: keep these files together. The three executables need no DLL.

wgpu-native comes built in the repository (`3rdparty/wgpu-native-29.0.1.1/lib`): its static library, linked into `qjsfx-run` and the player. It is built from its sources (`3rdparty/wgpu-native-src`) with only what qjsfx uses: the Vulkan and Direct3D 12 back ends, shaders in WGSL, optimized for size, which makes each executable about 7 MB smaller than with the release of wgpu-native. There is no need to build them again; to do it (another version, other options), `tools/build-wgpu.sh` says what it needs (Rust with the target `x86_64-pc-windows-gnu`, and `libclang.dll`) and how to call it.

The examples below call the tools by their path from the root of the repository (`bin/Release/qjsfx`); add `bin/Release` to your `PATH` to call them by name.

## A first project

A project is a folder with a `qjsfx.json` file and the sources of the program. The smallest one:

```
mygame/
    qjsfx.json
    src/
        main.js
```

`qjsfx.json` may be as short as this (every other setting has a default, see [the project](project.md)):

```json
{
    "name": "mygame",
    "window": { "title": "My game", "width": 800, "height": 600 }
}
```

Without `"name"`, the name is the name of the folder. By default the main module is `src/main.js` and every `src/**/*.js` file is compiled.

## A first program

`src/main.js` exports the functions the runner calls. This one draws a disc, moves it with the arrow keys and quits on Escape:

```js
import { isKeyDown } from "qjsfx/input";

// Speed of the disc, pixels per second.
const SPEED = 300;

let x = 0;
let y = 0;

export function load() {
    x = 400;
    y = 300;
    console.log("mygame started");
}

export function update(dt) {
    if (isKeyDown("left")) {
        x -= SPEED * dt;
    }

    if (isKeyDown("right")) {
        x += SPEED * dt;
    }

    if (isKeyDown("up")) {
        y -= SPEED * dt;
    }

    if (isKeyDown("down")) {
        y += SPEED * dt;
    }
}

export function draw(g) {
    g.clear(0.08, 0.09, 0.12);
    g.color(1, 0.6, 0.2);
    g.circle(x, y, 30);
}

export function keypressed(key) {
    if (key === "escape") {
        process.exit(0);
    }
}
```

- `load()` runs once, before the first frame.
- `update(dt)` runs at each frame, `dt` being the seconds since the previous frame: multiplying a speed by `dt` gives a movement that does not depend on the frame rate.
- `draw(g)` runs at each frame, after `update`. Nothing drawn stays from one frame to the next: `draw` draws the whole frame.
- `keypressed(key)` runs when a key goes down. `process.exit(0)` ends the program, and `qjsfx-run` with it.

[The program](program.md) lists every function the runner calls. To print text, import a font file and make a font with `newFont()` (see [graphics](graphics.md)).

## Building the package

```sh
bin/Release/qjsfx build mygame
```

The tool prints the package it made, for example:

```
built mygame/build/packages/mygame-1a2b3c4d5e6f.qjspkg
  1 module(s), 4321 bytes, build 1a2b3c4d5e6f
```

The package is named after the project and the first 12 hex digits of its build id, in the output folder (`build/packages` by default). The tool keeps the 10 most recent packages of the project and removes the older ones.

Before building, the tool writes the typings of the API into the project, for VS Code (see [below](#typings-for-vs-code)).

## Running the package

Give the package to `qjsfx-run`:

```sh
bin/Release/qjsfx-run mygame/build/packages/mygame-1a2b3c4d5e6f.qjspkg
```

The window opens with the settings of `qjsfx.json`. Arguments after the package go to the program, in `process.argv`. `qjsfx-run` keeps running when the program ends by an error, so that another program can be sent to it; closing the window ends it, as does `process.exit()`.

## Running from the tool: qjsfx run

During development it is easier to leave one `qjsfx-run` open and send it each new build. Start `qjsfx-run` alone, without a package (it shows an empty window and waits):

```sh
bin/Release/qjsfx-run
```

Then, from another terminal, at each change:

```sh
bin/Release/qjsfx run mygame
```

`qjsfx run` builds the project, connects to `qjsfx-run` on `127.0.0.1`, port 5555, sends it the package (kept in its memory: nothing is written on its side) and runs it. The output of the program (`console.log`...) shows in the terminal of `qjsfx run` until the program ends, or until Ctrl+C. `qjsfx run` then exits with the exit code of the program. If `qjsfx-run` is not started, `qjsfx run` fails with "cannot reach qjsfx-run on 127.0.0.1:5555 (...): start it first".

The window stays open from one program to the next; a program `qjsfx-run` was running is stopped when a new one is sent. Remember that `process.exit()` closes `qjsfx-run` too: the first program above does so on Escape.

To debug the program in VS Code, use `qjsfx debug` instead (see [tools](tools.md#debugging-in-vs-code)).

## Typings for VS Code

`qjsfx build`, `qjsfx run` and `qjsfx debug` first write the TypeScript declarations of the whole API into the project, in `.qjsfx/types/index.d.ts`. When the project has neither a `jsconfig.json` nor a `tsconfig.json`, they also write a `jsconfig.json` that points VS Code at them:

```json
{
    "compilerOptions": {
        "target": "esnext",
        "module": "esnext",
        "moduleResolution": "bundler",
        "lib": [
            "esnext"
        ],
        "types": [
            "./.qjsfx/types"
        ]
    },
    "exclude": [
        ".qjsfx",
        "build/packages"
    ]
}
```

VS Code then completes the names of the modules (`qjsfx/graphics`, `qjsfx/input`...), their functions and the methods of `g`, and shows their documentation. This documentation is the full reference of the API; the pages of this guide explain and show, without repeating every detail. An existing configuration is never changed: see [tools](tools.md#typings-written-by-the-build).

## Where to go next

- [The project](project.md): every setting of `qjsfx.json`, importing images, fonts, sounds and models.
- [The program](program.md): every function the runner calls and when.
- [Graphics](graphics.md), [input](input.md), [audio](audio.md), [3D](3d.md), [user interface](ui.md), [system](system.md).
- The examples of the repository: `examples/hello` (build it with `bin/Release/qjsfx build examples/hello`) and the game `demos/rebond`.
