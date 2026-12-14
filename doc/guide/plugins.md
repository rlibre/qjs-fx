# Plugins

A plugin adds native modules to qjsfx without being part of the engine: a
library too large or too special for every game, such as OpenCV, comes as a
plugin that only the programs needing it load. A program imports the modules
of a plugin under the prefix `plugin/`:

```js
import * as cv from "plugin/opencv";
```

The plugins available are listed at the end of this page.

## Declaring a plugin

A program that uses a plugin says so twice in its `qjsfx.json`: once as a
dependency, with the version it needs, and once as a permission, like files
or the network (see [the project](project.md#desktop)).

```json
{
    "name": "inspection",
    "plugins": {
        "opencv": "1.2"
    },
    "desktop": {
        "permissions": {
            "plugins": ["opencv"]
        }
    }
}
```

- **`plugins`** (top level) lists the plugins the program imports, each with
  the version it was written for. `qjsfx build` uses it: an import
  `plugin/<name>` of a plugin not listed fails the build, and the typings of
  the plugins listed are given to VS Code with the engine's.
- **`desktop.permissions.plugins`** grants them when the program runs:
  `true` (every plugin listed) or a list of names. A plugin not granted cannot
  be imported, even when its file is there.

### Versions

A version is `"major.minor"`. The plugin found must have the same major
version as the one asked and a minor version at least as high: a program
written for `"1.2"` runs with a plugin `1.2` or `1.5`, not with `1.1` or
`2.0`.

## Running a program with plugins

The plugins are files (`.dll` on Windows) in a folder `plugins/` next to the
executable that runs the program:

- for `qjsfx-run`, next to `qjsfx-run`;
- for a game made into an executable, next to the game's executable.

A plugin is looked for only there: never in the current folder or in the
`PATH`.

`qjsfx-run` can grant plugins to every program it runs, as it grants files or
the network (see [tools](tools.md#qjsfx-run)):

```sh
qjsfx-run --allow-plugins=opencv
qjsfx-run --allow-plugins
```

The first grants the plugin `opencv`, the second every plugin; `-A` grants
every plugin too, with everything else.

## Making an executable

`qjsfx build --executable` copies the plugins the program declares into a
folder `plugins/` next to the executable. A game with plugins is therefore not
one file any more: the executable and its folder `plugins/` go together.

## When a plugin cannot be used

An import of a plugin throws an `Error` that names the plugin and the reason:

- its file is not in the folder `plugins/`;
- its version is older than the one asked, or of another major version;
- it was built for another version of the engine: the plugin must be updated
  along with qjsfx;
- it is not granted by the permissions of the program.

## A plugin is trusted code

A plugin is native code: it runs with every right of the process, and the
permissions of the program do not limit it. Granting a plugin amounts to
trusting it with everything; use only plugins that come with qjsfx.

## The plugins

| Plugin | Module | What it gives |
|---|---|---|
| `opencv` | `plugin/opencv` | image processing and computer vision with OpenCV (see [OpenCV](opencv.md)) |
