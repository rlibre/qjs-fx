--          _          __
--  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
-- / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
-- \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
--    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)

-- qjsfx build, on the model of qjsx's.
--   premake5 gmake --cc=gcc --shell=posix
--   make -C build config=release        (or config=debug)
--
-- Configurations:
--   Debug     no optimization, debug info, asserts (JS_FreeRuntime checks for leaks)
--   Release   optimized, no debug info, symbols stripped
--
-- Projects:
--   qjsfx-engine         the engine (engine/qjsx, from qjsx) WITH its compiler, static library
--   qjsfx-engine-target  the same without compiler (no eval), for qjsfx-run
--   qjsfx-freetype       FreeType 2.15.0 (3rdparty), the modules of graphics/qjsfx_ftmodule.h
--   qjsfx-lodepng        lodepng (3rdparty), the PNG decoder only (graphics/png_image.cpp)
--   qjsfx-mixer          SDL3_mixer 3.2.6 (3rdparty), built here with four decoders only
--   qjsfx                the tool: compiles a project into a package (qjsfx build),
--                        a library into a .qjslib (qjsfx mklib); makes
--                        stdlib.qjslib next to itself after its link
--   qjsfx-run            runs a package in a window
--   qjsfx-player         qjsfx-run without the tool's agent, for a game made into one executable
--   qjsfx-plugin-relay   what every plugin links: QuickJS through the engine's table (plugins/sdk)
--   plugin-<name>        a plugin: bin/<config>/plugins/<name>.dll (.so) and its typings
--
-- Folders: engine/ (QuickJS), common/ (jsbind, runtime: from qjsx),
-- graphics/ (the 2D renderer on WebGPU, fonts, images), app/ (qjsfx-run:
-- the window, the JS thread, the native modules), tool/ (the tool, its
-- commands in tool/js), lib/stdlib (the standard library), tools/ (build
-- helpers). Headers are included by their name
-- alone: every folder below is in the include path, and no two headers share
-- a name.

local QJSX = "engine/qjsx"
local QUICKJS_VERSION = io.readfile(QJSX .. "/VERSION"):gsub("%s+", "")
local WGPU = "3rdparty/wgpu-native-29.0.1.1"
local FREETYPE = "3rdparty/freetype-2.15.0"
local LODEPNG = "3rdparty/lodepng-079d5f9"
local MIXER = "3rdparty/SDL3_mixer-3.2.6"
-- SDL3: its sources (a submodule of git), built static by CMake
-- (doc/guide/getting-started.md), linked into every executable; the
-- programs compile with the public headers of the sources.
local SDL_SOURCE = "3rdparty/SDL3-src/SDL3-3.4.22"
local SDL_STATIC = "3rdparty/SDL3-src/build-static/libSDL3.a"
local EMBED_TOOL = path.getabsolute("tools/embed-js.lua")

-- The typings of the API of the programs (a .d.ts next to each module),
-- embedded in the tool as "qjsfx:types" by tools/embed-types.lua (the same
-- folders as its TYPING_FILES): the tool writes them in each project.
local EMBED_TYPES = path.getabsolute("tools/embed-types.lua")
local TYPING_FILES = { "common/runtime/modules/*.d.ts", "app/*.d.ts", "lib/stdlib/src/*.d.ts",
                       "lib/stdlib/src/*/*.d.ts" }

-- What lodepng is built with, given to lodepng.cpp AND to the code that
-- includes lodepng.h (both must see the same declarations): the decoder
-- only, no file functions (files go through common/runtime/files), no
-- ancillary chunks (text, ICC profiles...: skipped, not parsed), no C++
-- wrappers. Why: graphics/png_image.cpp.
local LODEPNG_DEFINES = {
    "LODEPNG_NO_COMPILE_ENCODER",
    "LODEPNG_NO_COMPILE_DISK",
    "LODEPNG_NO_COMPILE_ANCILLARY_CHUNKS",
    "LODEPNG_NO_COMPILE_CPP",
}

