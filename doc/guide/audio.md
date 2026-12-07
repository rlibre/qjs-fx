# Audio

The module `qjsfx/audio` plays sounds made from WAV, OGG (Vorbis), MP3 or
FLAC files. A sound is made once with `newSound()`; each `play()` of it starts
a voice, which can be changed or stopped while it plays. Up to 64 voices play
at once, and their mix is limited so that sounds that add up do not crackle.

The full reference is in the typings VS Code shows for `qjsfx/audio`.

## Making a sound

`newSound(file, options)` takes the bytes of a sound file, as an import with
`{ type: "bytes" }` gives them (see [program.md](program.md)): the file is
then copied into the package by `qjsfx build`.

```js
import { newSound } from "qjsfx/audio";
import boomFile from "./boom.wav" with { type: "bytes" };
import musicFile from "./music.ogg" with { type: "bytes" };

let boom;
let music;

export function load() {
    boom = newSound(boomFile);
    music = newSound(musicFile, { stream: true });
}
```

The one option, `stream`, chooses how the sound is decoded:

- `stream: false` (default): decoded into memory at once. For sound effects:
  short, played often.
- `stream: true`: decoded while it plays. For music and long sounds, which
  would take a lot of memory once decoded.

`newSound` throws an `Error` with the reason when the file cannot be decoded,
or when there is no sound device; an unknown option is a `TypeError`.

`sound.duration` is the length of the sound in seconds, or `-1` when the file
does not say.

## Playing a sound

`sound.play(options)` starts a new voice and returns it. A sound can be played
as many times as wanted, also while it is playing already: each play is a
voice of its own.

| Option | Default | Meaning |
| --- | --- | --- |
| `volume` | `1` | 0 is silent, 1 as recorded, more amplifies |
| `pan` | `0` | -1 left, 0 centered, 1 right |
| `pitch` | `1` | a speed ratio from 0.01 to 100: 2 plays an octave higher and twice as fast |
| `loop` | `false` | `true`: plays again from the start for ever, until `stop()` |

The pan fades the far side and leaves the near side as it is: at `-1` only the
left channel is heard.

A volume below 0, a pan out of -1..1 or a pitch out of 0.01..100 is a
`RangeError`; an unknown option is a `TypeError`. When 64 voices are playing
already, `play()` throws an `Error`.

```js
import { newSound } from "qjsfx/audio";
import bumperFile from "./bumper.wav" with { type: "bytes" };

let bumper;

export function load() {
    bumper = newSound(bumperFile);
}

export function keypressed(key) {
    if (key === "space") {
        // a little variation each time
        bumper.play({ volume: 0.7, pitch: 0.9 + Math.random() * 0.2 });
    }

    if (key === "left") {
        bumper.play({ pan: -1 });
    }
}
```

## Voices

The `Voice` returned by `play()` controls that one play:

- `voice.stop()`: silent at once (nothing when it has ended already).
- `voice.isPlaying()`: `true` until it ends or is stopped.
- `voice.setVolume(volume)`, `voice.setPan(pan)`, `voice.setPitch(pitch)`:
  change it from now, with the same ranges as the options of `play()` (a
  value out of range is a `RangeError`).

Keep the voice only when it must be changed or stopped later. A voice that
the program drops plays to its end anyway. A voice counts among the 64 while
it plays, and also as long as the program keeps its `Voice` object, even
after it has ended: drop the voices you no longer need.

A music that can be switched on and off, as the demos do:

```js
import { newSound } from "qjsfx/audio";
import musicFile from "./music.mp3" with { type: "bytes" };

let music;
let musicVoice = null;

export function load() {
    music = newSound(musicFile, { stream: true });
}

export function keypressed(key) {
    if (key !== "m") {
        return;
    }

    const playing = musicVoice !== null && musicVoice.isPlaying();
    if (playing) {
        musicVoice.stop();
        musicVoice = null;
    } else {
        musicVoice = music.play({ loop: true, volume: 0.5 });
    }
}
```

Every voice stops when the program ends.

## The volume of everything

`setVolume(volume)` sets the volume of the whole mix: 0 or more (a value below
0 is a `RangeError`), 1 at the start of each run. The demos give it to the
player as a setting:

```js
import { setVolume } from "qjsfx/audio";

const settings = { volume: 0.8 };

export function load() {
    setVolume(settings.volume);
}
```

## The mix is limited

When several voices play at once, their samples add up and the sum can go
over full scale. Clipped hard at full scale, it would crackle. qjsfx avoids
this: the voices are mixed with 12 dB of room (the sum may reach four times
full scale), then the mix goes through a limiter before the sound device. The
limiter does not change a mix that stays below its threshold (95 % of full
scale); above it, it brings the level down smoothly (it reacts in 0.2 ms and
lets go over 100 ms), and its output never reaches full scale.

What it means for a program:

- many sounds at once do not crackle: the loudest moments are only brought
  down a little;
- a single sound at a normal level is played as it is;
- a sound that already crackles in its file still does.
