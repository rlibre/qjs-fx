/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The plugin of the tests "test-badabi": it says it was built for another
// version of the plugin interface, which the engine must refuse before
// anything of it runs (tests/plugins/badabi).
#include "qjsfx_plugin.h"

namespace {

/**
 * Its module: never created, the engine refuses the plugin first.
 */
JSModuleDef *newModule(JSContext *ctx, const char *moduleName) {
    return JS_NewCModule(ctx, moduleName, nullptr);
}

// Its module, and what the plugin says it is: the next version of the
// interface.
const QjsfxModule MODULES[] = {
    { "plugin/test-badabi", &newModule },
};

const QjsfxPlugin PLUGIN = {
    QJSFX_PLUGIN_ABI + 1,
    QJSFX_LAYOUT,
    "test-badabi",
    "1.0",
    MODULES,
    1,
    nullptr,
};

} // namespace

QJSFX_PLUGIN(PLUGIN)
