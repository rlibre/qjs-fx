# Measures of the engine

Two measure builds, taken from qjsx (2026-12-11), each in folders of its own:
the usual executables of `bin/Release` and `bin/Debug` stay as they are.

## Where the time goes in the native code: the native profiler

A thread suspends the JS thread at regular intervals and reads where it is
in the native code (Windows only, `common/runtime/native_profiler_win.cpp`).

```sh
premake5 gmake --cc=gcc --shell=posix --native-profiler
make -C build/profiler config=profile        # bin/profiler/Profile
premake5 gmake --cc=gcc --shell=posix        # the usual makefiles back
```

The program measured starts and stops the sampling itself, then prints the
samples in the form `native-profile.sh` reads:

```js
// counted by address, between "PROFILE begin" and "PROFILE end"
function printProfile(name, samples) {
    const counts = new Map();
    for (const sample of samples) {
        counts.set(sample, (counts.get(sample) ?? 0) + 1);
    }

    console.log(`PROFILE begin ${name} ${samples.length} samples`);
    for (const [address, count] of counts) {
        console.log(`sample ${address.toString(16)} ${count}`);
    }

    console.log("PROFILE end");
}

__nativeProfileStart(100, 1000000);   // every 100 us, at most a million samples
work();
const bytes = __nativeProfileStop();  // the bytes of a Uint32Array: read them by 4
printProfile("work", new Uint32Array(bytes.buffer, bytes.byteOffset, bytes.length / 4));
```

Build it with `bin/profiler/Profile/qjsfx`, run it with
`bin/profiler/Profile/qjsfx-run` and keep its output, then:

```sh
bash tools/profile/native-profile.sh output.txt
```

It prints the share of the work of each source file of the engine and of each
function (`addr2line` names them: the Profile configuration keeps the debug
information), and how many samples found the JS thread waiting in a system
library.

## What the interpreter executes: the opcode counts

```sh
premake5 gmake --cc=gcc --shell=posix --opcode-stats
make -C build/stats config=release           # bin/stats/Release
premake5 gmake --cc=gcc --shell=posix        # the usual makefiles back
```

`__opcodeStats("start")` clears the counts and starts counting;
`__opcodeStats("read")` gives them as text: a line `opcodes <total>`, one line
`<count> <name>` per opcode executed (the most frequent first), then a line
`pairs <total>` and the 60 most frequent pairs of opcodes
(`<count> <first> <second>`). Engine change AN (`doc/engine-changes.md`).