-- Measures (from qjsx, 2026-12-11), each in folders of its own so that the
-- usual executables stay as they are:
--   premake5 gmake --cc=gcc --shell=posix --opcode-stats
--     every executed opcode and pair of opcodes counted by the interpreter
--     (engine define QJSX_OPCODE_STATS, global __opcodeStats()):
--     make -C build/stats config=release   (bin/stats/Release)
--   premake5 gmake --cc=gcc --shell=posix --native-profiler
--     where the JS thread is in the native code, sampled (QJSX_NATIVE_PROFILER,
--     globals __nativeProfileStart / __nativeProfileStop, Windows only,
--     common/runtime/native_profiler_win.cpp); the Profile configuration
--     keeps the debug info that tools/profile/native-profile.sh reads:
--     make -C build/profiler config=profile   (bin/profiler/Profile)
newoption {
    trigger = "opcode-stats",
    description = "Measure build: count the opcodes executed (build/stats, bin/stats)",
}
local OPCODE_STATS = _OPTIONS["opcode-stats"] ~= nil

newoption {
    trigger = "native-profiler",
    description = "Measure build: sample the native code of the JS thread (build/profiler, bin/profiler)",
}
local NATIVE_PROFILER = _OPTIONS["native-profiler"] ~= nil

-- The folder of the executables of a configuration (the measure builds have
-- their own); the plugins go in its folder plugins/.
local TARGET_FOLDER = "bin/%{cfg.buildcfg}"
if OPCODE_STATS then
    TARGET_FOLDER = "bin/stats/%{cfg.buildcfg}"
elseif NATIVE_PROFILER then
    TARGET_FOLDER = "bin/profiler/%{cfg.buildcfg}"
end

workspace "qjsfx"
    configurations { "Debug", "Release", "Profile" }
    targetdir(TARGET_FOLDER)
    if OPCODE_STATS then
        location "build/stats"
        objdir "build/stats/obj/%{prj.name}/%{cfg.buildcfg}"
        defines { "QJSX_OPCODE_STATS" }
    elseif NATIVE_PROFILER then
        location "build/profiler"
        objdir "build/profiler/obj/%{prj.name}/%{cfg.buildcfg}"
        defines { "QJSX_NATIVE_PROFILER" }
    else
        location "build"
        objdir "build/obj/%{prj.name}/%{cfg.buildcfg}"
    end

    -- On Windows the executables are static: MinGW's runtime (libgcc,
    -- libstdc++, winpthread) is linked in. Else Windows takes the first
    -- copies of its DLLs found through the PATH, which may come from another
    -- MinGW built for another C runtime (a crash in free(): see the notes of
    -- the trials, toolchain.md).
    filter "system:windows"
        linkoptions { "-static" }

    -- QJSFX_BUILD_CONFIG: the configuration's name, as a string, for the
    -- programs (sys/info systemInfo().build.config: user, 2026-12-14, the
    -- benchmarks say which build measured them)
    filter "configurations:Debug"
        defines { "DEBUG", 'QJSFX_BUILD_CONFIG="Debug"' }
        symbols "On"
        optimize "Off"

    -- Release: each function and each datum in its own section, so that the
    -- link leaves out those nothing calls (--gc-sections; with the Rust
    -- objects of wgpu-native, already one section a function). Measured on
    -- the player (user, 2026-12-08: a smaller executable).
    filter "configurations:Release"
        defines { "NDEBUG", 'QJSFX_BUILD_CONFIG="Release"' }
        symbols "Off"
        optimize "Speed"
        buildoptions { "-ffunction-sections", "-fdata-sections" }
        linkoptions { "-s", "-Wl,--gc-sections" }

    -- Profile: the code of Release with its debug info (the names of the
    -- native profiler, tools/profile/native-profile.sh)
    filter "configurations:Profile"
        defines { "NDEBUG", 'QJSFX_BUILD_CONFIG="Profile"' }
        symbols "On"
        optimize "Speed"

    filter {}

-- The engine as a static library. 'withCompiler' false: no compiler/ (no
-- eval), as qjsfx-run, which gets its code as bytecode in a package.
local function engineLibrary(name, withCompiler)
    project(name)
        kind "StaticLib"
        language "C"
        cdialect "gnu11"
        includedirs { QJSX }
        defines { "_GNU_SOURCE", 'CONFIG_VERSION="' .. QUICKJS_VERSION .. '"' }
        buildoptions { "-fwrapv", "-Wall", "-Wno-array-bounds", "-Wno-format-truncation", "-Wno-infinite-recursion" }
        files {
            QJSX .. "/core/*.c",
            QJSX .. "/bytecode/*.c",
            QJSX .. "/builtins/*.c",
            QJSX .. "/cutils.c",
            QJSX .. "/dtoa.c",
            QJSX .. "/libregexp.c",
            QJSX .. "/libunicode.c",
        }
        if withCompiler then
            files { QJSX .. "/compiler/*.c" }
        else
            defines { "QJSX_NO_COMPILER" }
        end
        filter "system:windows"
            defines { "__USE_MINGW_ANSI_STDIO" }
        filter {}
