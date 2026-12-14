# Camera

The module `qjsfx/camera` reads the video of the cameras of the computer:
webcams, USB cameras. A camera is opened in the size, rate and format the
program asks for, and `read()` gives its latest frame as an
[NDArray](ndarray.md), which the program draws, analyzes with
[OpenCV](opencv.md), or both.

The full reference is in the typings VS Code shows for `qjsfx/camera`.

## Permission

A program reaches the cameras only when its `qjsfx.json` grants them (see [the
project](project.md#desktop)):

```json
{
    "desktop": {
        "permissions": {
            "camera": true
        }
    }
}
```

or when `qjsfx-run` is started with `--allow-camera`. Without it,
`listCameras()` and `openCamera()` throw an `Error` that says how to grant
it: the names of the cameras are already something the program should not
see.

The system may also ask the user: Windows lets the user refuse the camera to
desktop programs. See [The state of a camera](#the-state-of-a-camera).

## Listing the cameras

`listCameras()` returns the cameras present now, an empty array when there is
none:

```js
import { listCameras } from "qjsfx/camera";

for (const camera of listCameras()) {
    console.log(camera.name, camera.position);
}
```

| Field | What it is |
|---|---|
| `id` | the number to open it with; valid while the camera stays plugged in |
| `name` | its name, as the system gives it (`"HD Webcam"`) |
| `position` | `"front"`, `"back"` or `"unknown"` (a USB camera) |
| `modes` | what the camera delivers itself: `{ width, height, fps, format }` each |

A mode's `format` is the camera's own (`"NV12"`, `"YUY2"`, `"MJPG"`...). A
camera opened in the size and rate of one of its modes works at its best:
qjsfx only converts its pixels to RGB.

When no camera is open, `listCameras()` looks for the cameras again, so
that one plugged in since is listed. Right after a camera is plugged in, the
system may take a few seconds to start it, and `listCameras()` waits for it,
the program with it: list the cameras when the program starts or when the
user asks, not at each frame.

## Opening a camera

`openCamera(id, options)` opens a camera and starts its video at once:

```js
import { listCameras, openCamera } from "qjsfx/camera";

const [first] = listCameras();
const camera = openCamera(first.id, { width: 1280, height: 720, fps: 30, format: "rgba" });
```

| Option | Meaning |
|---|---|
| `width`, `height` | the size of the frames, pixels; left out: the camera's first mode's |
| `fps` | the rate asked: the camera takes the nearest it has; left out: the first mode's |
| `format` | `"rgba"` (4 channels) or `"rgb"` (3 channels); always given |

A size the camera does not have is scaled to the one asked; a mode of
`modes` avoids that work. `camera.width`, `camera.height` and `camera.fps`
tell what the camera delivers in the end.

Several cameras can be open at once. `camera.close()` stops one; a program
that ends closes all of its own.

`openCamera` throws an `Error` with the reason when the camera cannot be
opened (gone, used by another program); an unknown option or format is a
`TypeError`.

## Reading the frames

`camera.read()` never waits. It returns the **latest** frame the camera
delivered since the previous call, or `null` when none came. Frames that came
in between and were never read are skipped: the program always works on the
freshest one, and never falls behind the camera.

A frame is `{ pixels, timestamp }`:

- `pixels`: an NDArray of `uint8`, of shape `[height, width, 4]` (`"rgba"`) or
  `[height, width, 3]` (`"rgb"`), red first;
- `timestamp`: when the camera took it, in milliseconds on the clock of
  `performance.now()`. `performance.now() - frame.timestamp` is how old the
  frame is.

```js
import { listCameras, openCamera } from "qjsfx/camera";
import { newImage } from "qjsfx/graphics";

let camera;
let video;
let frame = null;

export function load() {
    const [first] = listCameras();
    camera = openCamera(first.id, { width: 1280, height: 720, fps: 30, format: "rgba" });
    video = newImage(camera.width, camera.height);
}

export function update(dt) {
    frame = camera.read(frame?.pixels);
    if (frame) {
        video.replacePixels(frame.pixels);
    }
}

export function draw(g) {
    g.draw(video, g.width / 2, g.height / 2);
}
```

`read(into)` writes the frame into the NDArray `into` instead of a new one,
when it has the right shape: a program that reads every frame then makes no
new array, as above. The frame is copied once from the camera into the array;
the camera's own buffer goes back to it at once.

## The state of a camera

`camera.state` tells where a camera is; a program reads it in `update()`:

| State | Meaning | `read()` |
|---|---|---|
| `"pending"` | the system waits for the user to allow the camera | `null` |
| `"open"` | the video comes | frames |
| `"denied"` | the user, or the system's settings, refused it | `null` |
| `"lost"` | the camera was unplugged | `null` |
| `"closed"` | `close()` was called | throws an `Error` |

```js
export function update(dt) {
    if (camera.state === "lost") {
        camera.close();
        camera = openFirstCamera();     // the program's own choice
        return;
    }

    frame = camera.read(frame?.pixels);
}
```

A camera plugged back in gets a new `id`: `listCameras()` gives it.

## Measuring

`camera.stats` counts what the program saw since the camera was opened:

| Field | What it counts |
|---|---|
| `received` | frames delivered by the camera |
| `skipped` | frames delivered and replaced by a newer one before a `read()` |
| `fps` | the rate of the frames delivered, over the last second |

A program that reads at the rate of its frames (60 a second) and a camera at
30 a second skip nothing; a program slower than its camera skips the
difference.
