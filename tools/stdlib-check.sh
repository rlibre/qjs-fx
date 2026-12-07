#!/bin/sh
#          _          __
#  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
# / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
# \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
#    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)

# Makes <bin folder>/stdlib.qjslib again with the tool of that folder when it
# is missing or older than a file of the standard library's folder (called
# by the project qjsfx-stdlib of premake5.lua).
#
#   sh tools/stdlib-check.sh <lib/stdlib folder> <bin folder>

library="$1"
bin="$2"
output="$bin/stdlib.qjslib"

# a file of the library newer than the output (or no output): made again
changed=""
if [ -f "$output" ]; then
    changed=$(find "$library" -type f -newer "$output" | head -n 1)
fi

if [ ! -f "$output" ] || [ -n "$changed" ]; then
    "$bin/qjsfx" mklib "$library" --output "$output"
fi