end

engineLibrary("qjsfx-engine", true)
engineLibrary("qjsfx-engine-target", false)

-- The system libraries of Windows each static library calls: SDL3's (its
-- sdl3.pc), wgpu-native's, ours (BCryptGenRandom for sys::randomBytes, the
-- sockets of common/net).
local SDL_SYSTEM_LIBRARIES = {
    "kernel32", "user32", "gdi32", "winmm", "imm32", "ole32", "oleaut32", "version", "uuid",
    "advapi32", "setupapi", "shell32", "dinput8",
}
local WGPU_SYSTEM_LIBRARIES = {
    "ws2_32", "userenv", "bcrypt", "ntdll", "opengl32", "d3dcompiler", "dxgi", "d3d12", "propsys", "runtimeobject",
}
local OWN_SYSTEM_LIBRARIES = { "bcrypt", "ws2_32" }

-- Every executable links everything in (user, 2026-12-14: one SDL, built
-- from its sources, its camera on, the same in development and in a game
-- shipped; no DLL beside the executables). 'withGame': qjsfx-run and the
-- player also link our SDL3_mixer and wgpu-native; the tool only SDL3. The
-- static libraries are link options, in the order they need each other
-- (SDL3_mixer calls SDL3): link options come after the objects on gmake's
-- link line, where an archive must be, but before the 'links', the system
-- libraries they call.
local function linkStatic(withGame)
    if withGame then
        dependson { "qjsfx-mixer" }
        linkoptions { '"%{cfg.targetdir}/qjsfx-mixer.lib"' }
    end

    linkoptions { '"' .. path.getabsolute(SDL_STATIC) .. '"' }

    if withGame then
        linkoptions { '"' .. path.getabsolute(WGPU .. "/lib/libwgpu_native.a") .. '"' }
    end

    filter "system:windows"
        links(SDL_SYSTEM_LIBRARIES)
        if withGame then
            links(WGPU_SYSTEM_LIBRARIES)
        end
        links(OWN_SYSTEM_LIBRARIES)
    filter {}
end

-- What the two executables share: jsbind, the runtime and the sockets
-- (from qjsx).
local function runtimeSources()
    includedirs {
        QJSX,
        "common/jsbind",
        "common/runtime",
        "common/runtime/modules",
        "common/net",
        "plugins/sdk",
        SDL_SOURCE .. "/include",
    }
    defines { 'CONFIG_VERSION="' .. QUICKJS_VERSION .. '"' }
    buildoptions { "-fno-exceptions", "-fno-rtti", "-Wall" }
    files {
        "common/jsbind/*.h",
        "common/runtime/*.h",
        "common/runtime/*.cpp",
        "common/runtime/modules/*.h",
        "common/runtime/modules/*.cpp",
        "common/net/*.h",
        "common/net/*.cpp",
    }
end

-- The icon of an executable file on Windows (app/resources/qjsfx.rc, its
-- qjsfx.ico made by tools/make-icon.ps1), compiled by windres: the icon the
-- Explorer shows. A game made by `qjsfx build --executable` is a copy of the
-- player: it has it too.
local function executableIcon()
    filter "system:windows"
        files { "app/resources/qjsfx.rc" }
        resincludedirs { "app/resources" }
    filter {}
end

