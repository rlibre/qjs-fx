/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The plugin opencv, version 1.0 (doc/guide/opencv.md, doc/design/opencv.md):
// the module "plugin/opencv", OpenCV 4 (core, imgproc) with the API of cv2,
// its functions and constants generated from OpenCV's headers, and NDArray
// of qjsfx/ndarray exported again.
#include "opencv_functions.h"
#include "qjsfx_plugin.h"

/**
 * The module "plugin/opencv": the generated functions and constants, and
 * cv.NDArray (the constructor of qjsfx/ndarray, for a program that imports
 * only OpenCV).
 */
JS_MODULE(opencv, module) {
    registerOpenCvFunctions(module);

    JSContext *ctx = module.context();
    module.constant("NDArray", js::Value(ctx, qjsfxGetHost()->ndarrayConstructor(ctx)));
}

namespace {

// Its module, and what the plugin is.
const QjsfxModule MODULES[] = {
    { "plugin/opencv", &jsNewModule_opencv },
};

const QjsfxPlugin PLUGIN = QJSFX_PLUGIN_DESCRIPTION("opencv", "1.0", MODULES, nullptr);

} // namespace

QJSFX_PLUGIN(PLUGIN)
