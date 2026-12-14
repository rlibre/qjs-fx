# Native plugins

Origin: the vision in `ideas/vision.md`. User documentation:
[the guide's page](../guide/plugins.md).

## Goal

Let a program use a native library that the engine does not carry, without
making the engine heavier and without rebuilding it:

```js
import * as cv from "plugin/opencv";
```

A plugin is a DLL (`.dll` on Windows, `.so` on Linux) written in C++ with
jsbind, as the engine's own modules, loaded by `qjsfx-run`, the player or a
game's executable when a program imports it. The system is generic: OpenCV
is its first user, not its reason.

Plugins are written by the qjsfx author only, in the qjsfx tree, with the same
compiler as the engine. They are trusted code: see [Security](#security).

## Where things are

| What | Where |
|---|---|
| The SDK: the interface, the list of functions, the relays | `plugins/sdk/` |
| The loader of the engine | `common/runtime/plugins.h`, `plugins.cpp` |
| Opening a library (Windows, Linux) | `files::openLibrary`, `files::librarySymbol` (`common/runtime/files.h`) |
| The permission | `rt::Permissions::allowPlugin` / `mayUsePlugin`; `app/desktop_permissions.cpp` |
| The tool | `tool/js/plugins.js` (`qjsfx:plugins`), `project.js`, `build.js`, `typings.js`, `executable.js` |
| The build of a plugin | `pluginProject()` in `premake5.lua` |
| The plugins of the tests | `tests/plugins/test-hello`, `tests/plugins/test-badabi` |

## The table of functions

A plugin built with jsbind calls QuickJS (`JS_NewObject`, `JS_SetPropertyStr`,
`js_mallocz`...), and QuickJS lives in the executable. The engine hands the
plugin a versioned table of these functions (`QjsfxHost`) when it loads it.
The plugin therefore works the same in every executable that runs programs:
`qjsfx-run.exe`, `qjsfx-player.exe`, and a game's executable, whatever its
name.

The functions of the table are listed once, in
`plugins/sdk/qjsfx_plugin_functions.h`, as `QJSFX_FUNCTION(result, name,
parameters, arguments)` lines, and the list is read three times:

- `qjsfx_plugin.h` declares a member of `QjsfxHost` for each;
- the engine (`plugins.cpp`, `makeHost`) fills the table with them;
- `qjsfx_plugin_relay.cpp`, the static library `qjsfx-plugin-relay` linked
  into every plugin, defines each one as a call through the table.

`quickjs.h` and jsbind therefore compile unchanged in a plugin: a DLL must have
all its imports resolved when it is linked, and the relays are what resolves
them. The same works on Linux, without `-rdynamic`. The `JS_Throw*Error`
functions take a format and variable arguments: their relays format the
message, then give it to the engine's function as one string.

Besides QuickJS, the table carries the engine's memory functions
(`memory::allocate`, `reallocate`, `release`), which jsbind uses: the relay
library defines them as calls to the engine's. The table grows with its
users: a function added to the list raises the ABI version.

## The interface

`plugins/sdk/qjsfx_plugin.h`:

- **`QjsfxHost`**, the table (engine to plugin): `QJSFX_PLUGIN_ABI` of the
  engine, its memory functions, its QuickJS functions.
- **`QjsfxPlugin`**, the description (plugin to engine), static in the
  plugin: the ABI version and the layout of `quickjs.h` it was built with,
  its name, its version `"major.minor"`, its modules (`QjsfxModule`: import
  name and the function that creates it, the `jsNewModule_<name>` of jsbind's
  `JS_MODULE`), and `programEnding`, called at the end of each program.
- **The entry function** `qjsfxPluginEntry`, the only symbol a plugin
  exports: it keeps the table and returns the description, nothing else.

Writing a plugin:

```cpp
#include "jsbind.h"
#include "qjsfx_plugin.h"

JS_MODULE(hello, module) {
    JS_FUNCTION(module, greet);
}

static const QjsfxModule MODULES[] = { { "plugin/hello", &jsNewModule_hello } };
static const QjsfxPlugin PLUGIN = QJSFX_PLUGIN_DESCRIPTION("hello", "1.2", MODULES, nullptr);
QJSFX_PLUGIN(PLUGIN)
```

and in `premake5.lua`, `pluginProject("hello", "plugins/hello", "hello.d.ts")`:
the library goes to `bin/<config>/plugins/hello.dll`, its typings beside it.
On Linux the plugin's symbols are hidden (`-fvisibility=hidden`) but the entry
function.

## The ABI version

The inline functions of `quickjs.h` are compiled into the plugin: `JS_FreeValue`
changes the reference count in place, with NaN boxing and the immortal
threshold of our engine (`JS_REF_COUNT_IS_MORTAL`). The ABI therefore covers
two things: the table, and that part of `quickjs.h`'s layout.

- `QJSFX_PLUGIN_ABI`, an integer raised by hand when `QjsfxHost`,
  `QjsfxPlugin`, the list of functions or the part of `quickjs.h` compiled
  into a plugin changes;
- `QjsfxLayout`, compared at load: `sizeof(JSValue)`, NaN boxing, the immortal
  threshold.

A mismatch refuses the plugin before anything of it runs, with a message that
names it. Since plugins are rebuilt with the engine, the check is there to
catch a stale DLL.

## Rules for a plugin

- No C++ object and no exception crosses the boundary. A plugin catches its
  library's exceptions (OpenCV's `cv::Exception`) and turns them into JS
  errors.
- Memory is freed by the side that allocated it.
- A plugin never creates its own QuickJS runtime or context.
- Threads of a plugin never touch QuickJS: they post to the loop.

## Declaring and granting a plugin

A program declares the plugins it depends on, with a version, at the top
level of `qjsfx.json`, and grants them in its permissions, like the other
kinds:

```jsonc
{
    "plugins": { "opencv": "1.2" },      // the dependency: build, types, copy of the DLL
    "desktop": {
        "permissions": {
            "plugins": ["opencv"]        // or true: the grant, at run time
        }
    }
}
```

- **Version rule**: the plugin loaded has the same major version as the one
  asked, and a minor version at least as high. This is separate from the ABI
  check, which always happens.
- **qjsfx-run** grants more with `--allow-plugins[=name,...]`, as it does
  with `-R`, `-W`, `-N`, `-E` for the other kinds; `-A` grants every plugin.
- The `plugins` setting is copied into the package's manifest by
  `qjsfx build`; the permissions are checked by the tool
  (`tool/js/project.js`, `PERMISSION_KINDS`), copied into the manifest, and
  read at run time by `app/desktop_permissions.cpp` into `rt::Permissions`.

## Loading

When a program imports a module `plugin/<name>` or `plugin/<name>/...`, the
module loader of the runtime (`common/runtime/program.cpp`) hands it to
`plugins::loadModule`, which checks, in this order:

1. the plugin is declared in the program's manifest;
2. it is granted by the permissions of the run;
3. it is loaded already, or it is loaded now: the file
   `plugins/<name>.dll` (`.so`) next to the executable, opened by full path,
   its entry function called, its ABI version, its layout and its name
   checked;
4. its version satisfies the one declared;
5. it has a module of that name, which is then created in the program's
   context.

Each refusal throws an `Error` that names the plugin and the reason.

- **The search of a library's dependencies** is restricted to its folder and
  the system's: `LoadLibraryExW` with `LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR |
  LOAD_LIBRARY_SEARCH_SYSTEM32`, never the current folder or the `PATH`. On
  Linux, `dlopen` with `RTLD_NOW | RTLD_LOCAL`.
- **A library is loaded once per process and never unloaded.** This settles
  at once every question of finalizers, callbacks or threads still pointing
  to its code.
- **The grant is checked at each import**, not only when the library is
  loaded: qjsfx-run runs programs one after the other, and a library loaded
  for one program must not serve the next one unless it is granted.

## Life cycle

- The modules of a plugin are created again for each program (each
  context), as the engine's own.
- At the end of a program, `rt::runProgram` calls `plugins::programEnding`
  after `RunHooks::finished`: the loop has ended and the context is not freed
  yet. Each plugin loaded is told (`QjsfxPlugin::programEnding`): it stops its
  threads and releases what the program held, so a program reloaded starts
  clean.

## The tool

- Imports: the tool knows native modules by their prefix
  (`NATIVE_PREFIXES = ["sys", "qjsfx", "plugin"]` in `tool/js/library.js`);
  an `import "plugin/x"` of a plugin not declared in `qjsfx.json` fails the
  build.
- Types: each plugin ships its `.d.ts` with its library; `qjsfx build` adds
  those of the declared plugins to `.qjsfx/types/index.d.ts`. A plugin whose
  typings are missing gets a framed warning.
- Executable: `qjsfx build --executable` copies the declared plugins into a
  `build/plugins/` folder next to the executable. A game with plugins is
  therefore an executable plus its DLLs, not one file.

## Security

- A plugin is native code: it is not limited by the permissions of the
  JavaScript sandbox. Granting a plugin amounts to trusting it with
  everything.
- The permissions protect the user from the program: it cannot do more than
  it declares, and what it declares is visible. They do not protect from
  someone who can write the program's files: the manifest inside a package
  can be edited, and a DLL of `plugins/` replaced. Such a person can replace
  the executable as well.
- The risk proper to DLLs, a DLL planted in a folder that Windows searches, is
  handled by the way of loading (above).
- The integrity of a distributed game (signing the executable and the DLLs)
  is left for later: `ideas/signature.md`.

## Tests

`tests/run-tests.sh` (Release and Debug):

- `tests/plugin` imports `test-hello` 1.2, declared `"1.0"` and granted: its
  functions, a class, its errors, through the table;
- `tests/plugins/<case>` must be refused when it starts: not granted,
  missing, too old, of another major version, built for another engine
  (`test-badabi` declares the next ABI version);
- the typings of `test-hello` in the project, and its library beside the
  executable of `tests/plugin` (which runs with it);
- the tool refuses a plugin not declared, and a version not `"major.minor"`.