-- FreeType, without its CMake: one file per module (it includes the rest),
-- as its docs/INSTALL.ANY says; the modules of graphics/qjsfx_ftmodule.h,
-- chosen in place of FreeType's own list. ftgzip: the sfnt module reads WOFF
-- fonts with it (FT_CONFIG_OPTION_USE_ZLIB, on by default).
project "qjsfx-freetype"
    kind "StaticLib"
    language "C"
    includedirs { "graphics", FREETYPE .. "/include" }
    defines { "FT2_BUILD_LIBRARY", 'FT_CONFIG_MODULES_H="qjsfx_ftmodule.h"' }
    files {
        FREETYPE .. "/src/base/ftsystem.c",
        FREETYPE .. "/src/base/ftinit.c",
        FREETYPE .. "/src/base/ftdebug.c",
        FREETYPE .. "/src/base/ftbase.c",
        FREETYPE .. "/src/base/ftbbox.c",
        FREETYPE .. "/src/base/ftglyph.c",
        FREETYPE .. "/src/base/ftbitmap.c",
        FREETYPE .. "/src/base/ftmm.c",
        FREETYPE .. "/src/sfnt/sfnt.c",
        FREETYPE .. "/src/truetype/truetype.c",
        FREETYPE .. "/src/cff/cff.c",
        FREETYPE .. "/src/psaux/psaux.c",
        FREETYPE .. "/src/psnames/psnames.c",
        FREETYPE .. "/src/pshinter/pshinter.c",
        FREETYPE .. "/src/autofit/autofit.c",
        FREETYPE .. "/src/smooth/smooth.c",
        FREETYPE .. "/src/sdf/sdf.c",
        FREETYPE .. "/src/gzip/ftgzip.c",
    }

-- lodepng, the PNG decoder only (LODEPNG_DEFINES). Its own warnings are not
-- ours: built without -Wall.
project "qjsfx-lodepng"
    kind "StaticLib"
    language "C++"
    cppdialect "C++17"
    includedirs { LODEPNG }
    defines { LODEPNG_DEFINES }
    files { LODEPNG .. "/lodepng.cpp" }

-- SDL3_mixer, built here (user, 2026-12-05: from its sources, not its DLL;
-- the one-file executable will need it static anyway) with the decoders of
-- WAV, OGG Vorbis (stb_vorbis), MP3 (dr_mp3) and FLAC (dr_flac) only: the
-- others (AIFF, VOC, AU, MIDI, modules, Opus...) are not compiled in, less
-- to trust (its notes: "only intended for use with trusted content"). Its
-- sources are compiled whole; a decoder whose DECODER_ define is missing
-- compiles to nothing. Static: SDL_DECLSPEC is empty without DLL_EXPORT.
-- Its own warnings are not ours: built without -Wall.
project "qjsfx-mixer"
    kind "StaticLib"
    language "C"
    cdialect "C99"
    includedirs { MIXER .. "/include", MIXER .. "/src", MIXER .. "/src/codecs", SDL_SOURCE .. "/include" }
    defines {
        "BUILD_SDL",
        "SDL_BUILD_MAJOR_VERSION=3", "SDL_BUILD_MINOR_VERSION=2", "SDL_BUILD_MICRO_VERSION=6",
        "DECODER_WAV", "DECODER_OGGVORBIS_STB", "DECODER_MP3_DRMP3", "DECODER_FLAC_DRFLAC",
    }
    files { MIXER .. "/src/*.c" }

