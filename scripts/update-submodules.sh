#!/bin/sh
#          _          __
#  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
# / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
# \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
#    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)

# Gets the sources of the submodules (SDL3, OpenCV: see .gitmodules) at the
# commit the repository records, without their history. Run it once after
# cloning, and again after a pull that moves a submodule; then build SDL3
# and OpenCV as doc/guide/getting-started.md says.
#
#   sh scripts/update-submodules.sh

set -e

# from the root of the repository, wherever the script is called from
root=$(git -C "$(dirname "$0")" rev-parse --show-toplevel)
cd "$root"

# each submodule at its recorded commit, one commit deep
git submodule update --init --depth 1

# what each one is now
git submodule status
