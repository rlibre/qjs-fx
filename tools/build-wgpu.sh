#!/bin/sh
#          _          __
#  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
# / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
# \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
#    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)

# Builds wgpu-native from its sources (3rdparty/wgpu-native-src, v29.0.1.1)
# for qjsfx, into 3rdparty/wgpu-native-29.0.1.1/lib: the static library the
# player links, the DLL and its import library for qjsfx-run. The libraries
# of the repository were built this way; run it only to build them again.
#
# Smaller than the release of wgpu-native (user, 2026-12-08: the player
# went from 15.8 to 8.5 MB, no frame time lost on examples/bench):
#   - the back ends of Windows qjsfx uses: Vulkan, Direct3D 12 (no OpenGL);
#   - shaders in WGSL only (no SPIR-V nor GLSL in input);
#   - link-time optimization, one codegen unit, optimized for size,
#     panic = abort, symbols stripped.
#
#   sh tools/build-wgpu.sh <cargo home> <libclang folder>
#
# <cargo home>: where cargo keeps the crates it downloads and builds (a
# folder of its own, e.g. C:/temp/cargo). <libclang folder>: a folder that
# holds libclang.dll (bindgen reads the C headers with it). Needs Rust
# (rustup) with the target x86_64-pc-windows-gnu; the Rust of rustup's
# "stable" is used, not the version rust-toolchain.toml asks for (wgpu-native
# needs 1.87 at least).

if [ $# -ne 2 ]; then
    echo "usage: sh tools/build-wgpu.sh <cargo home> <libclang folder>" >&2
    exit 2
fi

root=$(cd "$(dirname "$0")/.." && pwd)
source="$root/3rdparty/wgpu-native-src"
output="$root/3rdparty/wgpu-native-29.0.1.1/lib"
target="x86_64-pc-windows-gnu"

# where cargo works, which Rust, where libclang is
export CARGO_HOME="$1"
export CARGO_TARGET_DIR="$1/target-qjsfx"
export RUSTUP_TOOLCHAIN=stable
export LIBCLANG_PATH="$2"

# the release profile: small, one piece, no unwinding, no symbols
export CARGO_PROFILE_RELEASE_LTO=fat
export CARGO_PROFILE_RELEASE_CODEGEN_UNITS=1
export CARGO_PROFILE_RELEASE_PANIC=abort
export CARGO_PROFILE_RELEASE_OPT_LEVEL=z
export CARGO_PROFILE_RELEASE_STRIP=symbols

# the build: the versions of Cargo.lock, the features qjsfx needs
cd "$source" || exit 1
cargo build --release --locked --target "$target" --no-default-features --features wgsl,vulkan,dx12 || exit 1

# the three files, in place of the previous ones
built="$CARGO_TARGET_DIR/$target/release"
cp "$built/libwgpu_native.a" "$built/libwgpu_native.dll.a" "$built/wgpu_native.dll" "$output/" || exit 1
ls -l "$output"