-- The tool: QuickJS with its compiler, the commands written in JS
-- (tool/js/name.js, embedded as the modules "qjsfx:name"), and the standard
-- library (lib/stdlib/src/name.js, embedded as "stdlib/name": the tool needs
-- stdlib/path itself).
project "qjsfx"
    kind "ConsoleApp"
    language "C++"
    cppdialect "C++17"
    runtimeSources()
    includedirs { "tool" }
    files {
        "tool/*.h",
        "tool/*.cpp",
        "tool/js/*.js",
        "lib/stdlib/src/*.js",
        "common/runtime/modules/globals.d.ts",
    }
    links { "qjsfx-engine" }
    executableIcon()

    filter "files:tool/js/*.js"
        buildmessage "embedding %{file.name}"
        buildcommands {
            'premake5 --file="' .. EMBED_TOOL .. '" embed-js --input="%{file.abspath}"'
                .. ' --output="%{cfg.objdir}/%{file.basename}.js.cpp" --name="qjsfx:%{file.basename}"',
        }
        buildoutputs { "%{cfg.objdir}/%{file.basename}.js.cpp" }
        buildinputs { EMBED_TOOL }
        compilebuildoutputs "On"

    filter "files:lib/stdlib/src/*.js"
        buildmessage "embedding stdlib/%{file.name}"
        buildcommands {
            'premake5 --file="' .. EMBED_TOOL .. '" embed-js --input="%{file.abspath}"'
                .. ' --output="%{cfg.objdir}/stdlib-%{file.basename}.js.cpp" --name="stdlib/%{file.basename}"',
        }
        buildoutputs { "%{cfg.objdir}/stdlib-%{file.basename}.js.cpp" }
        buildinputs { EMBED_TOOL }
        compilebuildoutputs "On"

    -- every typing in one module; the rule hangs on globals.d.ts and runs
    -- again when any of them changes
    filter "files:common/runtime/modules/globals.d.ts"
        buildmessage "embedding the typings"
        buildcommands {
            'premake5 --file="' .. EMBED_TYPES .. '" embed-types --input="' .. path.getabsolute(".")
                .. '" --output="%{cfg.objdir}/types.cpp"',
        }
        buildoutputs { "%{cfg.objdir}/types.cpp" }
        buildinputs(table.join({ EMBED_TYPES }, os.matchfiles(TYPING_FILES[1]), os.matchfiles(TYPING_FILES[2]),
                               os.matchfiles(TYPING_FILES[3]), os.matchfiles(TYPING_FILES[4])))
        compilebuildoutputs "On"
    filter {}

    linkStatic(false)

    -- The standard library is delivered as a file next to the executable
    -- (stdlib.qjslib): the tool just linked makes it from lib/stdlib.
    postbuildmessage "making stdlib.qjslib"
    postbuildcommands {
        '"%{cfg.buildtarget.abspath}" mklib "' .. path.getabsolute("lib/stdlib")
            .. '" --output "%{cfg.targetdir}/stdlib.qjslib"',
    }

-- The standard library made again when one of its files changed since
-- stdlib.qjslib was made (the post-build step of the tool makes it only when
-- the tool is linked again: a change of lib/stdlib alone left it old). The
-- check is tools/stdlib-check.sh.
project "qjsfx-stdlib"
    kind "Makefile"
    dependson { "qjsfx" }
    buildmessage "checking stdlib.qjslib"
    buildcommands {
        'sh "' .. path.getabsolute("tools/stdlib-check.sh") .. '" "' .. path.getabsolute("lib/stdlib")
            .. '" "%{cfg.targetdir}"',
    }

-- qjsfx-run: runs packages in a window, with the agent of the tool and the
-- debugger stub (common/agent, from qjsx). No compiler (no eval): the code
-- comes as bytecode, made by the tool.
project "qjsfx-run"
    kind "ConsoleApp"
    language "C++"
    cppdialect "C++17"
    runtimeSources()
    includedirs {
        "common/agent",
        "graphics",
        "app",
        MIXER .. "/include",
        WGPU .. "/include",
        FREETYPE .. "/include",
        LODEPNG,
    }
    defines { "QJSX_NO_COMPILER", LODEPNG_DEFINES }
    files {
        "common/agent/*.h",
        "common/agent/*.cpp",
        "graphics/*.h",
        "graphics/*.cpp",
        "app/*.h",
        "app/*.cpp",
    }
    links { "qjsfx-engine-target", "qjsfx-freetype", "qjsfx-lodepng" }
    executableIcon()

    linkStatic(true)

-- The player (player/player_main.cpp): qjsfx-run without the agent and the
-- debugger, everything linked in for one executable file. The same sources
-- as qjsfx-run but its main, the runner of the agent and its link.
-- A windowed application (user, 2026-12-07: no console of its own; launched
-- from a terminal it writes there, player/terminal_output.cpp).
project "qjsfx-player"
    kind "WindowedApp"
    language "C++"
    cppdialect "C++17"
    runtimeSources()
    includedirs {
        "graphics",
        "app",
        MIXER .. "/include",
        WGPU .. "/include",
        FREETYPE .. "/include",
        LODEPNG,
    }
    defines { "QJSX_NO_COMPILER", LODEPNG_DEFINES }
    files {
        "graphics/*.h",
        "graphics/*.cpp",
        "app/*.h",
        "app/*.cpp",
        "player/*.cpp",
    }
    removefiles { "app/main.cpp", "app/game_runner.*", "app/agent_link.*" }
    links { "qjsfx-engine-target", "qjsfx-freetype", "qjsfx-lodepng" }
    executableIcon()
    linkStatic(true)

-- ### Plugins ##################################################################

-- The relays every plugin links (plugins/sdk/qjsfx_plugin.h): the QuickJS
-- functions, and the memory functions jsbind uses, called through the table
-- the engine gives the plugin.
project "qjsfx-plugin-relay"
    kind "StaticLib"
    language "C++"
    cppdialect "C++17"
    pic "On"
    includedirs { QJSX, "plugins/sdk", "common/runtime" }
    buildoptions { "-fno-exceptions", "-fno-rtti", "-Wall" }
    files { "plugins/sdk/*.h", "plugins/sdk/*.cpp" }

-- A plugin 'name' made of the sources of 'folder': its library
-- plugins/<name>.dll (.so) next to the executables, and its typings
-- plugins/<name>.d.ts when 'typings' names a file of the folder. Built with
-- jsbind as the engine's modules (no exceptions, no RTTI, unless 'settings'
-- says otherwise); its symbols hidden but its entry function (Linux; a DLL
-- exports only what is marked). Its import library stays with its objects:
-- nothing links against a plugin. 'settings' (may be nil): a function
-- called inside the project, for what a plugin adds (its library...).
local function pluginProject(name, folder, typings, settings)
    project("plugin-" .. name)
        kind "SharedLib"
        language "C++"
        cppdialect "C++17"
        pic "On"
        targetdir(TARGET_FOLDER .. "/plugins")
        targetname(name)
        targetprefix ""
        implibdir "%{cfg.objdir}"
        includedirs { QJSX, "plugins/sdk", "common/jsbind", "common/runtime" }
        exceptionhandling "Off"
        rtti "Off"
        buildoptions { "-Wall" }
        files { folder .. "/*.h", folder .. "/*.cpp" }
        links { "qjsfx-plugin-relay" }
        if typings ~= nil then
            postbuildcommands { 'cp "' .. path.getabsolute(folder .. "/" .. typings) .. '" "%{cfg.targetdir}/"' }
        end

        filter "system:not windows"
            buildoptions { "-fvisibility=hidden" }
        filter {}

        if settings ~= nil then
            settings()
        end
end

-- The plugins of the tests (tests/plugin, tests/plugins).
pluginProject("test-hello", "tests/plugins/test-hello", "test-hello.d.ts")
pluginProject("test-badabi", "tests/plugins/test-badabi", nil)

-- The plugin opencv (doc/design/opencv.md): OpenCV 4 (core, imgproc), built
-- static by CMake (3rdparty/opencv-src/build-static, .claude/notes/
-- plugins.md), linked into it; its functions generated from OpenCV's headers
-- (generated/, tools/opencv/generate.js). OpenCV throws C++ exceptions
-- (caught into JS errors) and uses RTTI; the plugin compiles the arrays of
-- the engine (ndarray.cpp), whose memory goes through the engine's table.
local OPENCV_SOURCE = "3rdparty/opencv-src/opencv-4.14.0"
local OPENCV_BUILD = "3rdparty/opencv-src/build-static"

pluginProject("opencv", "plugins/opencv", "opencv.d.ts", function()
    exceptionhandling "On"
    rtti "On"
    files { "plugins/opencv/generated/*.cpp", "common/runtime/ndarray.cpp" }
    includedirs {
        "plugins/opencv",
        OPENCV_BUILD,
        OPENCV_SOURCE .. "/include",
        OPENCV_SOURCE .. "/modules/core/include",
        OPENCV_SOURCE .. "/modules/imgproc/include",
        OPENCV_SOURCE .. "/modules/objdetect/include",
        OPENCV_SOURCE .. "/modules/calib3d/include",
        OPENCV_SOURCE .. "/modules/features2d/include",
        OPENCV_SOURCE .. "/modules/flann/include",
    }

    -- OpenCV's archives as link options, in the order they need each other
    -- (objdetect needs calib3d, which needs features2d and flann)
    local modules = { "objdetect", "calib3d", "features2d", "flann", "imgproc", "core" }
    for _, module in ipairs(modules) do
        linkoptions { '"' .. path.getabsolute(OPENCV_BUILD .. "/lib/libopencv_" .. module .. "4140.a") .. '"' }
    end

    linkoptions { '"' .. path.getabsolute(OPENCV_BUILD .. "/3rdparty/lib/libzlib.a") .. '"' }

    -- the system's: CoCreateGuid (core)
    filter "system:windows"
        links { "ole32" }
    filter {}
end)
