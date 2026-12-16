/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Written by tools/opencv/generate.js from OpenCV's headers: do not edit.
// The functions of plugin/opencv (cv2's API), each trying the variants of
// its OpenCV function, the classes of the objects of OpenCV it gives, and
// its constants (opencv_convert.h).
#include "opencv_functions.h"
#include "opencv_convert.h"

using namespace cv;

// ### The classes ##############################################################

namespace jscv {

// cv.CLAHE (JS class CLAHE): an object of OpenCV, held by its Ptr;
// made by a function of cv (new gives an empty one).
class CLAHE {
    JS_CLASS(CLAHE);

public:
    cv::Ptr<cv::CLAHE> object;  // empty once disposed

    /**
     * CLAHE.clear(...): see the typings.
     */
    JS_EXPORT(clear) js::Value clear(js::Args args);

    /**
     * CLAHE.write(...): see the typings.
     */
    JS_EXPORT(write) js::Value write(js::Args args);

    /**
     * CLAHE.read(...): see the typings.
     */
    JS_EXPORT(read) js::Value read(js::Args args);

    /**
     * CLAHE.empty(...): see the typings.
     */
    JS_EXPORT(empty) js::Value empty(js::Args args);

    /**
     * CLAHE.getDefaultName(...): see the typings.
     */
    JS_EXPORT(getDefaultName) js::Value getDefaultName(js::Args args);

    /**
     * CLAHE.apply(...): see the typings.
     */
    JS_EXPORT(apply) js::Value apply(js::Args args);

    /**
     * CLAHE.setClipLimit(...): see the typings.
     */
    JS_EXPORT(setClipLimit) js::Value setClipLimit(js::Args args);

    /**
     * CLAHE.getClipLimit(...): see the typings.
     */
    JS_EXPORT(getClipLimit) js::Value getClipLimit(js::Args args);

    /**
     * CLAHE.setTilesGridSize(...): see the typings.
     */
    JS_EXPORT(setTilesGridSize) js::Value setTilesGridSize(js::Args args);

    /**
     * CLAHE.getTilesGridSize(...): see the typings.
     */
    JS_EXPORT(getTilesGridSize) js::Value getTilesGridSize(js::Args args);

    /**
     * CLAHE.setBitShift(...): see the typings.
     */
    JS_EXPORT(setBitShift) js::Value setBitShift(js::Args args);

    /**
     * CLAHE.getBitShift(...): see the typings.
     */
    JS_EXPORT(getBitShift) js::Value getBitShift(js::Args args);

    /**
     * CLAHE.collectGarbage(...): see the typings.
     */
    JS_EXPORT(collectGarbage) js::Value collectGarbage(js::Args args);

    /**
     * dispose(): lets go of the object of OpenCV now.
     */
    JS_EXPORT(dispose) void dispose();
};

// cv.LineSegmentDetector (JS class LineSegmentDetector): an object of OpenCV, held by its Ptr;
// made by a function of cv (new gives an empty one).
class LineSegmentDetector {
    JS_CLASS(LineSegmentDetector);

public:
    cv::Ptr<cv::LineSegmentDetector> object;  // empty once disposed

    /**
     * LineSegmentDetector.clear(...): see the typings.
     */
    JS_EXPORT(clear) js::Value clear(js::Args args);

    /**
     * LineSegmentDetector.write(...): see the typings.
     */
    JS_EXPORT(write) js::Value write(js::Args args);

    /**
     * LineSegmentDetector.read(...): see the typings.
     */
    JS_EXPORT(read) js::Value read(js::Args args);

    /**
     * LineSegmentDetector.empty(...): see the typings.
     */
    JS_EXPORT(empty) js::Value empty(js::Args args);

    /**
     * LineSegmentDetector.getDefaultName(...): see the typings.
     */
    JS_EXPORT(getDefaultName) js::Value getDefaultName(js::Args args);

    /**
     * LineSegmentDetector.detect(...): see the typings.
     */
    JS_EXPORT(detect) js::Value detect(js::Args args);

    /**
     * LineSegmentDetector.drawSegments(...): see the typings.
     */
    JS_EXPORT(drawSegments) js::Value drawSegments(js::Args args);

    /**
     * LineSegmentDetector.compareSegments(...): see the typings.
     */
    JS_EXPORT(compareSegments) js::Value compareSegments(js::Args args);

    /**
     * dispose(): lets go of the object of OpenCV now.
     */
    JS_EXPORT(dispose) void dispose();
};

// cv.GeneralizedHoughBallard (JS class GeneralizedHoughBallard): an object of OpenCV, held by its Ptr;
// made by a function of cv (new gives an empty one).
class GeneralizedHoughBallard {
    JS_CLASS(GeneralizedHoughBallard);

public:
    cv::Ptr<cv::GeneralizedHoughBallard> object;  // empty once disposed

    /**
     * GeneralizedHoughBallard.clear(...): see the typings.
     */
    JS_EXPORT(clear) js::Value clear(js::Args args);

    /**
     * GeneralizedHoughBallard.write(...): see the typings.
     */
    JS_EXPORT(write) js::Value write(js::Args args);

    /**
     * GeneralizedHoughBallard.read(...): see the typings.
     */
    JS_EXPORT(read) js::Value read(js::Args args);

    /**
     * GeneralizedHoughBallard.empty(...): see the typings.
     */
    JS_EXPORT(empty) js::Value empty(js::Args args);

    /**
     * GeneralizedHoughBallard.getDefaultName(...): see the typings.
     */
    JS_EXPORT(getDefaultName) js::Value getDefaultName(js::Args args);

    /**
     * GeneralizedHoughBallard.setTemplate(...): see the typings.
     */
    JS_EXPORT(setTemplate) js::Value setTemplate(js::Args args);

    /**
     * GeneralizedHoughBallard.detect(...): see the typings.
     */
    JS_EXPORT(detect) js::Value detect(js::Args args);

    /**
     * GeneralizedHoughBallard.setCannyLowThresh(...): see the typings.
     */
    JS_EXPORT(setCannyLowThresh) js::Value setCannyLowThresh(js::Args args);

    /**
     * GeneralizedHoughBallard.getCannyLowThresh(...): see the typings.
     */
    JS_EXPORT(getCannyLowThresh) js::Value getCannyLowThresh(js::Args args);

    /**
     * GeneralizedHoughBallard.setCannyHighThresh(...): see the typings.
     */
    JS_EXPORT(setCannyHighThresh) js::Value setCannyHighThresh(js::Args args);

    /**
     * GeneralizedHoughBallard.getCannyHighThresh(...): see the typings.
     */
    JS_EXPORT(getCannyHighThresh) js::Value getCannyHighThresh(js::Args args);

    /**
     * GeneralizedHoughBallard.setMinDist(...): see the typings.
     */
    JS_EXPORT(setMinDist) js::Value setMinDist(js::Args args);

    /**
     * GeneralizedHoughBallard.getMinDist(...): see the typings.
     */
    JS_EXPORT(getMinDist) js::Value getMinDist(js::Args args);

    /**
     * GeneralizedHoughBallard.setDp(...): see the typings.
     */
    JS_EXPORT(setDp) js::Value setDp(js::Args args);

    /**
     * GeneralizedHoughBallard.getDp(...): see the typings.
     */
    JS_EXPORT(getDp) js::Value getDp(js::Args args);

    /**
     * GeneralizedHoughBallard.setMaxBufferSize(...): see the typings.
     */
    JS_EXPORT(setMaxBufferSize) js::Value setMaxBufferSize(js::Args args);

    /**
     * GeneralizedHoughBallard.getMaxBufferSize(...): see the typings.
     */
    JS_EXPORT(getMaxBufferSize) js::Value getMaxBufferSize(js::Args args);

    /**
     * GeneralizedHoughBallard.setLevels(...): see the typings.
     */
    JS_EXPORT(setLevels) js::Value setLevels(js::Args args);

    /**
     * GeneralizedHoughBallard.getLevels(...): see the typings.
     */
    JS_EXPORT(getLevels) js::Value getLevels(js::Args args);

    /**
     * GeneralizedHoughBallard.setVotesThreshold(...): see the typings.
     */
    JS_EXPORT(setVotesThreshold) js::Value setVotesThreshold(js::Args args);

    /**
     * GeneralizedHoughBallard.getVotesThreshold(...): see the typings.
     */
    JS_EXPORT(getVotesThreshold) js::Value getVotesThreshold(js::Args args);

    /**
     * dispose(): lets go of the object of OpenCV now.
     */
    JS_EXPORT(dispose) void dispose();
};

// cv.GeneralizedHoughGuil (JS class GeneralizedHoughGuil): an object of OpenCV, held by its Ptr;
// made by a function of cv (new gives an empty one).
class GeneralizedHoughGuil {
    JS_CLASS(GeneralizedHoughGuil);

public:
    cv::Ptr<cv::GeneralizedHoughGuil> object;  // empty once disposed

    /**
     * GeneralizedHoughGuil.clear(...): see the typings.
     */
    JS_EXPORT(clear) js::Value clear(js::Args args);

    /**
     * GeneralizedHoughGuil.write(...): see the typings.
     */
    JS_EXPORT(write) js::Value write(js::Args args);

    /**
     * GeneralizedHoughGuil.read(...): see the typings.
     */
    JS_EXPORT(read) js::Value read(js::Args args);

    /**
     * GeneralizedHoughGuil.empty(...): see the typings.
     */
    JS_EXPORT(empty) js::Value empty(js::Args args);

    /**
     * GeneralizedHoughGuil.getDefaultName(...): see the typings.
     */
    JS_EXPORT(getDefaultName) js::Value getDefaultName(js::Args args);

    /**
     * GeneralizedHoughGuil.setTemplate(...): see the typings.
     */
    JS_EXPORT(setTemplate) js::Value setTemplate(js::Args args);

    /**
     * GeneralizedHoughGuil.detect(...): see the typings.
     */
    JS_EXPORT(detect) js::Value detect(js::Args args);

    /**
     * GeneralizedHoughGuil.setCannyLowThresh(...): see the typings.
     */
    JS_EXPORT(setCannyLowThresh) js::Value setCannyLowThresh(js::Args args);

    /**
     * GeneralizedHoughGuil.getCannyLowThresh(...): see the typings.
     */
    JS_EXPORT(getCannyLowThresh) js::Value getCannyLowThresh(js::Args args);

    /**
     * GeneralizedHoughGuil.setCannyHighThresh(...): see the typings.
     */
    JS_EXPORT(setCannyHighThresh) js::Value setCannyHighThresh(js::Args args);

    /**
     * GeneralizedHoughGuil.getCannyHighThresh(...): see the typings.
     */
    JS_EXPORT(getCannyHighThresh) js::Value getCannyHighThresh(js::Args args);

    /**
     * GeneralizedHoughGuil.setMinDist(...): see the typings.
     */
    JS_EXPORT(setMinDist) js::Value setMinDist(js::Args args);

    /**
     * GeneralizedHoughGuil.getMinDist(...): see the typings.
     */
    JS_EXPORT(getMinDist) js::Value getMinDist(js::Args args);

    /**
     * GeneralizedHoughGuil.setDp(...): see the typings.
     */
    JS_EXPORT(setDp) js::Value setDp(js::Args args);

    /**
     * GeneralizedHoughGuil.getDp(...): see the typings.
     */
    JS_EXPORT(getDp) js::Value getDp(js::Args args);

    /**
     * GeneralizedHoughGuil.setMaxBufferSize(...): see the typings.
     */
    JS_EXPORT(setMaxBufferSize) js::Value setMaxBufferSize(js::Args args);

    /**
     * GeneralizedHoughGuil.getMaxBufferSize(...): see the typings.
     */
    JS_EXPORT(getMaxBufferSize) js::Value getMaxBufferSize(js::Args args);

    /**
     * GeneralizedHoughGuil.setXi(...): see the typings.
     */
    JS_EXPORT(setXi) js::Value setXi(js::Args args);

    /**
     * GeneralizedHoughGuil.getXi(...): see the typings.
     */
    JS_EXPORT(getXi) js::Value getXi(js::Args args);

    /**
     * GeneralizedHoughGuil.setLevels(...): see the typings.
     */
    JS_EXPORT(setLevels) js::Value setLevels(js::Args args);

    /**
     * GeneralizedHoughGuil.getLevels(...): see the typings.
     */
    JS_EXPORT(getLevels) js::Value getLevels(js::Args args);

    /**
     * GeneralizedHoughGuil.setAngleEpsilon(...): see the typings.
     */
    JS_EXPORT(setAngleEpsilon) js::Value setAngleEpsilon(js::Args args);

    /**
     * GeneralizedHoughGuil.getAngleEpsilon(...): see the typings.
     */
    JS_EXPORT(getAngleEpsilon) js::Value getAngleEpsilon(js::Args args);

    /**
     * GeneralizedHoughGuil.setMinAngle(...): see the typings.
     */
    JS_EXPORT(setMinAngle) js::Value setMinAngle(js::Args args);

    /**
     * GeneralizedHoughGuil.getMinAngle(...): see the typings.
     */
    JS_EXPORT(getMinAngle) js::Value getMinAngle(js::Args args);

    /**
     * GeneralizedHoughGuil.setMaxAngle(...): see the typings.
     */
    JS_EXPORT(setMaxAngle) js::Value setMaxAngle(js::Args args);

    /**
     * GeneralizedHoughGuil.getMaxAngle(...): see the typings.
     */
    JS_EXPORT(getMaxAngle) js::Value getMaxAngle(js::Args args);

    /**
     * GeneralizedHoughGuil.setAngleStep(...): see the typings.
     */
    JS_EXPORT(setAngleStep) js::Value setAngleStep(js::Args args);

    /**
     * GeneralizedHoughGuil.getAngleStep(...): see the typings.
     */
    JS_EXPORT(getAngleStep) js::Value getAngleStep(js::Args args);

    /**
     * GeneralizedHoughGuil.setAngleThresh(...): see the typings.
     */
    JS_EXPORT(setAngleThresh) js::Value setAngleThresh(js::Args args);

    /**
     * GeneralizedHoughGuil.getAngleThresh(...): see the typings.
     */
    JS_EXPORT(getAngleThresh) js::Value getAngleThresh(js::Args args);

    /**
     * GeneralizedHoughGuil.setMinScale(...): see the typings.
     */
    JS_EXPORT(setMinScale) js::Value setMinScale(js::Args args);

    /**
     * GeneralizedHoughGuil.getMinScale(...): see the typings.
     */
    JS_EXPORT(getMinScale) js::Value getMinScale(js::Args args);

    /**
     * GeneralizedHoughGuil.setMaxScale(...): see the typings.
     */
    JS_EXPORT(setMaxScale) js::Value setMaxScale(js::Args args);

    /**
     * GeneralizedHoughGuil.getMaxScale(...): see the typings.
     */
    JS_EXPORT(getMaxScale) js::Value getMaxScale(js::Args args);

    /**
     * GeneralizedHoughGuil.setScaleStep(...): see the typings.
     */
    JS_EXPORT(setScaleStep) js::Value setScaleStep(js::Args args);

    /**
     * GeneralizedHoughGuil.getScaleStep(...): see the typings.
     */
    JS_EXPORT(getScaleStep) js::Value getScaleStep(js::Args args);

    /**
     * GeneralizedHoughGuil.setScaleThresh(...): see the typings.
     */
    JS_EXPORT(setScaleThresh) js::Value setScaleThresh(js::Args args);

    /**
     * GeneralizedHoughGuil.getScaleThresh(...): see the typings.
     */
    JS_EXPORT(getScaleThresh) js::Value getScaleThresh(js::Args args);

    /**
     * GeneralizedHoughGuil.setPosThresh(...): see the typings.
     */
    JS_EXPORT(setPosThresh) js::Value setPosThresh(js::Args args);

    /**
     * GeneralizedHoughGuil.getPosThresh(...): see the typings.
     */
    JS_EXPORT(getPosThresh) js::Value getPosThresh(js::Args args);

    /**
     * dispose(): lets go of the object of OpenCV now.
     */
    JS_EXPORT(dispose) void dispose();
};

// cv.FileStorage (JS class FileStorage): an object of OpenCV, held by its Ptr;
// made by new (its constructors) or by OpenCV.
class FileStorage {
    JS_CLASS(FileStorage);

public:
    cv::Ptr<cv::FileStorage> object;  // empty once disposed

    /**
     * new cv.FileStorage(...): its constructors, see the typings.
     */
    js::Value init(js::Args args);

    /**
     * FileStorage.isOpened(...): see the typings.
     */
    JS_EXPORT(isOpened) js::Value isOpened(js::Args args);

    /**
     * FileStorage.release(...): see the typings.
     */
    JS_EXPORT(release) js::Value release(js::Args args);

    /**
     * FileStorage.releaseAndGetString(...): see the typings.
     */
    JS_EXPORT(releaseAndGetString) js::Value releaseAndGetString(js::Args args);

    /**
     * FileStorage.getFirstTopLevelNode(...): see the typings.
     */
    JS_EXPORT(getFirstTopLevelNode) js::Value getFirstTopLevelNode(js::Args args);

    /**
     * FileStorage.root(...): see the typings.
     */
    JS_EXPORT(root) js::Value root(js::Args args);

    /**
     * FileStorage.getNode(...): see the typings.
     */
    JS_EXPORT(getNode) js::Value getNode(js::Args args);

    /**
     * FileStorage.write(...): see the typings.
     */
    JS_EXPORT(write) js::Value write(js::Args args);

    /**
     * FileStorage.writeComment(...): see the typings.
     */
    JS_EXPORT(writeComment) js::Value writeComment(js::Args args);

    /**
     * FileStorage.startWriteStruct(...): see the typings.
     */
    JS_EXPORT(startWriteStruct) js::Value startWriteStruct(js::Args args);

    /**
     * FileStorage.endWriteStruct(...): see the typings.
     */
    JS_EXPORT(endWriteStruct) js::Value endWriteStruct(js::Args args);

    /**
     * FileStorage.getFormat(...): see the typings.
     */
    JS_EXPORT(getFormat) js::Value getFormat(js::Args args);

    /**
     * dispose(): lets go of the object of OpenCV now.
     */
    JS_EXPORT(dispose) void dispose();
};

// cv.FileNode (JS class FileNode): an object of OpenCV, held by its Ptr;
// made by new (its constructors) or by OpenCV.
class FileNode {
    JS_CLASS(FileNode);

public:
    cv::Ptr<cv::FileNode> object;  // empty once disposed
    cv::Ptr<cv::FileStorage> source;  // the FileStorage it points into, kept alive

    /**
     * new cv.FileNode(...): its constructors, see the typings.
     */
    js::Value init(js::Args args);

    /**
     * FileNode.getNode(...): see the typings.
     */
    JS_EXPORT(getNode) js::Value getNode(js::Args args);

    /**
     * FileNode.at(...): see the typings.
     */
    JS_EXPORT(at) js::Value at(js::Args args);

    /**
     * FileNode.keys(...): see the typings.
     */
    JS_EXPORT(keys) js::Value keys(js::Args args);

    /**
     * FileNode.type(...): see the typings.
     */
    JS_EXPORT(type) js::Value type(js::Args args);

    /**
     * FileNode.empty(...): see the typings.
     */
    JS_EXPORT(empty) js::Value empty(js::Args args);

    /**
     * FileNode.isNone(...): see the typings.
     */
    JS_EXPORT(isNone) js::Value isNone(js::Args args);

    /**
     * FileNode.isSeq(...): see the typings.
     */
    JS_EXPORT(isSeq) js::Value isSeq(js::Args args);

    /**
     * FileNode.isMap(...): see the typings.
     */
    JS_EXPORT(isMap) js::Value isMap(js::Args args);

    /**
     * FileNode.isInt(...): see the typings.
     */
    JS_EXPORT(isInt) js::Value isInt(js::Args args);

    /**
     * FileNode.isReal(...): see the typings.
     */
    JS_EXPORT(isReal) js::Value isReal(js::Args args);

    /**
     * FileNode.isString(...): see the typings.
     */
    JS_EXPORT(isString) js::Value isString(js::Args args);

    /**
     * FileNode.isNamed(...): see the typings.
     */
    JS_EXPORT(isNamed) js::Value isNamed(js::Args args);

    /**
     * FileNode.name(...): see the typings.
     */
    JS_EXPORT(name) js::Value name(js::Args args);

    /**
     * FileNode.size(...): see the typings.
     */
    JS_EXPORT(size) js::Value size(js::Args args);

    /**
     * FileNode.rawSize(...): see the typings.
     */
    JS_EXPORT(rawSize) js::Value rawSize(js::Args args);

    /**
     * FileNode.real(...): see the typings.
     */
    JS_EXPORT(real) js::Value real(js::Args args);

    /**
     * FileNode.string(...): see the typings.
     */
    JS_EXPORT(string) js::Value string(js::Args args);

    /**
     * FileNode.mat(...): see the typings.
     */
    JS_EXPORT(mat) js::Value mat(js::Args args);

    /**
     * dispose(): lets go of the object of OpenCV now.
     */
    JS_EXPORT(dispose) void dispose();
};

// cv.CascadeClassifier (JS class CascadeClassifier): an object of OpenCV, held by its Ptr;
// made by new (its constructors) or by OpenCV.
class CascadeClassifier {
    JS_CLASS(CascadeClassifier);

public:
    cv::Ptr<cv::CascadeClassifier> object;  // empty once disposed

    /**
     * new cv.CascadeClassifier(...): its constructors, see the typings.
     */
    js::Value init(js::Args args);

    /**
     * CascadeClassifier.empty(...): see the typings.
     */
    JS_EXPORT(empty) js::Value empty(js::Args args);

    /**
     * CascadeClassifier.read(...): see the typings.
     */
    JS_EXPORT(read) js::Value read(js::Args args);

    /**
     * CascadeClassifier.detectMultiScale(...): see the typings.
     */
    JS_EXPORT(detectMultiScale) js::Value detectMultiScale(js::Args args);

    /**
     * CascadeClassifier.detectMultiScale2(...): see the typings.
     */
    JS_EXPORT(detectMultiScale2) js::Value detectMultiScale2(js::Args args);

    /**
     * CascadeClassifier.detectMultiScale3(...): see the typings.
     */
    JS_EXPORT(detectMultiScale3) js::Value detectMultiScale3(js::Args args);

    /**
     * CascadeClassifier.isOldFormatCascade(...): see the typings.
     */
    JS_EXPORT(isOldFormatCascade) js::Value isOldFormatCascade(js::Args args);

    /**
     * CascadeClassifier.getOriginalWindowSize(...): see the typings.
     */
    JS_EXPORT(getOriginalWindowSize) js::Value getOriginalWindowSize(js::Args args);

    /**
     * CascadeClassifier.getFeatureType(...): see the typings.
     */
    JS_EXPORT(getFeatureType) js::Value getFeatureType(js::Args args);

    /**
     * dispose(): lets go of the object of OpenCV now.
     */
    JS_EXPORT(dispose) void dispose();
};

} // namespace jscv

// ### The functions and methods ################################################

namespace {

/**
 * The JS object of class Wrapper of the object of OpenCV 'object' (null for
 * an empty one); JS_EXCEPTION on failure.
 */
template<class Wrapper, class Object>
JSValue wrapObject(cvjs::Call *call, const cv::Ptr<Object> &object) {
    if (object.empty()) {
        return JS_NULL;
    }

    js::Created<Wrapper> created = js::create<Wrapper>(call->context());
    if (created.object == nullptr) {
        return JS_EXCEPTION;
    }

    created.object->object = object;
    return created.value.dup();
}

/**
 * The view 'result' (a JS object of class View, when the call gave one)
 * keeps alive 'source', the object of OpenCV it points into.
 */
template<class View, class Source>
void keepSource(const js::Value &result, const cv::Ptr<Source> &source) {
    View *view = js::objectOf<View>(result.get());
    if (view != nullptr) {
        view->source = source;
    }
}

// borderInterpolate(p, len, borderType) -> retval
bool borderInterpolate_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 3
    if (!call->hasArguments(3, 3)) {
        return false;
    }

    int arg_p;
    if (!call->input(0, "p", &arg_p)) {
        return false;
    }

    int arg_len;
    if (!call->input(1, "len", &arg_len)) {
        return false;
    }

    int arg_borderType;
    if (!call->input(2, "borderType", &arg_borderType)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)cv::borderInterpolate(arg_p, arg_len, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.borderInterpolate: its variants in their order.
js::Value fn_borderInterpolate(js::Args args) {
    cvjs::Call call(args, "borderInterpolate");
    js::Value result;
    if (borderInterpolate_0(&call, &result)) {
        return result;
    }

    return call.refused("  borderInterpolate(p, len, borderType) -> retval");
}

// copyMakeBorder(src, top, bottom, left, right, borderType[, dst[, value]]) -> dst
bool copyMakeBorder_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 6 to 8
    if (!call->hasArguments(6, 8)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_top;
    if (!call->input(1, "top", &arg_top)) {
        return false;
    }

    int arg_bottom;
    if (!call->input(2, "bottom", &arg_bottom)) {
        return false;
    }

    int arg_left;
    if (!call->input(3, "left", &arg_left)) {
        return false;
    }

    int arg_right;
    if (!call->input(4, "right", &arg_right)) {
        return false;
    }

    int arg_borderType;
    if (!call->input(5, "borderType", &arg_borderType)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(6, "dst", &arg_dst)) {
        return false;
    }

    cv::Scalar arg_value = Scalar();
    if (!call->optional(7, "value", &arg_value)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::copyMakeBorder(arg_src, arg_dst, arg_top, arg_bottom, arg_left, arg_right, arg_borderType, arg_value);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 6) });
    return true;
}

// cv.copyMakeBorder: its variants in their order.
js::Value fn_copyMakeBorder(js::Args args) {
    cvjs::Call call(args, "copyMakeBorder");
    js::Value result;
    if (copyMakeBorder_0(&call, &result)) {
        return result;
    }

    return call.refused("  copyMakeBorder(src, top, bottom, left, right, borderType[, dst[, value]]) -> dst");
}

// add(src1, src2[, dst[, mask[, dtype]]]) -> dst
bool add_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 5
    if (!call->hasArguments(2, 5)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(3, "mask", &arg_mask)) {
        return false;
    }

    int arg_dtype = -1;
    if (!call->optional(4, "dtype", &arg_dtype)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::add(arg_src1, arg_src2, arg_dst, arg_mask, arg_dtype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.add: its variants in their order.
js::Value fn_add(js::Args args) {
    cvjs::Call call(args, "add");
    js::Value result;
    if (add_0(&call, &result)) {
        return result;
    }

    return call.refused("  add(src1, src2[, dst[, mask[, dtype]]]) -> dst");
}

// subtract(src1, src2[, dst[, mask[, dtype]]]) -> dst
bool subtract_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 5
    if (!call->hasArguments(2, 5)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(3, "mask", &arg_mask)) {
        return false;
    }

    int arg_dtype = -1;
    if (!call->optional(4, "dtype", &arg_dtype)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::subtract(arg_src1, arg_src2, arg_dst, arg_mask, arg_dtype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.subtract: its variants in their order.
js::Value fn_subtract(js::Args args) {
    cvjs::Call call(args, "subtract");
    js::Value result;
    if (subtract_0(&call, &result)) {
        return result;
    }

    return call.refused("  subtract(src1, src2[, dst[, mask[, dtype]]]) -> dst");
}

// multiply(src1, src2[, dst[, scale[, dtype]]]) -> dst
bool multiply_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 5
    if (!call->hasArguments(2, 5)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    double arg_scale = 1;
    if (!call->optional(3, "scale", &arg_scale)) {
        return false;
    }

    int arg_dtype = -1;
    if (!call->optional(4, "dtype", &arg_dtype)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::multiply(arg_src1, arg_src2, arg_dst, arg_scale, arg_dtype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.multiply: its variants in their order.
js::Value fn_multiply(js::Args args) {
    cvjs::Call call(args, "multiply");
    js::Value result;
    if (multiply_0(&call, &result)) {
        return result;
    }

    return call.refused("  multiply(src1, src2[, dst[, scale[, dtype]]]) -> dst");
}

// divide(src1, src2[, dst[, scale[, dtype]]]) -> dst
bool divide_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 5
    if (!call->hasArguments(2, 5)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    double arg_scale = 1;
    if (!call->optional(3, "scale", &arg_scale)) {
        return false;
    }

    int arg_dtype = -1;
    if (!call->optional(4, "dtype", &arg_dtype)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::divide(arg_src1, arg_src2, arg_dst, arg_scale, arg_dtype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// divide(scale, src2[, dst[, dtype]]) -> dst
bool divide_1(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 4
    if (!call->hasArguments(2, 4)) {
        return false;
    }

    double arg_scale;
    if (!call->input(0, "scale", &arg_scale)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    int arg_dtype = -1;
    if (!call->optional(3, "dtype", &arg_dtype)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::divide(arg_scale, arg_src2, arg_dst, arg_dtype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.divide: its variants in their order.
js::Value fn_divide(js::Args args) {
    cvjs::Call call(args, "divide");
    js::Value result;
    if (divide_0(&call, &result)) {
        return result;
    }

    if (divide_1(&call, &result)) {
        return result;
    }

    return call.refused("  divide(src1, src2[, dst[, scale[, dtype]]]) -> dst\n  divide(scale, src2[, dst[, dtype]]) -> dst");
}

// scaleAdd(src1, alpha, src2[, dst]) -> dst
bool scaleAdd_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 4
    if (!call->hasArguments(3, 4)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    double arg_alpha;
    if (!call->input(1, "alpha", &arg_alpha)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(2, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::scaleAdd(arg_src1, arg_alpha, arg_src2, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.scaleAdd: its variants in their order.
js::Value fn_scaleAdd(js::Args args) {
    cvjs::Call call(args, "scaleAdd");
    js::Value result;
    if (scaleAdd_0(&call, &result)) {
        return result;
    }

    return call.refused("  scaleAdd(src1, alpha, src2[, dst]) -> dst");
}

// addWeighted(src1, alpha, src2, beta, gamma[, dst[, dtype]]) -> dst
bool addWeighted_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 5 to 7
    if (!call->hasArguments(5, 7)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    double arg_alpha;
    if (!call->input(1, "alpha", &arg_alpha)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(2, "src2", &arg_src2)) {
        return false;
    }

    double arg_beta;
    if (!call->input(3, "beta", &arg_beta)) {
        return false;
    }

    double arg_gamma;
    if (!call->input(4, "gamma", &arg_gamma)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(5, "dst", &arg_dst)) {
        return false;
    }

    int arg_dtype = -1;
    if (!call->optional(6, "dtype", &arg_dtype)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::addWeighted(arg_src1, arg_alpha, arg_src2, arg_beta, arg_gamma, arg_dst, arg_dtype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 5) });
    return true;
}

// cv.addWeighted: its variants in their order.
js::Value fn_addWeighted(js::Args args) {
    cvjs::Call call(args, "addWeighted");
    js::Value result;
    if (addWeighted_0(&call, &result)) {
        return result;
    }

    return call.refused("  addWeighted(src1, alpha, src2, beta, gamma[, dst[, dtype]]) -> dst");
}

// convertScaleAbs(src[, dst[, alpha[, beta]]]) -> dst
bool convertScaleAbs_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 4
    if (!call->hasArguments(1, 4)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    double arg_alpha = 1;
    if (!call->optional(2, "alpha", &arg_alpha)) {
        return false;
    }

    double arg_beta = 0;
    if (!call->optional(3, "beta", &arg_beta)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::convertScaleAbs(arg_src, arg_dst, arg_alpha, arg_beta);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.convertScaleAbs: its variants in their order.
js::Value fn_convertScaleAbs(js::Args args) {
    cvjs::Call call(args, "convertScaleAbs");
    js::Value result;
    if (convertScaleAbs_0(&call, &result)) {
        return result;
    }

    return call.refused("  convertScaleAbs(src[, dst[, alpha[, beta]]]) -> dst");
}

// convertFp16(src[, dst]) -> dst
bool convertFp16_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::convertFp16(arg_src, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.convertFp16: its variants in their order.
js::Value fn_convertFp16(js::Args args) {
    cvjs::Call call(args, "convertFp16");
    js::Value result;
    if (convertFp16_0(&call, &result)) {
        return result;
    }

    return call.refused("  convertFp16(src[, dst]) -> dst");
}

// LUT(src, lut[, dst]) -> dst
bool LUT_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_lut;
    if (!call->input(1, "lut", &arg_lut)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::LUT(arg_src, arg_lut, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.LUT: its variants in their order.
js::Value fn_LUT(js::Args args) {
    cvjs::Call call(args, "LUT");
    js::Value result;
    if (LUT_0(&call, &result)) {
        return result;
    }

    return call.refused("  LUT(src, lut[, dst]) -> dst");
}

// sumElems(src) -> retval
bool sumElems_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Scalar retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Scalar)cv::sum(arg_src);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.sumElems: its variants in their order.
js::Value fn_sumElems(js::Args args) {
    cvjs::Call call(args, "sumElems");
    js::Value result;
    if (sumElems_0(&call, &result)) {
        return result;
    }

    return call.refused("  sumElems(src) -> retval");
}

// hasNonZero(src) -> retval
bool hasNonZero_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)cv::hasNonZero(arg_src);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.hasNonZero: its variants in their order.
js::Value fn_hasNonZero(js::Args args) {
    cvjs::Call call(args, "hasNonZero");
    js::Value result;
    if (hasNonZero_0(&call, &result)) {
        return result;
    }

    return call.refused("  hasNonZero(src) -> retval");
}

// countNonZero(src) -> retval
bool countNonZero_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)cv::countNonZero(arg_src);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.countNonZero: its variants in their order.
js::Value fn_countNonZero(js::Args args) {
    cvjs::Call call(args, "countNonZero");
    js::Value result;
    if (countNonZero_0(&call, &result)) {
        return result;
    }

    return call.refused("  countNonZero(src) -> retval");
}

// findNonZero(src[, idx]) -> idx
bool findNonZero_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_idx;
    if (!call->output(1, "idx", &arg_idx)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::findNonZero(arg_src, arg_idx);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_idx, 1) });
    return true;
}

// cv.findNonZero: its variants in their order.
js::Value fn_findNonZero(js::Args args) {
    cvjs::Call call(args, "findNonZero");
    js::Value result;
    if (findNonZero_0(&call, &result)) {
        return result;
    }

    return call.refused("  findNonZero(src[, idx]) -> idx");
}

// mean(src[, mask]) -> retval
bool mean_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(1, "mask", &arg_mask)) {
        return false;
    }

    cv::Scalar retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Scalar)cv::mean(arg_src, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.mean: its variants in their order.
js::Value fn_mean(js::Args args) {
    cvjs::Call call(args, "mean");
    js::Value result;
    if (mean_0(&call, &result)) {
        return result;
    }

    return call.refused("  mean(src[, mask]) -> retval");
}

// meanStdDev(src[, mean[, stddev[, mask]]]) -> mean, stddev
bool meanStdDev_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 4
    if (!call->hasArguments(1, 4)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_mean;
    if (!call->output(1, "mean", &arg_mean)) {
        return false;
    }

    cv::Mat arg_stddev;
    if (!call->output(2, "stddev", &arg_stddev)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(3, "mask", &arg_mask)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::meanStdDev(arg_src, arg_mean, arg_stddev, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_mean, 1), call->value(arg_stddev, 2) });
    return true;
}

// cv.meanStdDev: its variants in their order.
js::Value fn_meanStdDev(js::Args args) {
    cvjs::Call call(args, "meanStdDev");
    js::Value result;
    if (meanStdDev_0(&call, &result)) {
        return result;
    }

    return call.refused("  meanStdDev(src[, mean[, stddev[, mask]]]) -> mean, stddev");
}

// norm(src1[, normType[, mask]]) -> retval
bool norm_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 3
    if (!call->hasArguments(1, 3)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    int arg_normType = NORM_L2;
    if (!call->optional(1, "normType", &arg_normType)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(2, "mask", &arg_mask)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::norm(arg_src1, arg_normType, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// norm(src1, src2[, normType[, mask]]) -> retval
bool norm_1(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 4
    if (!call->hasArguments(2, 4)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    int arg_normType = NORM_L2;
    if (!call->optional(2, "normType", &arg_normType)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(3, "mask", &arg_mask)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::norm(arg_src1, arg_src2, arg_normType, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.norm: its variants in their order.
js::Value fn_norm(js::Args args) {
    cvjs::Call call(args, "norm");
    js::Value result;
    if (norm_0(&call, &result)) {
        return result;
    }

    if (norm_1(&call, &result)) {
        return result;
    }

    return call.refused("  norm(src1[, normType[, mask]]) -> retval\n  norm(src1, src2[, normType[, mask]]) -> retval");
}

// PSNR(src1, src2[, R]) -> retval
bool PSNR_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    double arg_R = 255.;
    if (!call->optional(2, "R", &arg_R)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::PSNR(arg_src1, arg_src2, arg_R);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.PSNR: its variants in their order.
js::Value fn_PSNR(js::Args args) {
    cvjs::Call call(args, "PSNR");
    js::Value result;
    if (PSNR_0(&call, &result)) {
        return result;
    }

    return call.refused("  PSNR(src1, src2[, R]) -> retval");
}

// batchDistance(src1, src2, dtype[, dist[, nidx[, normType[, K[, mask[, update[, crosscheck]]]]]]]) -> dist, nidx
bool batchDistance_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 10
    if (!call->hasArguments(3, 10)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    int arg_dtype;
    if (!call->input(2, "dtype", &arg_dtype)) {
        return false;
    }

    cv::Mat arg_dist;
    if (!call->output(3, "dist", &arg_dist)) {
        return false;
    }

    cv::Mat arg_nidx;
    if (!call->output(4, "nidx", &arg_nidx)) {
        return false;
    }

    int arg_normType = NORM_L2;
    if (!call->optional(5, "normType", &arg_normType)) {
        return false;
    }

    int arg_K = 0;
    if (!call->optional(6, "K", &arg_K)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(7, "mask", &arg_mask)) {
        return false;
    }

    int arg_update = 0;
    if (!call->optional(8, "update", &arg_update)) {
        return false;
    }

    bool arg_crosscheck = false;
    if (!call->optional(9, "crosscheck", &arg_crosscheck)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::batchDistance(arg_src1, arg_src2, arg_dist, arg_dtype, arg_nidx, arg_normType, arg_K, arg_mask, arg_update, arg_crosscheck);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dist, 3), call->value(arg_nidx, 4) });
    return true;
}

// cv.batchDistance: its variants in their order.
js::Value fn_batchDistance(js::Args args) {
    cvjs::Call call(args, "batchDistance");
    js::Value result;
    if (batchDistance_0(&call, &result)) {
        return result;
    }

    return call.refused("  batchDistance(src1, src2, dtype[, dist[, nidx[, normType[, K[, mask[, update[, crosscheck]]]]]]]) -> dist, nidx");
}

// normalize(src, dst[, alpha[, beta[, norm_type[, dtype[, mask]]]]]) -> dst
bool normalize_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 7
    if (!call->hasArguments(2, 7)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->input(1, "dst", &arg_dst)) {
        return false;
    }

    double arg_alpha = 1;
    if (!call->optional(2, "alpha", &arg_alpha)) {
        return false;
    }

    double arg_beta = 0;
    if (!call->optional(3, "beta", &arg_beta)) {
        return false;
    }

    int arg_norm_type = NORM_L2;
    if (!call->optional(4, "norm_type", &arg_norm_type)) {
        return false;
    }

    int arg_dtype = -1;
    if (!call->optional(5, "dtype", &arg_dtype)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(6, "mask", &arg_mask)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::normalize(arg_src, arg_dst, arg_alpha, arg_beta, arg_norm_type, arg_dtype, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.normalize: its variants in their order.
js::Value fn_normalize(js::Args args) {
    cvjs::Call call(args, "normalize");
    js::Value result;
    if (normalize_0(&call, &result)) {
        return result;
    }

    return call.refused("  normalize(src, dst[, alpha[, beta[, norm_type[, dtype[, mask]]]]]) -> dst");
}

// minMaxLoc(src[, mask]) -> minVal, maxVal, minLoc, maxLoc
bool minMaxLoc_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(1, "mask", &arg_mask)) {
        return false;
    }

    double arg_minVal{};
    double arg_maxVal{};
    cv::Point arg_minLoc{};
    cv::Point arg_maxLoc{};
    // the call
    bool ran = call->run([&]() {
        cv::minMaxLoc(arg_src, &arg_minVal, &arg_maxVal, &arg_minLoc, &arg_maxLoc, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_minVal), call->value(arg_maxVal), call->value(arg_minLoc), call->value(arg_maxLoc) });
    return true;
}

// cv.minMaxLoc: its variants in their order.
js::Value fn_minMaxLoc(js::Args args) {
    cvjs::Call call(args, "minMaxLoc");
    js::Value result;
    if (minMaxLoc_0(&call, &result)) {
        return result;
    }

    return call.refused("  minMaxLoc(src[, mask]) -> minVal, maxVal, minLoc, maxLoc");
}

// reduceArgMin(src, axis[, dst[, lastIndex]]) -> dst
bool reduceArgMin_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 4
    if (!call->hasArguments(2, 4)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_axis;
    if (!call->input(1, "axis", &arg_axis)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    bool arg_lastIndex = false;
    if (!call->optional(3, "lastIndex", &arg_lastIndex)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::reduceArgMin(arg_src, arg_dst, arg_axis, arg_lastIndex);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.reduceArgMin: its variants in their order.
js::Value fn_reduceArgMin(js::Args args) {
    cvjs::Call call(args, "reduceArgMin");
    js::Value result;
    if (reduceArgMin_0(&call, &result)) {
        return result;
    }

    return call.refused("  reduceArgMin(src, axis[, dst[, lastIndex]]) -> dst");
}

// reduceArgMax(src, axis[, dst[, lastIndex]]) -> dst
bool reduceArgMax_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 4
    if (!call->hasArguments(2, 4)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_axis;
    if (!call->input(1, "axis", &arg_axis)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    bool arg_lastIndex = false;
    if (!call->optional(3, "lastIndex", &arg_lastIndex)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::reduceArgMax(arg_src, arg_dst, arg_axis, arg_lastIndex);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.reduceArgMax: its variants in their order.
js::Value fn_reduceArgMax(js::Args args) {
    cvjs::Call call(args, "reduceArgMax");
    js::Value result;
    if (reduceArgMax_0(&call, &result)) {
        return result;
    }

    return call.refused("  reduceArgMax(src, axis[, dst[, lastIndex]]) -> dst");
}

// reduce(src, dim, rtype[, dst[, dtype]]) -> dst
bool reduce_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 5
    if (!call->hasArguments(3, 5)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_dim;
    if (!call->input(1, "dim", &arg_dim)) {
        return false;
    }

    int arg_rtype;
    if (!call->input(2, "rtype", &arg_rtype)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    int arg_dtype = -1;
    if (!call->optional(4, "dtype", &arg_dtype)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::reduce(arg_src, arg_dst, arg_dim, arg_rtype, arg_dtype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.reduce: its variants in their order.
js::Value fn_reduce(js::Args args) {
    cvjs::Call call(args, "reduce");
    js::Value result;
    if (reduce_0(&call, &result)) {
        return result;
    }

    return call.refused("  reduce(src, dim, rtype[, dst[, dtype]]) -> dst");
}

// merge(mv[, dst]) -> dst
bool merge_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    std::vector<cv::Mat> arg_mv;
    if (!call->input(0, "mv", &arg_mv)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::merge(arg_mv, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.merge: its variants in their order.
js::Value fn_merge(js::Args args) {
    cvjs::Call call(args, "merge");
    js::Value result;
    if (merge_0(&call, &result)) {
        return result;
    }

    return call.refused("  merge(mv[, dst]) -> dst");
}

// split(m[, mv]) -> mv
bool split_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_m;
    if (!call->input(0, "m", &arg_m)) {
        return false;
    }

    std::vector<cv::Mat> arg_mv;
    // the call
    bool ran = call->run([&]() {
        cv::split(arg_m, arg_mv);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_mv) });
    return true;
}

// cv.split: its variants in their order.
js::Value fn_split(js::Args args) {
    cvjs::Call call(args, "split");
    js::Value result;
    if (split_0(&call, &result)) {
        return result;
    }

    return call.refused("  split(m[, mv]) -> mv");
}

// mixChannels(src, dst, fromTo) -> dst
bool mixChannels_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 3
    if (!call->hasArguments(3, 3)) {
        return false;
    }

    std::vector<cv::Mat> arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    std::vector<cv::Mat> arg_dst;
    if (!call->input(1, "dst", &arg_dst)) {
        return false;
    }

    std::vector<int> arg_fromTo;
    if (!call->input(2, "fromTo", &arg_fromTo)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::mixChannels(arg_src, arg_dst, arg_fromTo);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst) });
    return true;
}

// cv.mixChannels: its variants in their order.
js::Value fn_mixChannels(js::Args args) {
    cvjs::Call call(args, "mixChannels");
    js::Value result;
    if (mixChannels_0(&call, &result)) {
        return result;
    }

    return call.refused("  mixChannels(src, dst, fromTo) -> dst");
}

// extractChannel(src, coi[, dst]) -> dst
bool extractChannel_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_coi;
    if (!call->input(1, "coi", &arg_coi)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::extractChannel(arg_src, arg_dst, arg_coi);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.extractChannel: its variants in their order.
js::Value fn_extractChannel(js::Args args) {
    cvjs::Call call(args, "extractChannel");
    js::Value result;
    if (extractChannel_0(&call, &result)) {
        return result;
    }

    return call.refused("  extractChannel(src, coi[, dst]) -> dst");
}

// insertChannel(src, dst, coi) -> dst
bool insertChannel_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 3
    if (!call->hasArguments(3, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->input(1, "dst", &arg_dst)) {
        return false;
    }

    int arg_coi;
    if (!call->input(2, "coi", &arg_coi)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::insertChannel(arg_src, arg_dst, arg_coi);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.insertChannel: its variants in their order.
js::Value fn_insertChannel(js::Args args) {
    cvjs::Call call(args, "insertChannel");
    js::Value result;
    if (insertChannel_0(&call, &result)) {
        return result;
    }

    return call.refused("  insertChannel(src, dst, coi) -> dst");
}

// flip(src, flipCode[, dst]) -> dst
bool flip_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_flipCode;
    if (!call->input(1, "flipCode", &arg_flipCode)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::flip(arg_src, arg_dst, arg_flipCode);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.flip: its variants in their order.
js::Value fn_flip(js::Args args) {
    cvjs::Call call(args, "flip");
    js::Value result;
    if (flip_0(&call, &result)) {
        return result;
    }

    return call.refused("  flip(src, flipCode[, dst]) -> dst");
}

// flipND(src, axis[, dst]) -> dst
bool flipND_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_axis;
    if (!call->input(1, "axis", &arg_axis)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::flipND(arg_src, arg_dst, arg_axis);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.flipND: its variants in their order.
js::Value fn_flipND(js::Args args) {
    cvjs::Call call(args, "flipND");
    js::Value result;
    if (flipND_0(&call, &result)) {
        return result;
    }

    return call.refused("  flipND(src, axis[, dst]) -> dst");
}

// broadcast(src, shape[, dst]) -> dst
bool broadcast_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_shape;
    if (!call->input(1, "shape", &arg_shape)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::broadcast(arg_src, arg_shape, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.broadcast: its variants in their order.
js::Value fn_broadcast(js::Args args) {
    cvjs::Call call(args, "broadcast");
    js::Value result;
    if (broadcast_0(&call, &result)) {
        return result;
    }

    return call.refused("  broadcast(src, shape[, dst]) -> dst");
}

// rotate(src, rotateCode[, dst]) -> dst
bool rotate_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_rotateCode;
    if (!call->input(1, "rotateCode", &arg_rotateCode)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::rotate(arg_src, arg_dst, arg_rotateCode);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.rotate: its variants in their order.
js::Value fn_rotate(js::Args args) {
    cvjs::Call call(args, "rotate");
    js::Value result;
    if (rotate_0(&call, &result)) {
        return result;
    }

    return call.refused("  rotate(src, rotateCode[, dst]) -> dst");
}

// repeat(src, ny, nx[, dst]) -> dst
bool repeat_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 4
    if (!call->hasArguments(3, 4)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_ny;
    if (!call->input(1, "ny", &arg_ny)) {
        return false;
    }

    int arg_nx;
    if (!call->input(2, "nx", &arg_nx)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::repeat(arg_src, arg_ny, arg_nx, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.repeat: its variants in their order.
js::Value fn_repeat(js::Args args) {
    cvjs::Call call(args, "repeat");
    js::Value result;
    if (repeat_0(&call, &result)) {
        return result;
    }

    return call.refused("  repeat(src, ny, nx[, dst]) -> dst");
}

// hconcat(src[, dst]) -> dst
bool hconcat_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    std::vector<cv::Mat> arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::hconcat(arg_src, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.hconcat: its variants in their order.
js::Value fn_hconcat(js::Args args) {
    cvjs::Call call(args, "hconcat");
    js::Value result;
    if (hconcat_0(&call, &result)) {
        return result;
    }

    return call.refused("  hconcat(src[, dst]) -> dst");
}

// vconcat(src[, dst]) -> dst
bool vconcat_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    std::vector<cv::Mat> arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::vconcat(arg_src, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.vconcat: its variants in their order.
js::Value fn_vconcat(js::Args args) {
    cvjs::Call call(args, "vconcat");
    js::Value result;
    if (vconcat_0(&call, &result)) {
        return result;
    }

    return call.refused("  vconcat(src[, dst]) -> dst");
}

// bitwise_and(src1, src2[, dst[, mask]]) -> dst
bool bitwise_and_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 4
    if (!call->hasArguments(2, 4)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(3, "mask", &arg_mask)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::bitwise_and(arg_src1, arg_src2, arg_dst, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.bitwise_and: its variants in their order.
js::Value fn_bitwise_and(js::Args args) {
    cvjs::Call call(args, "bitwise_and");
    js::Value result;
    if (bitwise_and_0(&call, &result)) {
        return result;
    }

    return call.refused("  bitwise_and(src1, src2[, dst[, mask]]) -> dst");
}

// bitwise_or(src1, src2[, dst[, mask]]) -> dst
bool bitwise_or_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 4
    if (!call->hasArguments(2, 4)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(3, "mask", &arg_mask)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::bitwise_or(arg_src1, arg_src2, arg_dst, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.bitwise_or: its variants in their order.
js::Value fn_bitwise_or(js::Args args) {
    cvjs::Call call(args, "bitwise_or");
    js::Value result;
    if (bitwise_or_0(&call, &result)) {
        return result;
    }

    return call.refused("  bitwise_or(src1, src2[, dst[, mask]]) -> dst");
}

// bitwise_xor(src1, src2[, dst[, mask]]) -> dst
bool bitwise_xor_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 4
    if (!call->hasArguments(2, 4)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(3, "mask", &arg_mask)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::bitwise_xor(arg_src1, arg_src2, arg_dst, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.bitwise_xor: its variants in their order.
js::Value fn_bitwise_xor(js::Args args) {
    cvjs::Call call(args, "bitwise_xor");
    js::Value result;
    if (bitwise_xor_0(&call, &result)) {
        return result;
    }

    return call.refused("  bitwise_xor(src1, src2[, dst[, mask]]) -> dst");
}

// bitwise_not(src[, dst[, mask]]) -> dst
bool bitwise_not_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 3
    if (!call->hasArguments(1, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(2, "mask", &arg_mask)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::bitwise_not(arg_src, arg_dst, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.bitwise_not: its variants in their order.
js::Value fn_bitwise_not(js::Args args) {
    cvjs::Call call(args, "bitwise_not");
    js::Value result;
    if (bitwise_not_0(&call, &result)) {
        return result;
    }

    return call.refused("  bitwise_not(src[, dst[, mask]]) -> dst");
}

// absdiff(src1, src2[, dst]) -> dst
bool absdiff_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::absdiff(arg_src1, arg_src2, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.absdiff: its variants in their order.
js::Value fn_absdiff(js::Args args) {
    cvjs::Call call(args, "absdiff");
    js::Value result;
    if (absdiff_0(&call, &result)) {
        return result;
    }

    return call.refused("  absdiff(src1, src2[, dst]) -> dst");
}

// copyTo(src, mask[, dst]) -> dst
bool copyTo_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_mask;
    if (!call->input(1, "mask", &arg_mask)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::copyTo(arg_src, arg_dst, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.copyTo: its variants in their order.
js::Value fn_copyTo(js::Args args) {
    cvjs::Call call(args, "copyTo");
    js::Value result;
    if (copyTo_0(&call, &result)) {
        return result;
    }

    return call.refused("  copyTo(src, mask[, dst]) -> dst");
}

// inRange(src, lowerb, upperb[, dst]) -> dst
bool inRange_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 4
    if (!call->hasArguments(3, 4)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_lowerb;
    if (!call->input(1, "lowerb", &arg_lowerb)) {
        return false;
    }

    cv::Mat arg_upperb;
    if (!call->input(2, "upperb", &arg_upperb)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::inRange(arg_src, arg_lowerb, arg_upperb, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.inRange: its variants in their order.
js::Value fn_inRange(js::Args args) {
    cvjs::Call call(args, "inRange");
    js::Value result;
    if (inRange_0(&call, &result)) {
        return result;
    }

    return call.refused("  inRange(src, lowerb, upperb[, dst]) -> dst");
}

// compare(src1, src2, cmpop[, dst]) -> dst
bool compare_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 4
    if (!call->hasArguments(3, 4)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    int arg_cmpop;
    if (!call->input(2, "cmpop", &arg_cmpop)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::compare(arg_src1, arg_src2, arg_dst, arg_cmpop);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.compare: its variants in their order.
js::Value fn_compare(js::Args args) {
    cvjs::Call call(args, "compare");
    js::Value result;
    if (compare_0(&call, &result)) {
        return result;
    }

    return call.refused("  compare(src1, src2, cmpop[, dst]) -> dst");
}

// min(src1, src2[, dst]) -> dst
bool min_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::min(arg_src1, arg_src2, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.min: its variants in their order.
js::Value fn_min(js::Args args) {
    cvjs::Call call(args, "min");
    js::Value result;
    if (min_0(&call, &result)) {
        return result;
    }

    return call.refused("  min(src1, src2[, dst]) -> dst");
}

// max(src1, src2[, dst]) -> dst
bool max_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::max(arg_src1, arg_src2, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.max: its variants in their order.
js::Value fn_max(js::Args args) {
    cvjs::Call call(args, "max");
    js::Value result;
    if (max_0(&call, &result)) {
        return result;
    }

    return call.refused("  max(src1, src2[, dst]) -> dst");
}

// sqrt(src[, dst]) -> dst
bool sqrt_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::sqrt(arg_src, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.sqrt: its variants in their order.
js::Value fn_sqrt(js::Args args) {
    cvjs::Call call(args, "sqrt");
    js::Value result;
    if (sqrt_0(&call, &result)) {
        return result;
    }

    return call.refused("  sqrt(src[, dst]) -> dst");
}

// pow(src, power[, dst]) -> dst
bool pow_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    double arg_power;
    if (!call->input(1, "power", &arg_power)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::pow(arg_src, arg_power, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.pow: its variants in their order.
js::Value fn_pow(js::Args args) {
    cvjs::Call call(args, "pow");
    js::Value result;
    if (pow_0(&call, &result)) {
        return result;
    }

    return call.refused("  pow(src, power[, dst]) -> dst");
}

// exp(src[, dst]) -> dst
bool exp_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::exp(arg_src, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.exp: its variants in their order.
js::Value fn_exp(js::Args args) {
    cvjs::Call call(args, "exp");
    js::Value result;
    if (exp_0(&call, &result)) {
        return result;
    }

    return call.refused("  exp(src[, dst]) -> dst");
}

// log(src[, dst]) -> dst
bool log_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::log(arg_src, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.log: its variants in their order.
js::Value fn_log(js::Args args) {
    cvjs::Call call(args, "log");
    js::Value result;
    if (log_0(&call, &result)) {
        return result;
    }

    return call.refused("  log(src[, dst]) -> dst");
}

// polarToCart(magnitude, angle[, x[, y[, angleInDegrees]]]) -> x, y
bool polarToCart_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 5
    if (!call->hasArguments(2, 5)) {
        return false;
    }

    cv::Mat arg_magnitude;
    if (!call->input(0, "magnitude", &arg_magnitude)) {
        return false;
    }

    cv::Mat arg_angle;
    if (!call->input(1, "angle", &arg_angle)) {
        return false;
    }

    cv::Mat arg_x;
    if (!call->output(2, "x", &arg_x)) {
        return false;
    }

    cv::Mat arg_y;
    if (!call->output(3, "y", &arg_y)) {
        return false;
    }

    bool arg_angleInDegrees = false;
    if (!call->optional(4, "angleInDegrees", &arg_angleInDegrees)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::polarToCart(arg_magnitude, arg_angle, arg_x, arg_y, arg_angleInDegrees);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_x, 2), call->value(arg_y, 3) });
    return true;
}

// cv.polarToCart: its variants in their order.
js::Value fn_polarToCart(js::Args args) {
    cvjs::Call call(args, "polarToCart");
    js::Value result;
    if (polarToCart_0(&call, &result)) {
        return result;
    }

    return call.refused("  polarToCart(magnitude, angle[, x[, y[, angleInDegrees]]]) -> x, y");
}

// cartToPolar(x, y[, magnitude[, angle[, angleInDegrees]]]) -> magnitude, angle
bool cartToPolar_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 5
    if (!call->hasArguments(2, 5)) {
        return false;
    }

    cv::Mat arg_x;
    if (!call->input(0, "x", &arg_x)) {
        return false;
    }

    cv::Mat arg_y;
    if (!call->input(1, "y", &arg_y)) {
        return false;
    }

    cv::Mat arg_magnitude;
    if (!call->output(2, "magnitude", &arg_magnitude)) {
        return false;
    }

    cv::Mat arg_angle;
    if (!call->output(3, "angle", &arg_angle)) {
        return false;
    }

    bool arg_angleInDegrees = false;
    if (!call->optional(4, "angleInDegrees", &arg_angleInDegrees)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::cartToPolar(arg_x, arg_y, arg_magnitude, arg_angle, arg_angleInDegrees);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_magnitude, 2), call->value(arg_angle, 3) });
    return true;
}

// cv.cartToPolar: its variants in their order.
js::Value fn_cartToPolar(js::Args args) {
    cvjs::Call call(args, "cartToPolar");
    js::Value result;
    if (cartToPolar_0(&call, &result)) {
        return result;
    }

    return call.refused("  cartToPolar(x, y[, magnitude[, angle[, angleInDegrees]]]) -> magnitude, angle");
}

// phase(x, y[, angle[, angleInDegrees]]) -> angle
bool phase_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 4
    if (!call->hasArguments(2, 4)) {
        return false;
    }

    cv::Mat arg_x;
    if (!call->input(0, "x", &arg_x)) {
        return false;
    }

    cv::Mat arg_y;
    if (!call->input(1, "y", &arg_y)) {
        return false;
    }

    cv::Mat arg_angle;
    if (!call->output(2, "angle", &arg_angle)) {
        return false;
    }

    bool arg_angleInDegrees = false;
    if (!call->optional(3, "angleInDegrees", &arg_angleInDegrees)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::phase(arg_x, arg_y, arg_angle, arg_angleInDegrees);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_angle, 2) });
    return true;
}

// cv.phase: its variants in their order.
js::Value fn_phase(js::Args args) {
    cvjs::Call call(args, "phase");
    js::Value result;
    if (phase_0(&call, &result)) {
        return result;
    }

    return call.refused("  phase(x, y[, angle[, angleInDegrees]]) -> angle");
}

// magnitude(x, y[, magnitude]) -> magnitude
bool magnitude_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_x;
    if (!call->input(0, "x", &arg_x)) {
        return false;
    }

    cv::Mat arg_y;
    if (!call->input(1, "y", &arg_y)) {
        return false;
    }

    cv::Mat arg_magnitude;
    if (!call->output(2, "magnitude", &arg_magnitude)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::magnitude(arg_x, arg_y, arg_magnitude);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_magnitude, 2) });
    return true;
}

// cv.magnitude: its variants in their order.
js::Value fn_magnitude(js::Args args) {
    cvjs::Call call(args, "magnitude");
    js::Value result;
    if (magnitude_0(&call, &result)) {
        return result;
    }

    return call.refused("  magnitude(x, y[, magnitude]) -> magnitude");
}

// checkRange(a[, quiet[, minVal[, maxVal]]]) -> retval, pos
bool checkRange_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 4
    if (!call->hasArguments(1, 4)) {
        return false;
    }

    cv::Mat arg_a;
    if (!call->input(0, "a", &arg_a)) {
        return false;
    }

    bool arg_quiet = true;
    if (!call->optional(1, "quiet", &arg_quiet)) {
        return false;
    }

    double arg_minVal = -DBL_MAX;
    if (!call->optional(2, "minVal", &arg_minVal)) {
        return false;
    }

    double arg_maxVal = DBL_MAX;
    if (!call->optional(3, "maxVal", &arg_maxVal)) {
        return false;
    }

    cv::Point arg_pos{};
    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)cv::checkRange(arg_a, arg_quiet, &arg_pos, arg_minVal, arg_maxVal);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_pos) });
    return true;
}

// cv.checkRange: its variants in their order.
js::Value fn_checkRange(js::Args args) {
    cvjs::Call call(args, "checkRange");
    js::Value result;
    if (checkRange_0(&call, &result)) {
        return result;
    }

    return call.refused("  checkRange(a[, quiet[, minVal[, maxVal]]]) -> retval, pos");
}

// patchNaNs(a[, val]) -> a
bool patchNaNs_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_a;
    if (!call->input(0, "a", &arg_a)) {
        return false;
    }

    double arg_val = 0;
    if (!call->optional(1, "val", &arg_val)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::patchNaNs(arg_a, arg_val);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_a, 0) });
    return true;
}

// cv.patchNaNs: its variants in their order.
js::Value fn_patchNaNs(js::Args args) {
    cvjs::Call call(args, "patchNaNs");
    js::Value result;
    if (patchNaNs_0(&call, &result)) {
        return result;
    }

    return call.refused("  patchNaNs(a[, val]) -> a");
}

// gemm(src1, src2, alpha, src3, beta[, dst[, flags]]) -> dst
bool gemm_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 5 to 7
    if (!call->hasArguments(5, 7)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    double arg_alpha;
    if (!call->input(2, "alpha", &arg_alpha)) {
        return false;
    }

    cv::Mat arg_src3;
    if (!call->input(3, "src3", &arg_src3)) {
        return false;
    }

    double arg_beta;
    if (!call->input(4, "beta", &arg_beta)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(5, "dst", &arg_dst)) {
        return false;
    }

    int arg_flags = 0;
    if (!call->optional(6, "flags", &arg_flags)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::gemm(arg_src1, arg_src2, arg_alpha, arg_src3, arg_beta, arg_dst, arg_flags);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 5) });
    return true;
}

// cv.gemm: its variants in their order.
js::Value fn_gemm(js::Args args) {
    cvjs::Call call(args, "gemm");
    js::Value result;
    if (gemm_0(&call, &result)) {
        return result;
    }

    return call.refused("  gemm(src1, src2, alpha, src3, beta[, dst[, flags]]) -> dst");
}

// mulTransposed(src, aTa[, dst[, delta[, scale[, dtype]]]]) -> dst
bool mulTransposed_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 6
    if (!call->hasArguments(2, 6)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    bool arg_aTa;
    if (!call->input(1, "aTa", &arg_aTa)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    cv::Mat arg_delta = Mat();
    if (!call->optional(3, "delta", &arg_delta)) {
        return false;
    }

    double arg_scale = 1;
    if (!call->optional(4, "scale", &arg_scale)) {
        return false;
    }

    int arg_dtype = -1;
    if (!call->optional(5, "dtype", &arg_dtype)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::mulTransposed(arg_src, arg_dst, arg_aTa, arg_delta, arg_scale, arg_dtype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.mulTransposed: its variants in their order.
js::Value fn_mulTransposed(js::Args args) {
    cvjs::Call call(args, "mulTransposed");
    js::Value result;
    if (mulTransposed_0(&call, &result)) {
        return result;
    }

    return call.refused("  mulTransposed(src, aTa[, dst[, delta[, scale[, dtype]]]]) -> dst");
}

// transpose(src[, dst]) -> dst
bool transpose_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::transpose(arg_src, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.transpose: its variants in their order.
js::Value fn_transpose(js::Args args) {
    cvjs::Call call(args, "transpose");
    js::Value result;
    if (transpose_0(&call, &result)) {
        return result;
    }

    return call.refused("  transpose(src[, dst]) -> dst");
}

// transposeND(src, order[, dst]) -> dst
bool transposeND_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    std::vector<int> arg_order;
    if (!call->input(1, "order", &arg_order)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::transposeND(arg_src, arg_order, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.transposeND: its variants in their order.
js::Value fn_transposeND(js::Args args) {
    cvjs::Call call(args, "transposeND");
    js::Value result;
    if (transposeND_0(&call, &result)) {
        return result;
    }

    return call.refused("  transposeND(src, order[, dst]) -> dst");
}

// transform(src, m[, dst]) -> dst
bool transform_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_m;
    if (!call->input(1, "m", &arg_m)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::transform(arg_src, arg_dst, arg_m);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.transform: its variants in their order.
js::Value fn_transform(js::Args args) {
    cvjs::Call call(args, "transform");
    js::Value result;
    if (transform_0(&call, &result)) {
        return result;
    }

    return call.refused("  transform(src, m[, dst]) -> dst");
}

// perspectiveTransform(src, m[, dst]) -> dst
bool perspectiveTransform_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_m;
    if (!call->input(1, "m", &arg_m)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::perspectiveTransform(arg_src, arg_dst, arg_m);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.perspectiveTransform: its variants in their order.
js::Value fn_perspectiveTransform(js::Args args) {
    cvjs::Call call(args, "perspectiveTransform");
    js::Value result;
    if (perspectiveTransform_0(&call, &result)) {
        return result;
    }

    return call.refused("  perspectiveTransform(src, m[, dst]) -> dst");
}

// completeSymm(m[, lowerToUpper]) -> m
bool completeSymm_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_m;
    if (!call->input(0, "m", &arg_m)) {
        return false;
    }

    bool arg_lowerToUpper = false;
    if (!call->optional(1, "lowerToUpper", &arg_lowerToUpper)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::completeSymm(arg_m, arg_lowerToUpper);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_m, 0) });
    return true;
}

// cv.completeSymm: its variants in their order.
js::Value fn_completeSymm(js::Args args) {
    cvjs::Call call(args, "completeSymm");
    js::Value result;
    if (completeSymm_0(&call, &result)) {
        return result;
    }

    return call.refused("  completeSymm(m[, lowerToUpper]) -> m");
}

// setIdentity(mtx[, s]) -> mtx
bool setIdentity_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_mtx;
    if (!call->input(0, "mtx", &arg_mtx)) {
        return false;
    }

    cv::Scalar arg_s = Scalar(1);
    if (!call->optional(1, "s", &arg_s)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::setIdentity(arg_mtx, arg_s);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_mtx, 0) });
    return true;
}

// cv.setIdentity: its variants in their order.
js::Value fn_setIdentity(js::Args args) {
    cvjs::Call call(args, "setIdentity");
    js::Value result;
    if (setIdentity_0(&call, &result)) {
        return result;
    }

    return call.refused("  setIdentity(mtx[, s]) -> mtx");
}

// determinant(mtx) -> retval
bool determinant_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    cv::Mat arg_mtx;
    if (!call->input(0, "mtx", &arg_mtx)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::determinant(arg_mtx);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.determinant: its variants in their order.
js::Value fn_determinant(js::Args args) {
    cvjs::Call call(args, "determinant");
    js::Value result;
    if (determinant_0(&call, &result)) {
        return result;
    }

    return call.refused("  determinant(mtx) -> retval");
}

// trace(mtx) -> retval
bool trace_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    cv::Mat arg_mtx;
    if (!call->input(0, "mtx", &arg_mtx)) {
        return false;
    }

    cv::Scalar retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Scalar)cv::trace(arg_mtx);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.trace: its variants in their order.
js::Value fn_trace(js::Args args) {
    cvjs::Call call(args, "trace");
    js::Value result;
    if (trace_0(&call, &result)) {
        return result;
    }

    return call.refused("  trace(mtx) -> retval");
}

// invert(src[, dst[, flags]]) -> retval, dst
bool invert_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 3
    if (!call->hasArguments(1, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    int arg_flags = DECOMP_LU;
    if (!call->optional(2, "flags", &arg_flags)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::invert(arg_src, arg_dst, arg_flags);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_dst, 1) });
    return true;
}

// cv.invert: its variants in their order.
js::Value fn_invert(js::Args args) {
    cvjs::Call call(args, "invert");
    js::Value result;
    if (invert_0(&call, &result)) {
        return result;
    }

    return call.refused("  invert(src[, dst[, flags]]) -> retval, dst");
}

// solve(src1, src2[, dst[, flags]]) -> retval, dst
bool solve_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 4
    if (!call->hasArguments(2, 4)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    int arg_flags = DECOMP_LU;
    if (!call->optional(3, "flags", &arg_flags)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)cv::solve(arg_src1, arg_src2, arg_dst, arg_flags);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_dst, 2) });
    return true;
}

// cv.solve: its variants in their order.
js::Value fn_solve(js::Args args) {
    cvjs::Call call(args, "solve");
    js::Value result;
    if (solve_0(&call, &result)) {
        return result;
    }

    return call.refused("  solve(src1, src2[, dst[, flags]]) -> retval, dst");
}

// sort(src, flags[, dst]) -> dst
bool sort_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_flags;
    if (!call->input(1, "flags", &arg_flags)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::sort(arg_src, arg_dst, arg_flags);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.sort: its variants in their order.
js::Value fn_sort(js::Args args) {
    cvjs::Call call(args, "sort");
    js::Value result;
    if (sort_0(&call, &result)) {
        return result;
    }

    return call.refused("  sort(src, flags[, dst]) -> dst");
}

// sortIdx(src, flags[, dst]) -> dst
bool sortIdx_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_flags;
    if (!call->input(1, "flags", &arg_flags)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::sortIdx(arg_src, arg_dst, arg_flags);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.sortIdx: its variants in their order.
js::Value fn_sortIdx(js::Args args) {
    cvjs::Call call(args, "sortIdx");
    js::Value result;
    if (sortIdx_0(&call, &result)) {
        return result;
    }

    return call.refused("  sortIdx(src, flags[, dst]) -> dst");
}

// solveCubic(coeffs[, roots]) -> retval, roots
bool solveCubic_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_coeffs;
    if (!call->input(0, "coeffs", &arg_coeffs)) {
        return false;
    }

    cv::Mat arg_roots;
    if (!call->output(1, "roots", &arg_roots)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)cv::solveCubic(arg_coeffs, arg_roots);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_roots, 1) });
    return true;
}

// cv.solveCubic: its variants in their order.
js::Value fn_solveCubic(js::Args args) {
    cvjs::Call call(args, "solveCubic");
    js::Value result;
    if (solveCubic_0(&call, &result)) {
        return result;
    }

    return call.refused("  solveCubic(coeffs[, roots]) -> retval, roots");
}

// solvePoly(coeffs[, roots[, maxIters]]) -> retval, roots
bool solvePoly_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 3
    if (!call->hasArguments(1, 3)) {
        return false;
    }

    cv::Mat arg_coeffs;
    if (!call->input(0, "coeffs", &arg_coeffs)) {
        return false;
    }

    cv::Mat arg_roots;
    if (!call->output(1, "roots", &arg_roots)) {
        return false;
    }

    int arg_maxIters = 300;
    if (!call->optional(2, "maxIters", &arg_maxIters)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::solvePoly(arg_coeffs, arg_roots, arg_maxIters);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_roots, 1) });
    return true;
}

// cv.solvePoly: its variants in their order.
js::Value fn_solvePoly(js::Args args) {
    cvjs::Call call(args, "solvePoly");
    js::Value result;
    if (solvePoly_0(&call, &result)) {
        return result;
    }

    return call.refused("  solvePoly(coeffs[, roots[, maxIters]]) -> retval, roots");
}

// eigen(src[, eigenvalues[, eigenvectors]]) -> retval, eigenvalues, eigenvectors
bool eigen_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 3
    if (!call->hasArguments(1, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_eigenvalues;
    if (!call->output(1, "eigenvalues", &arg_eigenvalues)) {
        return false;
    }

    cv::Mat arg_eigenvectors = Mat();
    if (!call->output(2, "eigenvectors", &arg_eigenvectors)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)cv::eigen(arg_src, arg_eigenvalues, arg_eigenvectors);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_eigenvalues, 1), call->value(arg_eigenvectors, 2) });
    return true;
}

// cv.eigen: its variants in their order.
js::Value fn_eigen(js::Args args) {
    cvjs::Call call(args, "eigen");
    js::Value result;
    if (eigen_0(&call, &result)) {
        return result;
    }

    return call.refused("  eigen(src[, eigenvalues[, eigenvectors]]) -> retval, eigenvalues, eigenvectors");
}

// eigenNonSymmetric(src[, eigenvalues[, eigenvectors]]) -> eigenvalues, eigenvectors
bool eigenNonSymmetric_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 3
    if (!call->hasArguments(1, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_eigenvalues;
    if (!call->output(1, "eigenvalues", &arg_eigenvalues)) {
        return false;
    }

    cv::Mat arg_eigenvectors;
    if (!call->output(2, "eigenvectors", &arg_eigenvectors)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::eigenNonSymmetric(arg_src, arg_eigenvalues, arg_eigenvectors);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_eigenvalues, 1), call->value(arg_eigenvectors, 2) });
    return true;
}

// cv.eigenNonSymmetric: its variants in their order.
js::Value fn_eigenNonSymmetric(js::Args args) {
    cvjs::Call call(args, "eigenNonSymmetric");
    js::Value result;
    if (eigenNonSymmetric_0(&call, &result)) {
        return result;
    }

    return call.refused("  eigenNonSymmetric(src[, eigenvalues[, eigenvectors]]) -> eigenvalues, eigenvectors");
}

// calcCovarMatrix(samples, mean, flags[, covar[, ctype]]) -> covar, mean
bool calcCovarMatrix_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 5
    if (!call->hasArguments(3, 5)) {
        return false;
    }

    cv::Mat arg_samples;
    if (!call->input(0, "samples", &arg_samples)) {
        return false;
    }

    cv::Mat arg_mean;
    if (!call->input(1, "mean", &arg_mean)) {
        return false;
    }

    int arg_flags;
    if (!call->input(2, "flags", &arg_flags)) {
        return false;
    }

    cv::Mat arg_covar;
    if (!call->output(3, "covar", &arg_covar)) {
        return false;
    }

    int arg_ctype = CV_64F;
    if (!call->optional(4, "ctype", &arg_ctype)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::calcCovarMatrix(arg_samples, arg_covar, arg_mean, arg_flags, arg_ctype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_covar, 3), call->value(arg_mean, 1) });
    return true;
}

// cv.calcCovarMatrix: its variants in their order.
js::Value fn_calcCovarMatrix(js::Args args) {
    cvjs::Call call(args, "calcCovarMatrix");
    js::Value result;
    if (calcCovarMatrix_0(&call, &result)) {
        return result;
    }

    return call.refused("  calcCovarMatrix(samples, mean, flags[, covar[, ctype]]) -> covar, mean");
}

// PCACompute(data, mean[, eigenvectors[, maxComponents]]) -> mean, eigenvectors
bool PCACompute_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 4
    if (!call->hasArguments(2, 4)) {
        return false;
    }

    cv::Mat arg_data;
    if (!call->input(0, "data", &arg_data)) {
        return false;
    }

    cv::Mat arg_mean;
    if (!call->input(1, "mean", &arg_mean)) {
        return false;
    }

    cv::Mat arg_eigenvectors;
    if (!call->output(2, "eigenvectors", &arg_eigenvectors)) {
        return false;
    }

    int arg_maxComponents = 0;
    if (!call->optional(3, "maxComponents", &arg_maxComponents)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::PCACompute(arg_data, arg_mean, arg_eigenvectors, arg_maxComponents);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_mean, 1), call->value(arg_eigenvectors, 2) });
    return true;
}

// PCACompute(data, mean, retainedVariance[, eigenvectors]) -> mean, eigenvectors
bool PCACompute_1(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 4
    if (!call->hasArguments(3, 4)) {
        return false;
    }

    cv::Mat arg_data;
    if (!call->input(0, "data", &arg_data)) {
        return false;
    }

    cv::Mat arg_mean;
    if (!call->input(1, "mean", &arg_mean)) {
        return false;
    }

    double arg_retainedVariance;
    if (!call->input(2, "retainedVariance", &arg_retainedVariance)) {
        return false;
    }

    cv::Mat arg_eigenvectors;
    if (!call->output(3, "eigenvectors", &arg_eigenvectors)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::PCACompute(arg_data, arg_mean, arg_eigenvectors, arg_retainedVariance);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_mean, 1), call->value(arg_eigenvectors, 3) });
    return true;
}

// cv.PCACompute: its variants in their order.
js::Value fn_PCACompute(js::Args args) {
    cvjs::Call call(args, "PCACompute");
    js::Value result;
    if (PCACompute_0(&call, &result)) {
        return result;
    }

    if (PCACompute_1(&call, &result)) {
        return result;
    }

    return call.refused("  PCACompute(data, mean[, eigenvectors[, maxComponents]]) -> mean, eigenvectors\n  PCACompute(data, mean, retainedVariance[, eigenvectors]) -> mean, eigenvectors");
}

// PCACompute2(data, mean[, eigenvectors[, eigenvalues[, maxComponents]]]) -> mean, eigenvectors, eigenvalues
bool PCACompute2_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 5
    if (!call->hasArguments(2, 5)) {
        return false;
    }

    cv::Mat arg_data;
    if (!call->input(0, "data", &arg_data)) {
        return false;
    }

    cv::Mat arg_mean;
    if (!call->input(1, "mean", &arg_mean)) {
        return false;
    }

    cv::Mat arg_eigenvectors;
    if (!call->output(2, "eigenvectors", &arg_eigenvectors)) {
        return false;
    }

    cv::Mat arg_eigenvalues;
    if (!call->output(3, "eigenvalues", &arg_eigenvalues)) {
        return false;
    }

    int arg_maxComponents = 0;
    if (!call->optional(4, "maxComponents", &arg_maxComponents)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::PCACompute(arg_data, arg_mean, arg_eigenvectors, arg_eigenvalues, arg_maxComponents);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_mean, 1), call->value(arg_eigenvectors, 2), call->value(arg_eigenvalues, 3) });
    return true;
}

// PCACompute2(data, mean, retainedVariance[, eigenvectors[, eigenvalues]]) -> mean, eigenvectors, eigenvalues
bool PCACompute2_1(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 5
    if (!call->hasArguments(3, 5)) {
        return false;
    }

    cv::Mat arg_data;
    if (!call->input(0, "data", &arg_data)) {
        return false;
    }

    cv::Mat arg_mean;
    if (!call->input(1, "mean", &arg_mean)) {
        return false;
    }

    double arg_retainedVariance;
    if (!call->input(2, "retainedVariance", &arg_retainedVariance)) {
        return false;
    }

    cv::Mat arg_eigenvectors;
    if (!call->output(3, "eigenvectors", &arg_eigenvectors)) {
        return false;
    }

    cv::Mat arg_eigenvalues;
    if (!call->output(4, "eigenvalues", &arg_eigenvalues)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::PCACompute(arg_data, arg_mean, arg_eigenvectors, arg_eigenvalues, arg_retainedVariance);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_mean, 1), call->value(arg_eigenvectors, 3), call->value(arg_eigenvalues, 4) });
    return true;
}

// cv.PCACompute2: its variants in their order.
js::Value fn_PCACompute2(js::Args args) {
    cvjs::Call call(args, "PCACompute2");
    js::Value result;
    if (PCACompute2_0(&call, &result)) {
        return result;
    }

    if (PCACompute2_1(&call, &result)) {
        return result;
    }

    return call.refused("  PCACompute2(data, mean[, eigenvectors[, eigenvalues[, maxComponents]]]) -> mean, eigenvectors, eigenvalues\n  PCACompute2(data, mean, retainedVariance[, eigenvectors[, eigenvalues]]) -> mean, eigenvectors, eigenvalues");
}

// PCAProject(data, mean, eigenvectors[, result]) -> result
bool PCAProject_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 4
    if (!call->hasArguments(3, 4)) {
        return false;
    }

    cv::Mat arg_data;
    if (!call->input(0, "data", &arg_data)) {
        return false;
    }

    cv::Mat arg_mean;
    if (!call->input(1, "mean", &arg_mean)) {
        return false;
    }

    cv::Mat arg_eigenvectors;
    if (!call->input(2, "eigenvectors", &arg_eigenvectors)) {
        return false;
    }

    cv::Mat arg_result;
    if (!call->output(3, "result", &arg_result)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::PCAProject(arg_data, arg_mean, arg_eigenvectors, arg_result);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_result, 3) });
    return true;
}

// cv.PCAProject: its variants in their order.
js::Value fn_PCAProject(js::Args args) {
    cvjs::Call call(args, "PCAProject");
    js::Value result;
    if (PCAProject_0(&call, &result)) {
        return result;
    }

    return call.refused("  PCAProject(data, mean, eigenvectors[, result]) -> result");
}

// PCABackProject(data, mean, eigenvectors[, result]) -> result
bool PCABackProject_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 4
    if (!call->hasArguments(3, 4)) {
        return false;
    }

    cv::Mat arg_data;
    if (!call->input(0, "data", &arg_data)) {
        return false;
    }

    cv::Mat arg_mean;
    if (!call->input(1, "mean", &arg_mean)) {
        return false;
    }

    cv::Mat arg_eigenvectors;
    if (!call->input(2, "eigenvectors", &arg_eigenvectors)) {
        return false;
    }

    cv::Mat arg_result;
    if (!call->output(3, "result", &arg_result)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::PCABackProject(arg_data, arg_mean, arg_eigenvectors, arg_result);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_result, 3) });
    return true;
}

// cv.PCABackProject: its variants in their order.
js::Value fn_PCABackProject(js::Args args) {
    cvjs::Call call(args, "PCABackProject");
    js::Value result;
    if (PCABackProject_0(&call, &result)) {
        return result;
    }

    return call.refused("  PCABackProject(data, mean, eigenvectors[, result]) -> result");
}

// SVDecomp(src[, w[, u[, vt[, flags]]]]) -> w, u, vt
bool SVDecomp_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 5
    if (!call->hasArguments(1, 5)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_w;
    if (!call->output(1, "w", &arg_w)) {
        return false;
    }

    cv::Mat arg_u;
    if (!call->output(2, "u", &arg_u)) {
        return false;
    }

    cv::Mat arg_vt;
    if (!call->output(3, "vt", &arg_vt)) {
        return false;
    }

    int arg_flags = 0;
    if (!call->optional(4, "flags", &arg_flags)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::SVDecomp(arg_src, arg_w, arg_u, arg_vt, arg_flags);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_w, 1), call->value(arg_u, 2), call->value(arg_vt, 3) });
    return true;
}

// cv.SVDecomp: its variants in their order.
js::Value fn_SVDecomp(js::Args args) {
    cvjs::Call call(args, "SVDecomp");
    js::Value result;
    if (SVDecomp_0(&call, &result)) {
        return result;
    }

    return call.refused("  SVDecomp(src[, w[, u[, vt[, flags]]]]) -> w, u, vt");
}

// SVBackSubst(w, u, vt, rhs[, dst]) -> dst
bool SVBackSubst_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 5
    if (!call->hasArguments(4, 5)) {
        return false;
    }

    cv::Mat arg_w;
    if (!call->input(0, "w", &arg_w)) {
        return false;
    }

    cv::Mat arg_u;
    if (!call->input(1, "u", &arg_u)) {
        return false;
    }

    cv::Mat arg_vt;
    if (!call->input(2, "vt", &arg_vt)) {
        return false;
    }

    cv::Mat arg_rhs;
    if (!call->input(3, "rhs", &arg_rhs)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(4, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::SVBackSubst(arg_w, arg_u, arg_vt, arg_rhs, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 4) });
    return true;
}

// cv.SVBackSubst: its variants in their order.
js::Value fn_SVBackSubst(js::Args args) {
    cvjs::Call call(args, "SVBackSubst");
    js::Value result;
    if (SVBackSubst_0(&call, &result)) {
        return result;
    }

    return call.refused("  SVBackSubst(w, u, vt, rhs[, dst]) -> dst");
}

// Mahalanobis(v1, v2, icovar) -> retval
bool Mahalanobis_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 3
    if (!call->hasArguments(3, 3)) {
        return false;
    }

    cv::Mat arg_v1;
    if (!call->input(0, "v1", &arg_v1)) {
        return false;
    }

    cv::Mat arg_v2;
    if (!call->input(1, "v2", &arg_v2)) {
        return false;
    }

    cv::Mat arg_icovar;
    if (!call->input(2, "icovar", &arg_icovar)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::Mahalanobis(arg_v1, arg_v2, arg_icovar);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.Mahalanobis: its variants in their order.
js::Value fn_Mahalanobis(js::Args args) {
    cvjs::Call call(args, "Mahalanobis");
    js::Value result;
    if (Mahalanobis_0(&call, &result)) {
        return result;
    }

    return call.refused("  Mahalanobis(v1, v2, icovar) -> retval");
}

// dft(src[, dst[, flags[, nonzeroRows]]]) -> dst
bool dft_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 4
    if (!call->hasArguments(1, 4)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    int arg_flags = 0;
    if (!call->optional(2, "flags", &arg_flags)) {
        return false;
    }

    int arg_nonzeroRows = 0;
    if (!call->optional(3, "nonzeroRows", &arg_nonzeroRows)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::dft(arg_src, arg_dst, arg_flags, arg_nonzeroRows);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.dft: its variants in their order.
js::Value fn_dft(js::Args args) {
    cvjs::Call call(args, "dft");
    js::Value result;
    if (dft_0(&call, &result)) {
        return result;
    }

    return call.refused("  dft(src[, dst[, flags[, nonzeroRows]]]) -> dst");
}

// idft(src[, dst[, flags[, nonzeroRows]]]) -> dst
bool idft_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 4
    if (!call->hasArguments(1, 4)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    int arg_flags = 0;
    if (!call->optional(2, "flags", &arg_flags)) {
        return false;
    }

    int arg_nonzeroRows = 0;
    if (!call->optional(3, "nonzeroRows", &arg_nonzeroRows)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::idft(arg_src, arg_dst, arg_flags, arg_nonzeroRows);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.idft: its variants in their order.
js::Value fn_idft(js::Args args) {
    cvjs::Call call(args, "idft");
    js::Value result;
    if (idft_0(&call, &result)) {
        return result;
    }

    return call.refused("  idft(src[, dst[, flags[, nonzeroRows]]]) -> dst");
}

// dct(src[, dst[, flags]]) -> dst
bool dct_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 3
    if (!call->hasArguments(1, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    int arg_flags = 0;
    if (!call->optional(2, "flags", &arg_flags)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::dct(arg_src, arg_dst, arg_flags);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.dct: its variants in their order.
js::Value fn_dct(js::Args args) {
    cvjs::Call call(args, "dct");
    js::Value result;
    if (dct_0(&call, &result)) {
        return result;
    }

    return call.refused("  dct(src[, dst[, flags]]) -> dst");
}

// idct(src[, dst[, flags]]) -> dst
bool idct_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 3
    if (!call->hasArguments(1, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    int arg_flags = 0;
    if (!call->optional(2, "flags", &arg_flags)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::idct(arg_src, arg_dst, arg_flags);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.idct: its variants in their order.
js::Value fn_idct(js::Args args) {
    cvjs::Call call(args, "idct");
    js::Value result;
    if (idct_0(&call, &result)) {
        return result;
    }

    return call.refused("  idct(src[, dst[, flags]]) -> dst");
}

// mulSpectrums(a, b, flags[, c[, conjB]]) -> c
bool mulSpectrums_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 5
    if (!call->hasArguments(3, 5)) {
        return false;
    }

    cv::Mat arg_a;
    if (!call->input(0, "a", &arg_a)) {
        return false;
    }

    cv::Mat arg_b;
    if (!call->input(1, "b", &arg_b)) {
        return false;
    }

    int arg_flags;
    if (!call->input(2, "flags", &arg_flags)) {
        return false;
    }

    cv::Mat arg_c;
    if (!call->output(3, "c", &arg_c)) {
        return false;
    }

    bool arg_conjB = false;
    if (!call->optional(4, "conjB", &arg_conjB)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::mulSpectrums(arg_a, arg_b, arg_c, arg_flags, arg_conjB);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_c, 3) });
    return true;
}

// cv.mulSpectrums: its variants in their order.
js::Value fn_mulSpectrums(js::Args args) {
    cvjs::Call call(args, "mulSpectrums");
    js::Value result;
    if (mulSpectrums_0(&call, &result)) {
        return result;
    }

    return call.refused("  mulSpectrums(a, b, flags[, c[, conjB]]) -> c");
}

// getOptimalDFTSize(vecsize) -> retval
bool getOptimalDFTSize_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    int arg_vecsize;
    if (!call->input(0, "vecsize", &arg_vecsize)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)cv::getOptimalDFTSize(arg_vecsize);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.getOptimalDFTSize: its variants in their order.
js::Value fn_getOptimalDFTSize(js::Args args) {
    cvjs::Call call(args, "getOptimalDFTSize");
    js::Value result;
    if (getOptimalDFTSize_0(&call, &result)) {
        return result;
    }

    return call.refused("  getOptimalDFTSize(vecsize) -> retval");
}

// randu(dst, low, high) -> dst
bool randu_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 3
    if (!call->hasArguments(3, 3)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->input(0, "dst", &arg_dst)) {
        return false;
    }

    cv::Mat arg_low;
    if (!call->input(1, "low", &arg_low)) {
        return false;
    }

    cv::Mat arg_high;
    if (!call->input(2, "high", &arg_high)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::randu(arg_dst, arg_low, arg_high);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 0) });
    return true;
}

// cv.randu: its variants in their order.
js::Value fn_randu(js::Args args) {
    cvjs::Call call(args, "randu");
    js::Value result;
    if (randu_0(&call, &result)) {
        return result;
    }

    return call.refused("  randu(dst, low, high) -> dst");
}

// randn(dst, mean, stddev) -> dst
bool randn_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 3
    if (!call->hasArguments(3, 3)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->input(0, "dst", &arg_dst)) {
        return false;
    }

    cv::Mat arg_mean;
    if (!call->input(1, "mean", &arg_mean)) {
        return false;
    }

    cv::Mat arg_stddev;
    if (!call->input(2, "stddev", &arg_stddev)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::randn(arg_dst, arg_mean, arg_stddev);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 0) });
    return true;
}

// cv.randn: its variants in their order.
js::Value fn_randn(js::Args args) {
    cvjs::Call call(args, "randn");
    js::Value result;
    if (randn_0(&call, &result)) {
        return result;
    }

    return call.refused("  randn(dst, mean, stddev) -> dst");
}

// kmeans(data, K, bestLabels, criteria, attempts, flags[, centers]) -> retval, bestLabels, centers
bool kmeans_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 6 to 7
    if (!call->hasArguments(6, 7)) {
        return false;
    }

    cv::Mat arg_data;
    if (!call->input(0, "data", &arg_data)) {
        return false;
    }

    int arg_K;
    if (!call->input(1, "K", &arg_K)) {
        return false;
    }

    cv::Mat arg_bestLabels;
    if (!call->input(2, "bestLabels", &arg_bestLabels)) {
        return false;
    }

    cv::TermCriteria arg_criteria;
    if (!call->input(3, "criteria", &arg_criteria)) {
        return false;
    }

    int arg_attempts;
    if (!call->input(4, "attempts", &arg_attempts)) {
        return false;
    }

    int arg_flags;
    if (!call->input(5, "flags", &arg_flags)) {
        return false;
    }

    cv::Mat arg_centers = Mat();
    if (!call->output(6, "centers", &arg_centers)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::kmeans(arg_data, arg_K, arg_bestLabels, arg_criteria, arg_attempts, arg_flags, arg_centers);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_bestLabels, 2), call->value(arg_centers, 6) });
    return true;
}

// cv.kmeans: its variants in their order.
js::Value fn_kmeans(js::Args args) {
    cvjs::Call call(args, "kmeans");
    js::Value result;
    if (kmeans_0(&call, &result)) {
        return result;
    }

    return call.refused("  kmeans(data, K, bestLabels, criteria, attempts, flags[, centers]) -> retval, bestLabels, centers");
}

// createLineSegmentDetector([refine[, scale[, sigma_scale[, quant[, ang_th[, log_eps[, density_th[, n_bins]]]]]]]]) -> retval
bool createLineSegmentDetector_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 0 to 8
    if (!call->hasArguments(0, 8)) {
        return false;
    }

    int arg_refine = LSD_REFINE_STD;
    if (!call->optional(0, "refine", &arg_refine)) {
        return false;
    }

    double arg_scale = 0.8;
    if (!call->optional(1, "scale", &arg_scale)) {
        return false;
    }

    double arg_sigma_scale = 0.6;
    if (!call->optional(2, "sigma_scale", &arg_sigma_scale)) {
        return false;
    }

    double arg_quant = 2.0;
    if (!call->optional(3, "quant", &arg_quant)) {
        return false;
    }

    double arg_ang_th = 22.5;
    if (!call->optional(4, "ang_th", &arg_ang_th)) {
        return false;
    }

    double arg_log_eps = 0;
    if (!call->optional(5, "log_eps", &arg_log_eps)) {
        return false;
    }

    double arg_density_th = 0.7;
    if (!call->optional(6, "density_th", &arg_density_th)) {
        return false;
    }

    int arg_n_bins = 1024;
    if (!call->optional(7, "n_bins", &arg_n_bins)) {
        return false;
    }

    cv::Ptr<cv::LineSegmentDetector> retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Ptr<cv::LineSegmentDetector>)cv::createLineSegmentDetector(arg_refine, arg_scale, arg_sigma_scale, arg_quant, arg_ang_th, arg_log_eps, arg_density_th, arg_n_bins);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ wrapObject<jscv::LineSegmentDetector>(call, retval) });
    return true;
}

// cv.createLineSegmentDetector: its variants in their order.
js::Value fn_createLineSegmentDetector(js::Args args) {
    cvjs::Call call(args, "createLineSegmentDetector");
    js::Value result;
    if (createLineSegmentDetector_0(&call, &result)) {
        return result;
    }

    return call.refused("  createLineSegmentDetector([refine[, scale[, sigma_scale[, quant[, ang_th[, log_eps[, density_th[, n_bins]]]]]]]]) -> retval");
}

// getGaussianKernel(ksize, sigma[, ktype]) -> retval
bool getGaussianKernel_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    int arg_ksize;
    if (!call->input(0, "ksize", &arg_ksize)) {
        return false;
    }

    double arg_sigma;
    if (!call->input(1, "sigma", &arg_sigma)) {
        return false;
    }

    int arg_ktype = CV_64F;
    if (!call->optional(2, "ktype", &arg_ktype)) {
        return false;
    }

    cv::Mat retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Mat)cv::getGaussianKernel(arg_ksize, arg_sigma, arg_ktype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.getGaussianKernel: its variants in their order.
js::Value fn_getGaussianKernel(js::Args args) {
    cvjs::Call call(args, "getGaussianKernel");
    js::Value result;
    if (getGaussianKernel_0(&call, &result)) {
        return result;
    }

    return call.refused("  getGaussianKernel(ksize, sigma[, ktype]) -> retval");
}

// getDerivKernels(dx, dy, ksize[, kx[, ky[, normalize[, ktype]]]]) -> kx, ky
bool getDerivKernels_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 7
    if (!call->hasArguments(3, 7)) {
        return false;
    }

    int arg_dx;
    if (!call->input(0, "dx", &arg_dx)) {
        return false;
    }

    int arg_dy;
    if (!call->input(1, "dy", &arg_dy)) {
        return false;
    }

    int arg_ksize;
    if (!call->input(2, "ksize", &arg_ksize)) {
        return false;
    }

    cv::Mat arg_kx;
    if (!call->output(3, "kx", &arg_kx)) {
        return false;
    }

    cv::Mat arg_ky;
    if (!call->output(4, "ky", &arg_ky)) {
        return false;
    }

    bool arg_normalize = false;
    if (!call->optional(5, "normalize", &arg_normalize)) {
        return false;
    }

    int arg_ktype = CV_32F;
    if (!call->optional(6, "ktype", &arg_ktype)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::getDerivKernels(arg_kx, arg_ky, arg_dx, arg_dy, arg_ksize, arg_normalize, arg_ktype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_kx, 3), call->value(arg_ky, 4) });
    return true;
}

// cv.getDerivKernels: its variants in their order.
js::Value fn_getDerivKernels(js::Args args) {
    cvjs::Call call(args, "getDerivKernels");
    js::Value result;
    if (getDerivKernels_0(&call, &result)) {
        return result;
    }

    return call.refused("  getDerivKernels(dx, dy, ksize[, kx[, ky[, normalize[, ktype]]]]) -> kx, ky");
}

// getGaborKernel(ksize, sigma, theta, lambd, gamma[, psi[, ktype]]) -> retval
bool getGaborKernel_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 5 to 7
    if (!call->hasArguments(5, 7)) {
        return false;
    }

    cv::Size arg_ksize;
    if (!call->input(0, "ksize", &arg_ksize)) {
        return false;
    }

    double arg_sigma;
    if (!call->input(1, "sigma", &arg_sigma)) {
        return false;
    }

    double arg_theta;
    if (!call->input(2, "theta", &arg_theta)) {
        return false;
    }

    double arg_lambd;
    if (!call->input(3, "lambd", &arg_lambd)) {
        return false;
    }

    double arg_gamma;
    if (!call->input(4, "gamma", &arg_gamma)) {
        return false;
    }

    double arg_psi = CV_PI*0.5;
    if (!call->optional(5, "psi", &arg_psi)) {
        return false;
    }

    int arg_ktype = CV_64F;
    if (!call->optional(6, "ktype", &arg_ktype)) {
        return false;
    }

    cv::Mat retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Mat)cv::getGaborKernel(arg_ksize, arg_sigma, arg_theta, arg_lambd, arg_gamma, arg_psi, arg_ktype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.getGaborKernel: its variants in their order.
js::Value fn_getGaborKernel(js::Args args) {
    cvjs::Call call(args, "getGaborKernel");
    js::Value result;
    if (getGaborKernel_0(&call, &result)) {
        return result;
    }

    return call.refused("  getGaborKernel(ksize, sigma, theta, lambd, gamma[, psi[, ktype]]) -> retval");
}

// getStructuringElement(shape, ksize[, anchor]) -> retval
bool getStructuringElement_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    int arg_shape;
    if (!call->input(0, "shape", &arg_shape)) {
        return false;
    }

    cv::Size arg_ksize;
    if (!call->input(1, "ksize", &arg_ksize)) {
        return false;
    }

    cv::Point arg_anchor = Point(-1,-1);
    if (!call->optional(2, "anchor", &arg_anchor)) {
        return false;
    }

    cv::Mat retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Mat)cv::getStructuringElement(arg_shape, arg_ksize, arg_anchor);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.getStructuringElement: its variants in their order.
js::Value fn_getStructuringElement(js::Args args) {
    cvjs::Call call(args, "getStructuringElement");
    js::Value result;
    if (getStructuringElement_0(&call, &result)) {
        return result;
    }

    return call.refused("  getStructuringElement(shape, ksize[, anchor]) -> retval");
}

// medianBlur(src, ksize[, dst]) -> dst
bool medianBlur_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_ksize;
    if (!call->input(1, "ksize", &arg_ksize)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::medianBlur(arg_src, arg_dst, arg_ksize);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.medianBlur: its variants in their order.
js::Value fn_medianBlur(js::Args args) {
    cvjs::Call call(args, "medianBlur");
    js::Value result;
    if (medianBlur_0(&call, &result)) {
        return result;
    }

    return call.refused("  medianBlur(src, ksize[, dst]) -> dst");
}

// GaussianBlur(src, ksize, sigmaX[, dst[, sigmaY[, borderType[, hint]]]]) -> dst
bool GaussianBlur_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 7
    if (!call->hasArguments(3, 7)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Size arg_ksize;
    if (!call->input(1, "ksize", &arg_ksize)) {
        return false;
    }

    double arg_sigmaX;
    if (!call->input(2, "sigmaX", &arg_sigmaX)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    double arg_sigmaY = 0;
    if (!call->optional(4, "sigmaY", &arg_sigmaY)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(5, "borderType", &arg_borderType)) {
        return false;
    }

    int arg_hint = cv::ALGO_HINT_DEFAULT;
    if (!call->optional(6, "hint", &arg_hint)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::GaussianBlur(arg_src, arg_dst, arg_ksize, arg_sigmaX, arg_sigmaY, arg_borderType, (cv::AlgorithmHint)arg_hint);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.GaussianBlur: its variants in their order.
js::Value fn_GaussianBlur(js::Args args) {
    cvjs::Call call(args, "GaussianBlur");
    js::Value result;
    if (GaussianBlur_0(&call, &result)) {
        return result;
    }

    return call.refused("  GaussianBlur(src, ksize, sigmaX[, dst[, sigmaY[, borderType[, hint]]]]) -> dst");
}

// bilateralFilter(src, d, sigmaColor, sigmaSpace[, dst[, borderType]]) -> dst
bool bilateralFilter_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 6
    if (!call->hasArguments(4, 6)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_d;
    if (!call->input(1, "d", &arg_d)) {
        return false;
    }

    double arg_sigmaColor;
    if (!call->input(2, "sigmaColor", &arg_sigmaColor)) {
        return false;
    }

    double arg_sigmaSpace;
    if (!call->input(3, "sigmaSpace", &arg_sigmaSpace)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(4, "dst", &arg_dst)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(5, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::bilateralFilter(arg_src, arg_dst, arg_d, arg_sigmaColor, arg_sigmaSpace, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 4) });
    return true;
}

// cv.bilateralFilter: its variants in their order.
js::Value fn_bilateralFilter(js::Args args) {
    cvjs::Call call(args, "bilateralFilter");
    js::Value result;
    if (bilateralFilter_0(&call, &result)) {
        return result;
    }

    return call.refused("  bilateralFilter(src, d, sigmaColor, sigmaSpace[, dst[, borderType]]) -> dst");
}

// boxFilter(src, ddepth, ksize[, dst[, anchor[, normalize[, borderType]]]]) -> dst
bool boxFilter_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 7
    if (!call->hasArguments(3, 7)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_ddepth;
    if (!call->input(1, "ddepth", &arg_ddepth)) {
        return false;
    }

    cv::Size arg_ksize;
    if (!call->input(2, "ksize", &arg_ksize)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    cv::Point arg_anchor = Point(-1,-1);
    if (!call->optional(4, "anchor", &arg_anchor)) {
        return false;
    }

    bool arg_normalize = true;
    if (!call->optional(5, "normalize", &arg_normalize)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(6, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::boxFilter(arg_src, arg_dst, arg_ddepth, arg_ksize, arg_anchor, arg_normalize, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.boxFilter: its variants in their order.
js::Value fn_boxFilter(js::Args args) {
    cvjs::Call call(args, "boxFilter");
    js::Value result;
    if (boxFilter_0(&call, &result)) {
        return result;
    }

    return call.refused("  boxFilter(src, ddepth, ksize[, dst[, anchor[, normalize[, borderType]]]]) -> dst");
}

// sqrBoxFilter(src, ddepth, ksize[, dst[, anchor[, normalize[, borderType]]]]) -> dst
bool sqrBoxFilter_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 7
    if (!call->hasArguments(3, 7)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_ddepth;
    if (!call->input(1, "ddepth", &arg_ddepth)) {
        return false;
    }

    cv::Size arg_ksize;
    if (!call->input(2, "ksize", &arg_ksize)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    cv::Point arg_anchor = Point(-1, -1);
    if (!call->optional(4, "anchor", &arg_anchor)) {
        return false;
    }

    bool arg_normalize = true;
    if (!call->optional(5, "normalize", &arg_normalize)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(6, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::sqrBoxFilter(arg_src, arg_dst, arg_ddepth, arg_ksize, arg_anchor, arg_normalize, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.sqrBoxFilter: its variants in their order.
js::Value fn_sqrBoxFilter(js::Args args) {
    cvjs::Call call(args, "sqrBoxFilter");
    js::Value result;
    if (sqrBoxFilter_0(&call, &result)) {
        return result;
    }

    return call.refused("  sqrBoxFilter(src, ddepth, ksize[, dst[, anchor[, normalize[, borderType]]]]) -> dst");
}

// blur(src, ksize[, dst[, anchor[, borderType]]]) -> dst
bool blur_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 5
    if (!call->hasArguments(2, 5)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Size arg_ksize;
    if (!call->input(1, "ksize", &arg_ksize)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    cv::Point arg_anchor = Point(-1,-1);
    if (!call->optional(3, "anchor", &arg_anchor)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(4, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::blur(arg_src, arg_dst, arg_ksize, arg_anchor, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.blur: its variants in their order.
js::Value fn_blur(js::Args args) {
    cvjs::Call call(args, "blur");
    js::Value result;
    if (blur_0(&call, &result)) {
        return result;
    }

    return call.refused("  blur(src, ksize[, dst[, anchor[, borderType]]]) -> dst");
}

// stackBlur(src, ksize[, dst]) -> dst
bool stackBlur_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Size arg_ksize;
    if (!call->input(1, "ksize", &arg_ksize)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::stackBlur(arg_src, arg_dst, arg_ksize);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.stackBlur: its variants in their order.
js::Value fn_stackBlur(js::Args args) {
    cvjs::Call call(args, "stackBlur");
    js::Value result;
    if (stackBlur_0(&call, &result)) {
        return result;
    }

    return call.refused("  stackBlur(src, ksize[, dst]) -> dst");
}

// filter2D(src, ddepth, kernel[, dst[, anchor[, delta[, borderType]]]]) -> dst
bool filter2D_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 7
    if (!call->hasArguments(3, 7)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_ddepth;
    if (!call->input(1, "ddepth", &arg_ddepth)) {
        return false;
    }

    cv::Mat arg_kernel;
    if (!call->input(2, "kernel", &arg_kernel)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    cv::Point arg_anchor = Point(-1,-1);
    if (!call->optional(4, "anchor", &arg_anchor)) {
        return false;
    }

    double arg_delta = 0;
    if (!call->optional(5, "delta", &arg_delta)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(6, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::filter2D(arg_src, arg_dst, arg_ddepth, arg_kernel, arg_anchor, arg_delta, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.filter2D: its variants in their order.
js::Value fn_filter2D(js::Args args) {
    cvjs::Call call(args, "filter2D");
    js::Value result;
    if (filter2D_0(&call, &result)) {
        return result;
    }

    return call.refused("  filter2D(src, ddepth, kernel[, dst[, anchor[, delta[, borderType]]]]) -> dst");
}

// sepFilter2D(src, ddepth, kernelX, kernelY[, dst[, anchor[, delta[, borderType]]]]) -> dst
bool sepFilter2D_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 8
    if (!call->hasArguments(4, 8)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_ddepth;
    if (!call->input(1, "ddepth", &arg_ddepth)) {
        return false;
    }

    cv::Mat arg_kernelX;
    if (!call->input(2, "kernelX", &arg_kernelX)) {
        return false;
    }

    cv::Mat arg_kernelY;
    if (!call->input(3, "kernelY", &arg_kernelY)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(4, "dst", &arg_dst)) {
        return false;
    }

    cv::Point arg_anchor = Point(-1,-1);
    if (!call->optional(5, "anchor", &arg_anchor)) {
        return false;
    }

    double arg_delta = 0;
    if (!call->optional(6, "delta", &arg_delta)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(7, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::sepFilter2D(arg_src, arg_dst, arg_ddepth, arg_kernelX, arg_kernelY, arg_anchor, arg_delta, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 4) });
    return true;
}

// cv.sepFilter2D: its variants in their order.
js::Value fn_sepFilter2D(js::Args args) {
    cvjs::Call call(args, "sepFilter2D");
    js::Value result;
    if (sepFilter2D_0(&call, &result)) {
        return result;
    }

    return call.refused("  sepFilter2D(src, ddepth, kernelX, kernelY[, dst[, anchor[, delta[, borderType]]]]) -> dst");
}

// Sobel(src, ddepth, dx, dy[, dst[, ksize[, scale[, delta[, borderType]]]]]) -> dst
bool Sobel_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 9
    if (!call->hasArguments(4, 9)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_ddepth;
    if (!call->input(1, "ddepth", &arg_ddepth)) {
        return false;
    }

    int arg_dx;
    if (!call->input(2, "dx", &arg_dx)) {
        return false;
    }

    int arg_dy;
    if (!call->input(3, "dy", &arg_dy)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(4, "dst", &arg_dst)) {
        return false;
    }

    int arg_ksize = 3;
    if (!call->optional(5, "ksize", &arg_ksize)) {
        return false;
    }

    double arg_scale = 1;
    if (!call->optional(6, "scale", &arg_scale)) {
        return false;
    }

    double arg_delta = 0;
    if (!call->optional(7, "delta", &arg_delta)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(8, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::Sobel(arg_src, arg_dst, arg_ddepth, arg_dx, arg_dy, arg_ksize, arg_scale, arg_delta, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 4) });
    return true;
}

// cv.Sobel: its variants in their order.
js::Value fn_Sobel(js::Args args) {
    cvjs::Call call(args, "Sobel");
    js::Value result;
    if (Sobel_0(&call, &result)) {
        return result;
    }

    return call.refused("  Sobel(src, ddepth, dx, dy[, dst[, ksize[, scale[, delta[, borderType]]]]]) -> dst");
}

// spatialGradient(src[, dx[, dy[, ksize[, borderType]]]]) -> dx, dy
bool spatialGradient_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 5
    if (!call->hasArguments(1, 5)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dx;
    if (!call->output(1, "dx", &arg_dx)) {
        return false;
    }

    cv::Mat arg_dy;
    if (!call->output(2, "dy", &arg_dy)) {
        return false;
    }

    int arg_ksize = 3;
    if (!call->optional(3, "ksize", &arg_ksize)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(4, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::spatialGradient(arg_src, arg_dx, arg_dy, arg_ksize, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dx, 1), call->value(arg_dy, 2) });
    return true;
}

// cv.spatialGradient: its variants in their order.
js::Value fn_spatialGradient(js::Args args) {
    cvjs::Call call(args, "spatialGradient");
    js::Value result;
    if (spatialGradient_0(&call, &result)) {
        return result;
    }

    return call.refused("  spatialGradient(src[, dx[, dy[, ksize[, borderType]]]]) -> dx, dy");
}

// Scharr(src, ddepth, dx, dy[, dst[, scale[, delta[, borderType]]]]) -> dst
bool Scharr_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 8
    if (!call->hasArguments(4, 8)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_ddepth;
    if (!call->input(1, "ddepth", &arg_ddepth)) {
        return false;
    }

    int arg_dx;
    if (!call->input(2, "dx", &arg_dx)) {
        return false;
    }

    int arg_dy;
    if (!call->input(3, "dy", &arg_dy)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(4, "dst", &arg_dst)) {
        return false;
    }

    double arg_scale = 1;
    if (!call->optional(5, "scale", &arg_scale)) {
        return false;
    }

    double arg_delta = 0;
    if (!call->optional(6, "delta", &arg_delta)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(7, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::Scharr(arg_src, arg_dst, arg_ddepth, arg_dx, arg_dy, arg_scale, arg_delta, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 4) });
    return true;
}

// cv.Scharr: its variants in their order.
js::Value fn_Scharr(js::Args args) {
    cvjs::Call call(args, "Scharr");
    js::Value result;
    if (Scharr_0(&call, &result)) {
        return result;
    }

    return call.refused("  Scharr(src, ddepth, dx, dy[, dst[, scale[, delta[, borderType]]]]) -> dst");
}

// Laplacian(src, ddepth[, dst[, ksize[, scale[, delta[, borderType]]]]]) -> dst
bool Laplacian_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 7
    if (!call->hasArguments(2, 7)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_ddepth;
    if (!call->input(1, "ddepth", &arg_ddepth)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    int arg_ksize = 1;
    if (!call->optional(3, "ksize", &arg_ksize)) {
        return false;
    }

    double arg_scale = 1;
    if (!call->optional(4, "scale", &arg_scale)) {
        return false;
    }

    double arg_delta = 0;
    if (!call->optional(5, "delta", &arg_delta)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(6, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::Laplacian(arg_src, arg_dst, arg_ddepth, arg_ksize, arg_scale, arg_delta, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.Laplacian: its variants in their order.
js::Value fn_Laplacian(js::Args args) {
    cvjs::Call call(args, "Laplacian");
    js::Value result;
    if (Laplacian_0(&call, &result)) {
        return result;
    }

    return call.refused("  Laplacian(src, ddepth[, dst[, ksize[, scale[, delta[, borderType]]]]]) -> dst");
}

// Canny(image, threshold1, threshold2[, edges[, apertureSize[, L2gradient]]]) -> edges
bool Canny_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 6
    if (!call->hasArguments(3, 6)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    double arg_threshold1;
    if (!call->input(1, "threshold1", &arg_threshold1)) {
        return false;
    }

    double arg_threshold2;
    if (!call->input(2, "threshold2", &arg_threshold2)) {
        return false;
    }

    cv::Mat arg_edges;
    if (!call->output(3, "edges", &arg_edges)) {
        return false;
    }

    int arg_apertureSize = 3;
    if (!call->optional(4, "apertureSize", &arg_apertureSize)) {
        return false;
    }

    bool arg_L2gradient = false;
    if (!call->optional(5, "L2gradient", &arg_L2gradient)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::Canny(arg_image, arg_edges, arg_threshold1, arg_threshold2, arg_apertureSize, arg_L2gradient);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_edges, 3) });
    return true;
}

// Canny(dx, dy, threshold1, threshold2[, edges[, L2gradient]]) -> edges
bool Canny_1(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 6
    if (!call->hasArguments(4, 6)) {
        return false;
    }

    cv::Mat arg_dx;
    if (!call->input(0, "dx", &arg_dx)) {
        return false;
    }

    cv::Mat arg_dy;
    if (!call->input(1, "dy", &arg_dy)) {
        return false;
    }

    double arg_threshold1;
    if (!call->input(2, "threshold1", &arg_threshold1)) {
        return false;
    }

    double arg_threshold2;
    if (!call->input(3, "threshold2", &arg_threshold2)) {
        return false;
    }

    cv::Mat arg_edges;
    if (!call->output(4, "edges", &arg_edges)) {
        return false;
    }

    bool arg_L2gradient = false;
    if (!call->optional(5, "L2gradient", &arg_L2gradient)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::Canny(arg_dx, arg_dy, arg_edges, arg_threshold1, arg_threshold2, arg_L2gradient);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_edges, 4) });
    return true;
}

// cv.Canny: its variants in their order.
js::Value fn_Canny(js::Args args) {
    cvjs::Call call(args, "Canny");
    js::Value result;
    if (Canny_0(&call, &result)) {
        return result;
    }

    if (Canny_1(&call, &result)) {
        return result;
    }

    return call.refused("  Canny(image, threshold1, threshold2[, edges[, apertureSize[, L2gradient]]]) -> edges\n  Canny(dx, dy, threshold1, threshold2[, edges[, L2gradient]]) -> edges");
}

// cornerMinEigenVal(src, blockSize[, dst[, ksize[, borderType]]]) -> dst
bool cornerMinEigenVal_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 5
    if (!call->hasArguments(2, 5)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_blockSize;
    if (!call->input(1, "blockSize", &arg_blockSize)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    int arg_ksize = 3;
    if (!call->optional(3, "ksize", &arg_ksize)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(4, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::cornerMinEigenVal(arg_src, arg_dst, arg_blockSize, arg_ksize, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.cornerMinEigenVal: its variants in their order.
js::Value fn_cornerMinEigenVal(js::Args args) {
    cvjs::Call call(args, "cornerMinEigenVal");
    js::Value result;
    if (cornerMinEigenVal_0(&call, &result)) {
        return result;
    }

    return call.refused("  cornerMinEigenVal(src, blockSize[, dst[, ksize[, borderType]]]) -> dst");
}

// cornerHarris(src, blockSize, ksize, k[, dst[, borderType]]) -> dst
bool cornerHarris_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 6
    if (!call->hasArguments(4, 6)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_blockSize;
    if (!call->input(1, "blockSize", &arg_blockSize)) {
        return false;
    }

    int arg_ksize;
    if (!call->input(2, "ksize", &arg_ksize)) {
        return false;
    }

    double arg_k;
    if (!call->input(3, "k", &arg_k)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(4, "dst", &arg_dst)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(5, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::cornerHarris(arg_src, arg_dst, arg_blockSize, arg_ksize, arg_k, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 4) });
    return true;
}

// cv.cornerHarris: its variants in their order.
js::Value fn_cornerHarris(js::Args args) {
    cvjs::Call call(args, "cornerHarris");
    js::Value result;
    if (cornerHarris_0(&call, &result)) {
        return result;
    }

    return call.refused("  cornerHarris(src, blockSize, ksize, k[, dst[, borderType]]) -> dst");
}

// cornerEigenValsAndVecs(src, blockSize, ksize[, dst[, borderType]]) -> dst
bool cornerEigenValsAndVecs_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 5
    if (!call->hasArguments(3, 5)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_blockSize;
    if (!call->input(1, "blockSize", &arg_blockSize)) {
        return false;
    }

    int arg_ksize;
    if (!call->input(2, "ksize", &arg_ksize)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(4, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::cornerEigenValsAndVecs(arg_src, arg_dst, arg_blockSize, arg_ksize, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.cornerEigenValsAndVecs: its variants in their order.
js::Value fn_cornerEigenValsAndVecs(js::Args args) {
    cvjs::Call call(args, "cornerEigenValsAndVecs");
    js::Value result;
    if (cornerEigenValsAndVecs_0(&call, &result)) {
        return result;
    }

    return call.refused("  cornerEigenValsAndVecs(src, blockSize, ksize[, dst[, borderType]]) -> dst");
}

// preCornerDetect(src, ksize[, dst[, borderType]]) -> dst
bool preCornerDetect_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 4
    if (!call->hasArguments(2, 4)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_ksize;
    if (!call->input(1, "ksize", &arg_ksize)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(3, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::preCornerDetect(arg_src, arg_dst, arg_ksize, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.preCornerDetect: its variants in their order.
js::Value fn_preCornerDetect(js::Args args) {
    cvjs::Call call(args, "preCornerDetect");
    js::Value result;
    if (preCornerDetect_0(&call, &result)) {
        return result;
    }

    return call.refused("  preCornerDetect(src, ksize[, dst[, borderType]]) -> dst");
}

// cornerSubPix(image, corners, winSize, zeroZone, criteria) -> corners
bool cornerSubPix_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 5 to 5
    if (!call->hasArguments(5, 5)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    cv::Mat arg_corners;
    if (!call->input(1, "corners", &arg_corners)) {
        return false;
    }

    cv::Size arg_winSize;
    if (!call->input(2, "winSize", &arg_winSize)) {
        return false;
    }

    cv::Size arg_zeroZone;
    if (!call->input(3, "zeroZone", &arg_zeroZone)) {
        return false;
    }

    cv::TermCriteria arg_criteria;
    if (!call->input(4, "criteria", &arg_criteria)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::cornerSubPix(arg_image, arg_corners, arg_winSize, arg_zeroZone, arg_criteria);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_corners, 1) });
    return true;
}

// cv.cornerSubPix: its variants in their order.
js::Value fn_cornerSubPix(js::Args args) {
    cvjs::Call call(args, "cornerSubPix");
    js::Value result;
    if (cornerSubPix_0(&call, &result)) {
        return result;
    }

    return call.refused("  cornerSubPix(image, corners, winSize, zeroZone, criteria) -> corners");
}

// goodFeaturesToTrack(image, maxCorners, qualityLevel, minDistance[, corners[, mask[, blockSize[, useHarrisDetector[, k]]]]]) -> corners
bool goodFeaturesToTrack_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 9
    if (!call->hasArguments(4, 9)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    int arg_maxCorners;
    if (!call->input(1, "maxCorners", &arg_maxCorners)) {
        return false;
    }

    double arg_qualityLevel;
    if (!call->input(2, "qualityLevel", &arg_qualityLevel)) {
        return false;
    }

    double arg_minDistance;
    if (!call->input(3, "minDistance", &arg_minDistance)) {
        return false;
    }

    cv::Mat arg_corners;
    if (!call->output(4, "corners", &arg_corners)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(5, "mask", &arg_mask)) {
        return false;
    }

    int arg_blockSize = 3;
    if (!call->optional(6, "blockSize", &arg_blockSize)) {
        return false;
    }

    bool arg_useHarrisDetector = false;
    if (!call->optional(7, "useHarrisDetector", &arg_useHarrisDetector)) {
        return false;
    }

    double arg_k = 0.04;
    if (!call->optional(8, "k", &arg_k)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::goodFeaturesToTrack(arg_image, arg_corners, arg_maxCorners, arg_qualityLevel, arg_minDistance, arg_mask, arg_blockSize, arg_useHarrisDetector, arg_k);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_corners, 4) });
    return true;
}

// goodFeaturesToTrack(image, maxCorners, qualityLevel, minDistance, mask, blockSize, gradientSize[, corners[, useHarrisDetector[, k]]]) -> corners
bool goodFeaturesToTrack_1(cvjs::Call *call, js::Value *result) {
    // its arguments: 7 to 10
    if (!call->hasArguments(7, 10)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    int arg_maxCorners;
    if (!call->input(1, "maxCorners", &arg_maxCorners)) {
        return false;
    }

    double arg_qualityLevel;
    if (!call->input(2, "qualityLevel", &arg_qualityLevel)) {
        return false;
    }

    double arg_minDistance;
    if (!call->input(3, "minDistance", &arg_minDistance)) {
        return false;
    }

    cv::Mat arg_mask;
    if (!call->input(4, "mask", &arg_mask)) {
        return false;
    }

    int arg_blockSize;
    if (!call->input(5, "blockSize", &arg_blockSize)) {
        return false;
    }

    int arg_gradientSize;
    if (!call->input(6, "gradientSize", &arg_gradientSize)) {
        return false;
    }

    cv::Mat arg_corners;
    if (!call->output(7, "corners", &arg_corners)) {
        return false;
    }

    bool arg_useHarrisDetector = false;
    if (!call->optional(8, "useHarrisDetector", &arg_useHarrisDetector)) {
        return false;
    }

    double arg_k = 0.04;
    if (!call->optional(9, "k", &arg_k)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::goodFeaturesToTrack(arg_image, arg_corners, arg_maxCorners, arg_qualityLevel, arg_minDistance, arg_mask, arg_blockSize, arg_gradientSize, arg_useHarrisDetector, arg_k);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_corners, 7) });
    return true;
}

// cv.goodFeaturesToTrack: its variants in their order.
js::Value fn_goodFeaturesToTrack(js::Args args) {
    cvjs::Call call(args, "goodFeaturesToTrack");
    js::Value result;
    if (goodFeaturesToTrack_0(&call, &result)) {
        return result;
    }

    if (goodFeaturesToTrack_1(&call, &result)) {
        return result;
    }

    return call.refused("  goodFeaturesToTrack(image, maxCorners, qualityLevel, minDistance[, corners[, mask[, blockSize[, useHarrisDetector[, k]]]]]) -> corners\n  goodFeaturesToTrack(image, maxCorners, qualityLevel, minDistance, mask, blockSize, gradientSize[, corners[, useHarrisDetector[, k]]]) -> corners");
}

// goodFeaturesToTrackWithQuality(image, maxCorners, qualityLevel, minDistance, mask[, corners[, cornersQuality[, blockSize[, gradientSize[, useHarrisDetector[, k]]]]]]) -> corners, cornersQuality
bool goodFeaturesToTrackWithQuality_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 5 to 11
    if (!call->hasArguments(5, 11)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    int arg_maxCorners;
    if (!call->input(1, "maxCorners", &arg_maxCorners)) {
        return false;
    }

    double arg_qualityLevel;
    if (!call->input(2, "qualityLevel", &arg_qualityLevel)) {
        return false;
    }

    double arg_minDistance;
    if (!call->input(3, "minDistance", &arg_minDistance)) {
        return false;
    }

    cv::Mat arg_mask;
    if (!call->input(4, "mask", &arg_mask)) {
        return false;
    }

    cv::Mat arg_corners;
    if (!call->output(5, "corners", &arg_corners)) {
        return false;
    }

    cv::Mat arg_cornersQuality;
    if (!call->output(6, "cornersQuality", &arg_cornersQuality)) {
        return false;
    }

    int arg_blockSize = 3;
    if (!call->optional(7, "blockSize", &arg_blockSize)) {
        return false;
    }

    int arg_gradientSize = 3;
    if (!call->optional(8, "gradientSize", &arg_gradientSize)) {
        return false;
    }

    bool arg_useHarrisDetector = false;
    if (!call->optional(9, "useHarrisDetector", &arg_useHarrisDetector)) {
        return false;
    }

    double arg_k = 0.04;
    if (!call->optional(10, "k", &arg_k)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::goodFeaturesToTrack(arg_image, arg_corners, arg_maxCorners, arg_qualityLevel, arg_minDistance, arg_mask, arg_cornersQuality, arg_blockSize, arg_gradientSize, arg_useHarrisDetector, arg_k);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_corners, 5), call->value(arg_cornersQuality, 6) });
    return true;
}

// cv.goodFeaturesToTrackWithQuality: its variants in their order.
js::Value fn_goodFeaturesToTrackWithQuality(js::Args args) {
    cvjs::Call call(args, "goodFeaturesToTrackWithQuality");
    js::Value result;
    if (goodFeaturesToTrackWithQuality_0(&call, &result)) {
        return result;
    }

    return call.refused("  goodFeaturesToTrackWithQuality(image, maxCorners, qualityLevel, minDistance, mask[, corners[, cornersQuality[, blockSize[, gradientSize[, useHarrisDetector[, k]]]]]]) -> corners, cornersQuality");
}

// HoughLines(image, rho, theta, threshold[, lines[, srn[, stn[, min_theta[, max_theta[, use_edgeval]]]]]]) -> lines
bool HoughLines_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 10
    if (!call->hasArguments(4, 10)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    double arg_rho;
    if (!call->input(1, "rho", &arg_rho)) {
        return false;
    }

    double arg_theta;
    if (!call->input(2, "theta", &arg_theta)) {
        return false;
    }

    int arg_threshold;
    if (!call->input(3, "threshold", &arg_threshold)) {
        return false;
    }

    cv::Mat arg_lines;
    if (!call->output(4, "lines", &arg_lines)) {
        return false;
    }

    double arg_srn = 0;
    if (!call->optional(5, "srn", &arg_srn)) {
        return false;
    }

    double arg_stn = 0;
    if (!call->optional(6, "stn", &arg_stn)) {
        return false;
    }

    double arg_min_theta = 0;
    if (!call->optional(7, "min_theta", &arg_min_theta)) {
        return false;
    }

    double arg_max_theta = CV_PI;
    if (!call->optional(8, "max_theta", &arg_max_theta)) {
        return false;
    }

    bool arg_use_edgeval = false;
    if (!call->optional(9, "use_edgeval", &arg_use_edgeval)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::HoughLines(arg_image, arg_lines, arg_rho, arg_theta, arg_threshold, arg_srn, arg_stn, arg_min_theta, arg_max_theta, arg_use_edgeval);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_lines, 4) });
    return true;
}

// cv.HoughLines: its variants in their order.
js::Value fn_HoughLines(js::Args args) {
    cvjs::Call call(args, "HoughLines");
    js::Value result;
    if (HoughLines_0(&call, &result)) {
        return result;
    }

    return call.refused("  HoughLines(image, rho, theta, threshold[, lines[, srn[, stn[, min_theta[, max_theta[, use_edgeval]]]]]]) -> lines");
}

// HoughLinesP(image, rho, theta, threshold[, lines[, minLineLength[, maxLineGap]]]) -> lines
bool HoughLinesP_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 7
    if (!call->hasArguments(4, 7)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    double arg_rho;
    if (!call->input(1, "rho", &arg_rho)) {
        return false;
    }

    double arg_theta;
    if (!call->input(2, "theta", &arg_theta)) {
        return false;
    }

    int arg_threshold;
    if (!call->input(3, "threshold", &arg_threshold)) {
        return false;
    }

    cv::Mat arg_lines;
    if (!call->output(4, "lines", &arg_lines)) {
        return false;
    }

    double arg_minLineLength = 0;
    if (!call->optional(5, "minLineLength", &arg_minLineLength)) {
        return false;
    }

    double arg_maxLineGap = 0;
    if (!call->optional(6, "maxLineGap", &arg_maxLineGap)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::HoughLinesP(arg_image, arg_lines, arg_rho, arg_theta, arg_threshold, arg_minLineLength, arg_maxLineGap);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_lines, 4) });
    return true;
}

// cv.HoughLinesP: its variants in their order.
js::Value fn_HoughLinesP(js::Args args) {
    cvjs::Call call(args, "HoughLinesP");
    js::Value result;
    if (HoughLinesP_0(&call, &result)) {
        return result;
    }

    return call.refused("  HoughLinesP(image, rho, theta, threshold[, lines[, minLineLength[, maxLineGap]]]) -> lines");
}

// HoughLinesPointSet(point, lines_max, threshold, min_rho, max_rho, rho_step, min_theta, max_theta, theta_step[, lines]) -> lines
bool HoughLinesPointSet_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 9 to 10
    if (!call->hasArguments(9, 10)) {
        return false;
    }

    cv::Mat arg_point;
    if (!call->input(0, "point", &arg_point)) {
        return false;
    }

    int arg_lines_max;
    if (!call->input(1, "lines_max", &arg_lines_max)) {
        return false;
    }

    int arg_threshold;
    if (!call->input(2, "threshold", &arg_threshold)) {
        return false;
    }

    double arg_min_rho;
    if (!call->input(3, "min_rho", &arg_min_rho)) {
        return false;
    }

    double arg_max_rho;
    if (!call->input(4, "max_rho", &arg_max_rho)) {
        return false;
    }

    double arg_rho_step;
    if (!call->input(5, "rho_step", &arg_rho_step)) {
        return false;
    }

    double arg_min_theta;
    if (!call->input(6, "min_theta", &arg_min_theta)) {
        return false;
    }

    double arg_max_theta;
    if (!call->input(7, "max_theta", &arg_max_theta)) {
        return false;
    }

    double arg_theta_step;
    if (!call->input(8, "theta_step", &arg_theta_step)) {
        return false;
    }

    cv::Mat arg_lines;
    if (!call->output(9, "lines", &arg_lines)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::HoughLinesPointSet(arg_point, arg_lines, arg_lines_max, arg_threshold, arg_min_rho, arg_max_rho, arg_rho_step, arg_min_theta, arg_max_theta, arg_theta_step);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_lines, 9) });
    return true;
}

// cv.HoughLinesPointSet: its variants in their order.
js::Value fn_HoughLinesPointSet(js::Args args) {
    cvjs::Call call(args, "HoughLinesPointSet");
    js::Value result;
    if (HoughLinesPointSet_0(&call, &result)) {
        return result;
    }

    return call.refused("  HoughLinesPointSet(point, lines_max, threshold, min_rho, max_rho, rho_step, min_theta, max_theta, theta_step[, lines]) -> lines");
}

// HoughCircles(image, method, dp, minDist[, circles[, param1[, param2[, minRadius[, maxRadius]]]]]) -> circles
bool HoughCircles_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 9
    if (!call->hasArguments(4, 9)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    int arg_method;
    if (!call->input(1, "method", &arg_method)) {
        return false;
    }

    double arg_dp;
    if (!call->input(2, "dp", &arg_dp)) {
        return false;
    }

    double arg_minDist;
    if (!call->input(3, "minDist", &arg_minDist)) {
        return false;
    }

    cv::Mat arg_circles;
    if (!call->output(4, "circles", &arg_circles)) {
        return false;
    }

    double arg_param1 = 100;
    if (!call->optional(5, "param1", &arg_param1)) {
        return false;
    }

    double arg_param2 = 100;
    if (!call->optional(6, "param2", &arg_param2)) {
        return false;
    }

    int arg_minRadius = 0;
    if (!call->optional(7, "minRadius", &arg_minRadius)) {
        return false;
    }

    int arg_maxRadius = 0;
    if (!call->optional(8, "maxRadius", &arg_maxRadius)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::HoughCircles(arg_image, arg_circles, arg_method, arg_dp, arg_minDist, arg_param1, arg_param2, arg_minRadius, arg_maxRadius);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_circles, 4) });
    return true;
}

// cv.HoughCircles: its variants in their order.
js::Value fn_HoughCircles(js::Args args) {
    cvjs::Call call(args, "HoughCircles");
    js::Value result;
    if (HoughCircles_0(&call, &result)) {
        return result;
    }

    return call.refused("  HoughCircles(image, method, dp, minDist[, circles[, param1[, param2[, minRadius[, maxRadius]]]]]) -> circles");
}

// erode(src, kernel[, dst[, anchor[, iterations[, borderType[, borderValue]]]]]) -> dst
bool erode_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 7
    if (!call->hasArguments(2, 7)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_kernel;
    if (!call->input(1, "kernel", &arg_kernel)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    cv::Point arg_anchor = Point(-1,-1);
    if (!call->optional(3, "anchor", &arg_anchor)) {
        return false;
    }

    int arg_iterations = 1;
    if (!call->optional(4, "iterations", &arg_iterations)) {
        return false;
    }

    int arg_borderType = BORDER_CONSTANT;
    if (!call->optional(5, "borderType", &arg_borderType)) {
        return false;
    }

    cv::Scalar arg_borderValue = morphologyDefaultBorderValue();
    if (!call->optional(6, "borderValue", &arg_borderValue)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::erode(arg_src, arg_dst, arg_kernel, arg_anchor, arg_iterations, arg_borderType, arg_borderValue);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.erode: its variants in their order.
js::Value fn_erode(js::Args args) {
    cvjs::Call call(args, "erode");
    js::Value result;
    if (erode_0(&call, &result)) {
        return result;
    }

    return call.refused("  erode(src, kernel[, dst[, anchor[, iterations[, borderType[, borderValue]]]]]) -> dst");
}

// dilate(src, kernel[, dst[, anchor[, iterations[, borderType[, borderValue]]]]]) -> dst
bool dilate_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 7
    if (!call->hasArguments(2, 7)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_kernel;
    if (!call->input(1, "kernel", &arg_kernel)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    cv::Point arg_anchor = Point(-1,-1);
    if (!call->optional(3, "anchor", &arg_anchor)) {
        return false;
    }

    int arg_iterations = 1;
    if (!call->optional(4, "iterations", &arg_iterations)) {
        return false;
    }

    int arg_borderType = BORDER_CONSTANT;
    if (!call->optional(5, "borderType", &arg_borderType)) {
        return false;
    }

    cv::Scalar arg_borderValue = morphologyDefaultBorderValue();
    if (!call->optional(6, "borderValue", &arg_borderValue)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::dilate(arg_src, arg_dst, arg_kernel, arg_anchor, arg_iterations, arg_borderType, arg_borderValue);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.dilate: its variants in their order.
js::Value fn_dilate(js::Args args) {
    cvjs::Call call(args, "dilate");
    js::Value result;
    if (dilate_0(&call, &result)) {
        return result;
    }

    return call.refused("  dilate(src, kernel[, dst[, anchor[, iterations[, borderType[, borderValue]]]]]) -> dst");
}

// morphologyEx(src, op, kernel[, dst[, anchor[, iterations[, borderType[, borderValue]]]]]) -> dst
bool morphologyEx_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 8
    if (!call->hasArguments(3, 8)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_op;
    if (!call->input(1, "op", &arg_op)) {
        return false;
    }

    cv::Mat arg_kernel;
    if (!call->input(2, "kernel", &arg_kernel)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    cv::Point arg_anchor = Point(-1,-1);
    if (!call->optional(4, "anchor", &arg_anchor)) {
        return false;
    }

    int arg_iterations = 1;
    if (!call->optional(5, "iterations", &arg_iterations)) {
        return false;
    }

    int arg_borderType = BORDER_CONSTANT;
    if (!call->optional(6, "borderType", &arg_borderType)) {
        return false;
    }

    cv::Scalar arg_borderValue = morphologyDefaultBorderValue();
    if (!call->optional(7, "borderValue", &arg_borderValue)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::morphologyEx(arg_src, arg_dst, arg_op, arg_kernel, arg_anchor, arg_iterations, arg_borderType, arg_borderValue);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.morphologyEx: its variants in their order.
js::Value fn_morphologyEx(js::Args args) {
    cvjs::Call call(args, "morphologyEx");
    js::Value result;
    if (morphologyEx_0(&call, &result)) {
        return result;
    }

    return call.refused("  morphologyEx(src, op, kernel[, dst[, anchor[, iterations[, borderType[, borderValue]]]]]) -> dst");
}

// resize(src, dsize[, dst[, fx[, fy[, interpolation]]]]) -> dst
bool resize_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 6
    if (!call->hasArguments(2, 6)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Size arg_dsize;
    if (!call->input(1, "dsize", &arg_dsize)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    double arg_fx = 0;
    if (!call->optional(3, "fx", &arg_fx)) {
        return false;
    }

    double arg_fy = 0;
    if (!call->optional(4, "fy", &arg_fy)) {
        return false;
    }

    int arg_interpolation = INTER_LINEAR;
    if (!call->optional(5, "interpolation", &arg_interpolation)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::resize(arg_src, arg_dst, arg_dsize, arg_fx, arg_fy, arg_interpolation);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.resize: its variants in their order.
js::Value fn_resize(js::Args args) {
    cvjs::Call call(args, "resize");
    js::Value result;
    if (resize_0(&call, &result)) {
        return result;
    }

    return call.refused("  resize(src, dsize[, dst[, fx[, fy[, interpolation]]]]) -> dst");
}

// warpAffine(src, M, dsize[, dst[, flags[, borderMode[, borderValue]]]]) -> dst
bool warpAffine_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 7
    if (!call->hasArguments(3, 7)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_M;
    if (!call->input(1, "M", &arg_M)) {
        return false;
    }

    cv::Size arg_dsize;
    if (!call->input(2, "dsize", &arg_dsize)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    int arg_flags = INTER_LINEAR;
    if (!call->optional(4, "flags", &arg_flags)) {
        return false;
    }

    int arg_borderMode = BORDER_CONSTANT;
    if (!call->optional(5, "borderMode", &arg_borderMode)) {
        return false;
    }

    cv::Scalar arg_borderValue = Scalar();
    if (!call->optional(6, "borderValue", &arg_borderValue)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::warpAffine(arg_src, arg_dst, arg_M, arg_dsize, arg_flags, arg_borderMode, arg_borderValue);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.warpAffine: its variants in their order.
js::Value fn_warpAffine(js::Args args) {
    cvjs::Call call(args, "warpAffine");
    js::Value result;
    if (warpAffine_0(&call, &result)) {
        return result;
    }

    return call.refused("  warpAffine(src, M, dsize[, dst[, flags[, borderMode[, borderValue]]]]) -> dst");
}

// warpPerspective(src, M, dsize[, dst[, flags[, borderMode[, borderValue]]]]) -> dst
bool warpPerspective_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 7
    if (!call->hasArguments(3, 7)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_M;
    if (!call->input(1, "M", &arg_M)) {
        return false;
    }

    cv::Size arg_dsize;
    if (!call->input(2, "dsize", &arg_dsize)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    int arg_flags = INTER_LINEAR;
    if (!call->optional(4, "flags", &arg_flags)) {
        return false;
    }

    int arg_borderMode = BORDER_CONSTANT;
    if (!call->optional(5, "borderMode", &arg_borderMode)) {
        return false;
    }

    cv::Scalar arg_borderValue = Scalar();
    if (!call->optional(6, "borderValue", &arg_borderValue)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::warpPerspective(arg_src, arg_dst, arg_M, arg_dsize, arg_flags, arg_borderMode, arg_borderValue);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.warpPerspective: its variants in their order.
js::Value fn_warpPerspective(js::Args args) {
    cvjs::Call call(args, "warpPerspective");
    js::Value result;
    if (warpPerspective_0(&call, &result)) {
        return result;
    }

    return call.refused("  warpPerspective(src, M, dsize[, dst[, flags[, borderMode[, borderValue]]]]) -> dst");
}

// remap(src, map1, map2, interpolation[, dst[, borderMode[, borderValue]]]) -> dst
bool remap_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 7
    if (!call->hasArguments(4, 7)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_map1;
    if (!call->input(1, "map1", &arg_map1)) {
        return false;
    }

    cv::Mat arg_map2;
    if (!call->input(2, "map2", &arg_map2)) {
        return false;
    }

    int arg_interpolation;
    if (!call->input(3, "interpolation", &arg_interpolation)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(4, "dst", &arg_dst)) {
        return false;
    }

    int arg_borderMode = BORDER_CONSTANT;
    if (!call->optional(5, "borderMode", &arg_borderMode)) {
        return false;
    }

    cv::Scalar arg_borderValue = Scalar();
    if (!call->optional(6, "borderValue", &arg_borderValue)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::remap(arg_src, arg_dst, arg_map1, arg_map2, arg_interpolation, arg_borderMode, arg_borderValue);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 4) });
    return true;
}

// cv.remap: its variants in their order.
js::Value fn_remap(js::Args args) {
    cvjs::Call call(args, "remap");
    js::Value result;
    if (remap_0(&call, &result)) {
        return result;
    }

    return call.refused("  remap(src, map1, map2, interpolation[, dst[, borderMode[, borderValue]]]) -> dst");
}

// convertMaps(map1, map2, dstmap1type[, dstmap1[, dstmap2[, nninterpolation]]]) -> dstmap1, dstmap2
bool convertMaps_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 6
    if (!call->hasArguments(3, 6)) {
        return false;
    }

    cv::Mat arg_map1;
    if (!call->input(0, "map1", &arg_map1)) {
        return false;
    }

    cv::Mat arg_map2;
    if (!call->input(1, "map2", &arg_map2)) {
        return false;
    }

    int arg_dstmap1type;
    if (!call->input(2, "dstmap1type", &arg_dstmap1type)) {
        return false;
    }

    cv::Mat arg_dstmap1;
    if (!call->output(3, "dstmap1", &arg_dstmap1)) {
        return false;
    }

    cv::Mat arg_dstmap2;
    if (!call->output(4, "dstmap2", &arg_dstmap2)) {
        return false;
    }

    bool arg_nninterpolation = false;
    if (!call->optional(5, "nninterpolation", &arg_nninterpolation)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::convertMaps(arg_map1, arg_map2, arg_dstmap1, arg_dstmap2, arg_dstmap1type, arg_nninterpolation);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dstmap1, 3), call->value(arg_dstmap2, 4) });
    return true;
}

// cv.convertMaps: its variants in their order.
js::Value fn_convertMaps(js::Args args) {
    cvjs::Call call(args, "convertMaps");
    js::Value result;
    if (convertMaps_0(&call, &result)) {
        return result;
    }

    return call.refused("  convertMaps(map1, map2, dstmap1type[, dstmap1[, dstmap2[, nninterpolation]]]) -> dstmap1, dstmap2");
}

// getRotationMatrix2D(center, angle, scale) -> retval
bool getRotationMatrix2D_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 3
    if (!call->hasArguments(3, 3)) {
        return false;
    }

    cv::Point2f arg_center;
    if (!call->input(0, "center", &arg_center)) {
        return false;
    }

    double arg_angle;
    if (!call->input(1, "angle", &arg_angle)) {
        return false;
    }

    double arg_scale;
    if (!call->input(2, "scale", &arg_scale)) {
        return false;
    }

    cv::Mat retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Mat)cv::getRotationMatrix2D(arg_center, arg_angle, arg_scale);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.getRotationMatrix2D: its variants in their order.
js::Value fn_getRotationMatrix2D(js::Args args) {
    cvjs::Call call(args, "getRotationMatrix2D");
    js::Value result;
    if (getRotationMatrix2D_0(&call, &result)) {
        return result;
    }

    return call.refused("  getRotationMatrix2D(center, angle, scale) -> retval");
}

// invertAffineTransform(M[, iM]) -> iM
bool invertAffineTransform_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_M;
    if (!call->input(0, "M", &arg_M)) {
        return false;
    }

    cv::Mat arg_iM;
    if (!call->output(1, "iM", &arg_iM)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::invertAffineTransform(arg_M, arg_iM);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_iM, 1) });
    return true;
}

// cv.invertAffineTransform: its variants in their order.
js::Value fn_invertAffineTransform(js::Args args) {
    cvjs::Call call(args, "invertAffineTransform");
    js::Value result;
    if (invertAffineTransform_0(&call, &result)) {
        return result;
    }

    return call.refused("  invertAffineTransform(M[, iM]) -> iM");
}

// getPerspectiveTransform(src, dst[, solveMethod]) -> retval
bool getPerspectiveTransform_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->input(1, "dst", &arg_dst)) {
        return false;
    }

    int arg_solveMethod = DECOMP_LU;
    if (!call->optional(2, "solveMethod", &arg_solveMethod)) {
        return false;
    }

    cv::Mat retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Mat)cv::getPerspectiveTransform(arg_src, arg_dst, arg_solveMethod);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.getPerspectiveTransform: its variants in their order.
js::Value fn_getPerspectiveTransform(js::Args args) {
    cvjs::Call call(args, "getPerspectiveTransform");
    js::Value result;
    if (getPerspectiveTransform_0(&call, &result)) {
        return result;
    }

    return call.refused("  getPerspectiveTransform(src, dst[, solveMethod]) -> retval");
}

// getAffineTransform(src, dst) -> retval
bool getAffineTransform_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 2
    if (!call->hasArguments(2, 2)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->input(1, "dst", &arg_dst)) {
        return false;
    }

    cv::Mat retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Mat)cv::getAffineTransform(arg_src, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.getAffineTransform: its variants in their order.
js::Value fn_getAffineTransform(js::Args args) {
    cvjs::Call call(args, "getAffineTransform");
    js::Value result;
    if (getAffineTransform_0(&call, &result)) {
        return result;
    }

    return call.refused("  getAffineTransform(src, dst) -> retval");
}

// getRectSubPix(image, patchSize, center[, patch[, patchType]]) -> patch
bool getRectSubPix_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 5
    if (!call->hasArguments(3, 5)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    cv::Size arg_patchSize;
    if (!call->input(1, "patchSize", &arg_patchSize)) {
        return false;
    }

    cv::Point2f arg_center;
    if (!call->input(2, "center", &arg_center)) {
        return false;
    }

    cv::Mat arg_patch;
    if (!call->output(3, "patch", &arg_patch)) {
        return false;
    }

    int arg_patchType = -1;
    if (!call->optional(4, "patchType", &arg_patchType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::getRectSubPix(arg_image, arg_patchSize, arg_center, arg_patch, arg_patchType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_patch, 3) });
    return true;
}

// cv.getRectSubPix: its variants in their order.
js::Value fn_getRectSubPix(js::Args args) {
    cvjs::Call call(args, "getRectSubPix");
    js::Value result;
    if (getRectSubPix_0(&call, &result)) {
        return result;
    }

    return call.refused("  getRectSubPix(image, patchSize, center[, patch[, patchType]]) -> patch");
}

// logPolar(src, center, M, flags[, dst]) -> dst
bool logPolar_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 5
    if (!call->hasArguments(4, 5)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Point2f arg_center;
    if (!call->input(1, "center", &arg_center)) {
        return false;
    }

    double arg_M;
    if (!call->input(2, "M", &arg_M)) {
        return false;
    }

    int arg_flags;
    if (!call->input(3, "flags", &arg_flags)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(4, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::logPolar(arg_src, arg_dst, arg_center, arg_M, arg_flags);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 4) });
    return true;
}

// cv.logPolar: its variants in their order.
js::Value fn_logPolar(js::Args args) {
    cvjs::Call call(args, "logPolar");
    js::Value result;
    if (logPolar_0(&call, &result)) {
        return result;
    }

    return call.refused("  logPolar(src, center, M, flags[, dst]) -> dst");
}

// linearPolar(src, center, maxRadius, flags[, dst]) -> dst
bool linearPolar_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 5
    if (!call->hasArguments(4, 5)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Point2f arg_center;
    if (!call->input(1, "center", &arg_center)) {
        return false;
    }

    double arg_maxRadius;
    if (!call->input(2, "maxRadius", &arg_maxRadius)) {
        return false;
    }

    int arg_flags;
    if (!call->input(3, "flags", &arg_flags)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(4, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::linearPolar(arg_src, arg_dst, arg_center, arg_maxRadius, arg_flags);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 4) });
    return true;
}

// cv.linearPolar: its variants in their order.
js::Value fn_linearPolar(js::Args args) {
    cvjs::Call call(args, "linearPolar");
    js::Value result;
    if (linearPolar_0(&call, &result)) {
        return result;
    }

    return call.refused("  linearPolar(src, center, maxRadius, flags[, dst]) -> dst");
}

// warpPolar(src, dsize, center, maxRadius, flags[, dst]) -> dst
bool warpPolar_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 5 to 6
    if (!call->hasArguments(5, 6)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Size arg_dsize;
    if (!call->input(1, "dsize", &arg_dsize)) {
        return false;
    }

    cv::Point2f arg_center;
    if (!call->input(2, "center", &arg_center)) {
        return false;
    }

    double arg_maxRadius;
    if (!call->input(3, "maxRadius", &arg_maxRadius)) {
        return false;
    }

    int arg_flags;
    if (!call->input(4, "flags", &arg_flags)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(5, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::warpPolar(arg_src, arg_dst, arg_dsize, arg_center, arg_maxRadius, arg_flags);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 5) });
    return true;
}

// cv.warpPolar: its variants in their order.
js::Value fn_warpPolar(js::Args args) {
    cvjs::Call call(args, "warpPolar");
    js::Value result;
    if (warpPolar_0(&call, &result)) {
        return result;
    }

    return call.refused("  warpPolar(src, dsize, center, maxRadius, flags[, dst]) -> dst");
}

// integral3(src[, sum[, sqsum[, tilted[, sdepth[, sqdepth]]]]]) -> sum, sqsum, tilted
bool integral3_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 6
    if (!call->hasArguments(1, 6)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_sum;
    if (!call->output(1, "sum", &arg_sum)) {
        return false;
    }

    cv::Mat arg_sqsum;
    if (!call->output(2, "sqsum", &arg_sqsum)) {
        return false;
    }

    cv::Mat arg_tilted;
    if (!call->output(3, "tilted", &arg_tilted)) {
        return false;
    }

    int arg_sdepth = -1;
    if (!call->optional(4, "sdepth", &arg_sdepth)) {
        return false;
    }

    int arg_sqdepth = -1;
    if (!call->optional(5, "sqdepth", &arg_sqdepth)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::integral(arg_src, arg_sum, arg_sqsum, arg_tilted, arg_sdepth, arg_sqdepth);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_sum, 1), call->value(arg_sqsum, 2), call->value(arg_tilted, 3) });
    return true;
}

// cv.integral3: its variants in their order.
js::Value fn_integral3(js::Args args) {
    cvjs::Call call(args, "integral3");
    js::Value result;
    if (integral3_0(&call, &result)) {
        return result;
    }

    return call.refused("  integral3(src[, sum[, sqsum[, tilted[, sdepth[, sqdepth]]]]]) -> sum, sqsum, tilted");
}

// integral(src[, sum[, sdepth]]) -> sum
bool integral_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 3
    if (!call->hasArguments(1, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_sum;
    if (!call->output(1, "sum", &arg_sum)) {
        return false;
    }

    int arg_sdepth = -1;
    if (!call->optional(2, "sdepth", &arg_sdepth)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::integral(arg_src, arg_sum, arg_sdepth);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_sum, 1) });
    return true;
}

// cv.integral: its variants in their order.
js::Value fn_integral(js::Args args) {
    cvjs::Call call(args, "integral");
    js::Value result;
    if (integral_0(&call, &result)) {
        return result;
    }

    return call.refused("  integral(src[, sum[, sdepth]]) -> sum");
}

// integral2(src[, sum[, sqsum[, sdepth[, sqdepth]]]]) -> sum, sqsum
bool integral2_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 5
    if (!call->hasArguments(1, 5)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_sum;
    if (!call->output(1, "sum", &arg_sum)) {
        return false;
    }

    cv::Mat arg_sqsum;
    if (!call->output(2, "sqsum", &arg_sqsum)) {
        return false;
    }

    int arg_sdepth = -1;
    if (!call->optional(3, "sdepth", &arg_sdepth)) {
        return false;
    }

    int arg_sqdepth = -1;
    if (!call->optional(4, "sqdepth", &arg_sqdepth)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::integral(arg_src, arg_sum, arg_sqsum, arg_sdepth, arg_sqdepth);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_sum, 1), call->value(arg_sqsum, 2) });
    return true;
}

// cv.integral2: its variants in their order.
js::Value fn_integral2(js::Args args) {
    cvjs::Call call(args, "integral2");
    js::Value result;
    if (integral2_0(&call, &result)) {
        return result;
    }

    return call.refused("  integral2(src[, sum[, sqsum[, sdepth[, sqdepth]]]]) -> sum, sqsum");
}

// accumulate(src, dst[, mask]) -> dst
bool accumulate_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->input(1, "dst", &arg_dst)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(2, "mask", &arg_mask)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::accumulate(arg_src, arg_dst, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.accumulate: its variants in their order.
js::Value fn_accumulate(js::Args args) {
    cvjs::Call call(args, "accumulate");
    js::Value result;
    if (accumulate_0(&call, &result)) {
        return result;
    }

    return call.refused("  accumulate(src, dst[, mask]) -> dst");
}

// accumulateSquare(src, dst[, mask]) -> dst
bool accumulateSquare_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->input(1, "dst", &arg_dst)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(2, "mask", &arg_mask)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::accumulateSquare(arg_src, arg_dst, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.accumulateSquare: its variants in their order.
js::Value fn_accumulateSquare(js::Args args) {
    cvjs::Call call(args, "accumulateSquare");
    js::Value result;
    if (accumulateSquare_0(&call, &result)) {
        return result;
    }

    return call.refused("  accumulateSquare(src, dst[, mask]) -> dst");
}

// accumulateProduct(src1, src2, dst[, mask]) -> dst
bool accumulateProduct_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 4
    if (!call->hasArguments(3, 4)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->input(2, "dst", &arg_dst)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(3, "mask", &arg_mask)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::accumulateProduct(arg_src1, arg_src2, arg_dst, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.accumulateProduct: its variants in their order.
js::Value fn_accumulateProduct(js::Args args) {
    cvjs::Call call(args, "accumulateProduct");
    js::Value result;
    if (accumulateProduct_0(&call, &result)) {
        return result;
    }

    return call.refused("  accumulateProduct(src1, src2, dst[, mask]) -> dst");
}

// accumulateWeighted(src, dst, alpha[, mask]) -> dst
bool accumulateWeighted_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 4
    if (!call->hasArguments(3, 4)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->input(1, "dst", &arg_dst)) {
        return false;
    }

    double arg_alpha;
    if (!call->input(2, "alpha", &arg_alpha)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(3, "mask", &arg_mask)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::accumulateWeighted(arg_src, arg_dst, arg_alpha, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.accumulateWeighted: its variants in their order.
js::Value fn_accumulateWeighted(js::Args args) {
    cvjs::Call call(args, "accumulateWeighted");
    js::Value result;
    if (accumulateWeighted_0(&call, &result)) {
        return result;
    }

    return call.refused("  accumulateWeighted(src, dst, alpha[, mask]) -> dst");
}

// phaseCorrelate(src1, src2[, window]) -> retval, response
bool phaseCorrelate_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_window = Mat();
    if (!call->optional(2, "window", &arg_window)) {
        return false;
    }

    double arg_response{};
    cv::Point2d retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Point2d)cv::phaseCorrelate(arg_src1, arg_src2, arg_window, &arg_response);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_response) });
    return true;
}

// cv.phaseCorrelate: its variants in their order.
js::Value fn_phaseCorrelate(js::Args args) {
    cvjs::Call call(args, "phaseCorrelate");
    js::Value result;
    if (phaseCorrelate_0(&call, &result)) {
        return result;
    }

    return call.refused("  phaseCorrelate(src1, src2[, window]) -> retval, response");
}

// phaseCorrelateIterative(src1, src2[, L2size[, maxIters]]) -> retval
bool phaseCorrelateIterative_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 4
    if (!call->hasArguments(2, 4)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    int arg_L2size = 7;
    if (!call->optional(2, "L2size", &arg_L2size)) {
        return false;
    }

    int arg_maxIters = 10;
    if (!call->optional(3, "maxIters", &arg_maxIters)) {
        return false;
    }

    cv::Point2d retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Point2d)cv::phaseCorrelateIterative(arg_src1, arg_src2, arg_L2size, arg_maxIters);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.phaseCorrelateIterative: its variants in their order.
js::Value fn_phaseCorrelateIterative(js::Args args) {
    cvjs::Call call(args, "phaseCorrelateIterative");
    js::Value result;
    if (phaseCorrelateIterative_0(&call, &result)) {
        return result;
    }

    return call.refused("  phaseCorrelateIterative(src1, src2[, L2size[, maxIters]]) -> retval");
}

// createHanningWindow(winSize, type[, dst]) -> dst
bool createHanningWindow_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Size arg_winSize;
    if (!call->input(0, "winSize", &arg_winSize)) {
        return false;
    }

    int arg_type;
    if (!call->input(1, "type", &arg_type)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::createHanningWindow(arg_dst, arg_winSize, arg_type);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.createHanningWindow: its variants in their order.
js::Value fn_createHanningWindow(js::Args args) {
    cvjs::Call call(args, "createHanningWindow");
    js::Value result;
    if (createHanningWindow_0(&call, &result)) {
        return result;
    }

    return call.refused("  createHanningWindow(winSize, type[, dst]) -> dst");
}

// divSpectrums(a, b, flags[, c[, conjB]]) -> c
bool divSpectrums_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 5
    if (!call->hasArguments(3, 5)) {
        return false;
    }

    cv::Mat arg_a;
    if (!call->input(0, "a", &arg_a)) {
        return false;
    }

    cv::Mat arg_b;
    if (!call->input(1, "b", &arg_b)) {
        return false;
    }

    int arg_flags;
    if (!call->input(2, "flags", &arg_flags)) {
        return false;
    }

    cv::Mat arg_c;
    if (!call->output(3, "c", &arg_c)) {
        return false;
    }

    bool arg_conjB = false;
    if (!call->optional(4, "conjB", &arg_conjB)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::divSpectrums(arg_a, arg_b, arg_c, arg_flags, arg_conjB);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_c, 3) });
    return true;
}

// cv.divSpectrums: its variants in their order.
js::Value fn_divSpectrums(js::Args args) {
    cvjs::Call call(args, "divSpectrums");
    js::Value result;
    if (divSpectrums_0(&call, &result)) {
        return result;
    }

    return call.refused("  divSpectrums(a, b, flags[, c[, conjB]]) -> c");
}

// threshold(src, thresh, maxval, type[, dst]) -> retval, dst
bool threshold_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 5
    if (!call->hasArguments(4, 5)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    double arg_thresh;
    if (!call->input(1, "thresh", &arg_thresh)) {
        return false;
    }

    double arg_maxval;
    if (!call->input(2, "maxval", &arg_maxval)) {
        return false;
    }

    int arg_type;
    if (!call->input(3, "type", &arg_type)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(4, "dst", &arg_dst)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::threshold(arg_src, arg_dst, arg_thresh, arg_maxval, arg_type);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_dst, 4) });
    return true;
}

// cv.threshold: its variants in their order.
js::Value fn_threshold(js::Args args) {
    cvjs::Call call(args, "threshold");
    js::Value result;
    if (threshold_0(&call, &result)) {
        return result;
    }

    return call.refused("  threshold(src, thresh, maxval, type[, dst]) -> retval, dst");
}

// thresholdWithMask(src, dst, mask, thresh, maxval, type) -> retval, dst
bool thresholdWithMask_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 6 to 6
    if (!call->hasArguments(6, 6)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->input(1, "dst", &arg_dst)) {
        return false;
    }

    cv::Mat arg_mask;
    if (!call->input(2, "mask", &arg_mask)) {
        return false;
    }

    double arg_thresh;
    if (!call->input(3, "thresh", &arg_thresh)) {
        return false;
    }

    double arg_maxval;
    if (!call->input(4, "maxval", &arg_maxval)) {
        return false;
    }

    int arg_type;
    if (!call->input(5, "type", &arg_type)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::thresholdWithMask(arg_src, arg_dst, arg_mask, arg_thresh, arg_maxval, arg_type);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_dst, 1) });
    return true;
}

// cv.thresholdWithMask: its variants in their order.
js::Value fn_thresholdWithMask(js::Args args) {
    cvjs::Call call(args, "thresholdWithMask");
    js::Value result;
    if (thresholdWithMask_0(&call, &result)) {
        return result;
    }

    return call.refused("  thresholdWithMask(src, dst, mask, thresh, maxval, type) -> retval, dst");
}

// adaptiveThreshold(src, maxValue, adaptiveMethod, thresholdType, blockSize, C[, dst]) -> dst
bool adaptiveThreshold_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 6 to 7
    if (!call->hasArguments(6, 7)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    double arg_maxValue;
    if (!call->input(1, "maxValue", &arg_maxValue)) {
        return false;
    }

    int arg_adaptiveMethod;
    if (!call->input(2, "adaptiveMethod", &arg_adaptiveMethod)) {
        return false;
    }

    int arg_thresholdType;
    if (!call->input(3, "thresholdType", &arg_thresholdType)) {
        return false;
    }

    int arg_blockSize;
    if (!call->input(4, "blockSize", &arg_blockSize)) {
        return false;
    }

    double arg_C;
    if (!call->input(5, "C", &arg_C)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(6, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::adaptiveThreshold(arg_src, arg_dst, arg_maxValue, arg_adaptiveMethod, arg_thresholdType, arg_blockSize, arg_C);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 6) });
    return true;
}

// cv.adaptiveThreshold: its variants in their order.
js::Value fn_adaptiveThreshold(js::Args args) {
    cvjs::Call call(args, "adaptiveThreshold");
    js::Value result;
    if (adaptiveThreshold_0(&call, &result)) {
        return result;
    }

    return call.refused("  adaptiveThreshold(src, maxValue, adaptiveMethod, thresholdType, blockSize, C[, dst]) -> dst");
}

// pyrDown(src[, dst[, dstsize[, borderType]]]) -> dst
bool pyrDown_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 4
    if (!call->hasArguments(1, 4)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    cv::Size arg_dstsize = Size();
    if (!call->optional(2, "dstsize", &arg_dstsize)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(3, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::pyrDown(arg_src, arg_dst, arg_dstsize, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.pyrDown: its variants in their order.
js::Value fn_pyrDown(js::Args args) {
    cvjs::Call call(args, "pyrDown");
    js::Value result;
    if (pyrDown_0(&call, &result)) {
        return result;
    }

    return call.refused("  pyrDown(src[, dst[, dstsize[, borderType]]]) -> dst");
}

// pyrUp(src[, dst[, dstsize[, borderType]]]) -> dst
bool pyrUp_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 4
    if (!call->hasArguments(1, 4)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    cv::Size arg_dstsize = Size();
    if (!call->optional(2, "dstsize", &arg_dstsize)) {
        return false;
    }

    int arg_borderType = BORDER_DEFAULT;
    if (!call->optional(3, "borderType", &arg_borderType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::pyrUp(arg_src, arg_dst, arg_dstsize, arg_borderType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.pyrUp: its variants in their order.
js::Value fn_pyrUp(js::Args args) {
    cvjs::Call call(args, "pyrUp");
    js::Value result;
    if (pyrUp_0(&call, &result)) {
        return result;
    }

    return call.refused("  pyrUp(src[, dst[, dstsize[, borderType]]]) -> dst");
}

// calcHist(images, channels, mask, histSize, ranges[, hist[, accumulate]]) -> hist
bool calcHist_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 5 to 7
    if (!call->hasArguments(5, 7)) {
        return false;
    }

    std::vector<cv::Mat> arg_images;
    if (!call->input(0, "images", &arg_images)) {
        return false;
    }

    std::vector<int> arg_channels;
    if (!call->input(1, "channels", &arg_channels)) {
        return false;
    }

    cv::Mat arg_mask;
    if (!call->input(2, "mask", &arg_mask)) {
        return false;
    }

    std::vector<int> arg_histSize;
    if (!call->input(3, "histSize", &arg_histSize)) {
        return false;
    }

    std::vector<float> arg_ranges;
    if (!call->input(4, "ranges", &arg_ranges)) {
        return false;
    }

    cv::Mat arg_hist;
    if (!call->output(5, "hist", &arg_hist)) {
        return false;
    }

    bool arg_accumulate = false;
    if (!call->optional(6, "accumulate", &arg_accumulate)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::calcHist(arg_images, arg_channels, arg_mask, arg_hist, arg_histSize, arg_ranges, arg_accumulate);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_hist, 5) });
    return true;
}

// cv.calcHist: its variants in their order.
js::Value fn_calcHist(js::Args args) {
    cvjs::Call call(args, "calcHist");
    js::Value result;
    if (calcHist_0(&call, &result)) {
        return result;
    }

    return call.refused("  calcHist(images, channels, mask, histSize, ranges[, hist[, accumulate]]) -> hist");
}

// calcBackProject(images, channels, hist, ranges, scale[, dst]) -> dst
bool calcBackProject_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 5 to 6
    if (!call->hasArguments(5, 6)) {
        return false;
    }

    std::vector<cv::Mat> arg_images;
    if (!call->input(0, "images", &arg_images)) {
        return false;
    }

    std::vector<int> arg_channels;
    if (!call->input(1, "channels", &arg_channels)) {
        return false;
    }

    cv::Mat arg_hist;
    if (!call->input(2, "hist", &arg_hist)) {
        return false;
    }

    std::vector<float> arg_ranges;
    if (!call->input(3, "ranges", &arg_ranges)) {
        return false;
    }

    double arg_scale;
    if (!call->input(4, "scale", &arg_scale)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(5, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::calcBackProject(arg_images, arg_channels, arg_hist, arg_dst, arg_ranges, arg_scale);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 5) });
    return true;
}

// cv.calcBackProject: its variants in their order.
js::Value fn_calcBackProject(js::Args args) {
    cvjs::Call call(args, "calcBackProject");
    js::Value result;
    if (calcBackProject_0(&call, &result)) {
        return result;
    }

    return call.refused("  calcBackProject(images, channels, hist, ranges, scale[, dst]) -> dst");
}

// compareHist(H1, H2, method) -> retval
bool compareHist_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 3
    if (!call->hasArguments(3, 3)) {
        return false;
    }

    cv::Mat arg_H1;
    if (!call->input(0, "H1", &arg_H1)) {
        return false;
    }

    cv::Mat arg_H2;
    if (!call->input(1, "H2", &arg_H2)) {
        return false;
    }

    int arg_method;
    if (!call->input(2, "method", &arg_method)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::compareHist(arg_H1, arg_H2, arg_method);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.compareHist: its variants in their order.
js::Value fn_compareHist(js::Args args) {
    cvjs::Call call(args, "compareHist");
    js::Value result;
    if (compareHist_0(&call, &result)) {
        return result;
    }

    return call.refused("  compareHist(H1, H2, method) -> retval");
}

// equalizeHist(src[, dst]) -> dst
bool equalizeHist_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::equalizeHist(arg_src, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.equalizeHist: its variants in their order.
js::Value fn_equalizeHist(js::Args args) {
    cvjs::Call call(args, "equalizeHist");
    js::Value result;
    if (equalizeHist_0(&call, &result)) {
        return result;
    }

    return call.refused("  equalizeHist(src[, dst]) -> dst");
}

// createCLAHE([clipLimit[, tileGridSize]]) -> retval
bool createCLAHE_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 0 to 2
    if (!call->hasArguments(0, 2)) {
        return false;
    }

    double arg_clipLimit = 40.0;
    if (!call->optional(0, "clipLimit", &arg_clipLimit)) {
        return false;
    }

    cv::Size arg_tileGridSize = Size(8, 8);
    if (!call->optional(1, "tileGridSize", &arg_tileGridSize)) {
        return false;
    }

    cv::Ptr<cv::CLAHE> retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Ptr<cv::CLAHE>)cv::createCLAHE(arg_clipLimit, arg_tileGridSize);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ wrapObject<jscv::CLAHE>(call, retval) });
    return true;
}

// cv.createCLAHE: its variants in their order.
js::Value fn_createCLAHE(js::Args args) {
    cvjs::Call call(args, "createCLAHE");
    js::Value result;
    if (createCLAHE_0(&call, &result)) {
        return result;
    }

    return call.refused("  createCLAHE([clipLimit[, tileGridSize]]) -> retval");
}

// watershed(image, markers) -> markers
bool watershed_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 2
    if (!call->hasArguments(2, 2)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    cv::Mat arg_markers;
    if (!call->input(1, "markers", &arg_markers)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::watershed(arg_image, arg_markers);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_markers, 1) });
    return true;
}

// cv.watershed: its variants in their order.
js::Value fn_watershed(js::Args args) {
    cvjs::Call call(args, "watershed");
    js::Value result;
    if (watershed_0(&call, &result)) {
        return result;
    }

    return call.refused("  watershed(image, markers) -> markers");
}

// pyrMeanShiftFiltering(src, sp, sr[, dst[, maxLevel[, termcrit]]]) -> dst
bool pyrMeanShiftFiltering_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 6
    if (!call->hasArguments(3, 6)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    double arg_sp;
    if (!call->input(1, "sp", &arg_sp)) {
        return false;
    }

    double arg_sr;
    if (!call->input(2, "sr", &arg_sr)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    int arg_maxLevel = 1;
    if (!call->optional(4, "maxLevel", &arg_maxLevel)) {
        return false;
    }

    cv::TermCriteria arg_termcrit = TermCriteria(TermCriteria::MAX_ITER+TermCriteria::EPS,5,1);
    if (!call->optional(5, "termcrit", &arg_termcrit)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::pyrMeanShiftFiltering(arg_src, arg_dst, arg_sp, arg_sr, arg_maxLevel, arg_termcrit);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.pyrMeanShiftFiltering: its variants in their order.
js::Value fn_pyrMeanShiftFiltering(js::Args args) {
    cvjs::Call call(args, "pyrMeanShiftFiltering");
    js::Value result;
    if (pyrMeanShiftFiltering_0(&call, &result)) {
        return result;
    }

    return call.refused("  pyrMeanShiftFiltering(src, sp, sr[, dst[, maxLevel[, termcrit]]]) -> dst");
}

// grabCut(img, mask, rect, bgdModel, fgdModel, iterCount[, mode]) -> mask, bgdModel, fgdModel
bool grabCut_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 6 to 7
    if (!call->hasArguments(6, 7)) {
        return false;
    }

    cv::Mat arg_img;
    if (!call->input(0, "img", &arg_img)) {
        return false;
    }

    cv::Mat arg_mask;
    if (!call->input(1, "mask", &arg_mask)) {
        return false;
    }

    cv::Rect arg_rect;
    if (!call->input(2, "rect", &arg_rect)) {
        return false;
    }

    cv::Mat arg_bgdModel;
    if (!call->input(3, "bgdModel", &arg_bgdModel)) {
        return false;
    }

    cv::Mat arg_fgdModel;
    if (!call->input(4, "fgdModel", &arg_fgdModel)) {
        return false;
    }

    int arg_iterCount;
    if (!call->input(5, "iterCount", &arg_iterCount)) {
        return false;
    }

    int arg_mode = GC_EVAL;
    if (!call->optional(6, "mode", &arg_mode)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::grabCut(arg_img, arg_mask, arg_rect, arg_bgdModel, arg_fgdModel, arg_iterCount, arg_mode);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_mask, 1), call->value(arg_bgdModel, 3), call->value(arg_fgdModel, 4) });
    return true;
}

// cv.grabCut: its variants in their order.
js::Value fn_grabCut(js::Args args) {
    cvjs::Call call(args, "grabCut");
    js::Value result;
    if (grabCut_0(&call, &result)) {
        return result;
    }

    return call.refused("  grabCut(img, mask, rect, bgdModel, fgdModel, iterCount[, mode]) -> mask, bgdModel, fgdModel");
}

// distanceTransformWithLabels(src, distanceType, maskSize[, dst[, labels[, labelType]]]) -> dst, labels
bool distanceTransformWithLabels_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 6
    if (!call->hasArguments(3, 6)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_distanceType;
    if (!call->input(1, "distanceType", &arg_distanceType)) {
        return false;
    }

    int arg_maskSize;
    if (!call->input(2, "maskSize", &arg_maskSize)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    cv::Mat arg_labels;
    if (!call->output(4, "labels", &arg_labels)) {
        return false;
    }

    int arg_labelType = DIST_LABEL_CCOMP;
    if (!call->optional(5, "labelType", &arg_labelType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::distanceTransform(arg_src, arg_dst, arg_labels, arg_distanceType, arg_maskSize, arg_labelType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3), call->value(arg_labels, 4) });
    return true;
}

// cv.distanceTransformWithLabels: its variants in their order.
js::Value fn_distanceTransformWithLabels(js::Args args) {
    cvjs::Call call(args, "distanceTransformWithLabels");
    js::Value result;
    if (distanceTransformWithLabels_0(&call, &result)) {
        return result;
    }

    return call.refused("  distanceTransformWithLabels(src, distanceType, maskSize[, dst[, labels[, labelType]]]) -> dst, labels");
}

// distanceTransform(src, distanceType, maskSize[, dst[, dstType]]) -> dst
bool distanceTransform_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 5
    if (!call->hasArguments(3, 5)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_distanceType;
    if (!call->input(1, "distanceType", &arg_distanceType)) {
        return false;
    }

    int arg_maskSize;
    if (!call->input(2, "maskSize", &arg_maskSize)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    int arg_dstType = CV_32F;
    if (!call->optional(4, "dstType", &arg_dstType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::distanceTransform(arg_src, arg_dst, arg_distanceType, arg_maskSize, arg_dstType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.distanceTransform: its variants in their order.
js::Value fn_distanceTransform(js::Args args) {
    cvjs::Call call(args, "distanceTransform");
    js::Value result;
    if (distanceTransform_0(&call, &result)) {
        return result;
    }

    return call.refused("  distanceTransform(src, distanceType, maskSize[, dst[, dstType]]) -> dst");
}

// floodFill(image, mask, seedPoint, newVal[, loDiff[, upDiff[, flags]]]) -> retval, image, mask, rect
bool floodFill_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 7
    if (!call->hasArguments(4, 7)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    cv::Mat arg_mask;
    if (!call->input(1, "mask", &arg_mask)) {
        return false;
    }

    cv::Point arg_seedPoint;
    if (!call->input(2, "seedPoint", &arg_seedPoint)) {
        return false;
    }

    cv::Scalar arg_newVal;
    if (!call->input(3, "newVal", &arg_newVal)) {
        return false;
    }

    cv::Scalar arg_loDiff = Scalar();
    if (!call->optional(4, "loDiff", &arg_loDiff)) {
        return false;
    }

    cv::Scalar arg_upDiff = Scalar();
    if (!call->optional(5, "upDiff", &arg_upDiff)) {
        return false;
    }

    int arg_flags = 4;
    if (!call->optional(6, "flags", &arg_flags)) {
        return false;
    }

    cv::Rect arg_rect{};
    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)cv::floodFill(arg_image, arg_mask, arg_seedPoint, arg_newVal, &arg_rect, arg_loDiff, arg_upDiff, arg_flags);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_image, 0), call->value(arg_mask, 1), call->value(arg_rect) });
    return true;
}

// cv.floodFill: its variants in their order.
js::Value fn_floodFill(js::Args args) {
    cvjs::Call call(args, "floodFill");
    js::Value result;
    if (floodFill_0(&call, &result)) {
        return result;
    }

    return call.refused("  floodFill(image, mask, seedPoint, newVal[, loDiff[, upDiff[, flags]]]) -> retval, image, mask, rect");
}

// blendLinear(src1, src2, weights1, weights2[, dst]) -> dst
bool blendLinear_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 5
    if (!call->hasArguments(4, 5)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    cv::Mat arg_weights1;
    if (!call->input(2, "weights1", &arg_weights1)) {
        return false;
    }

    cv::Mat arg_weights2;
    if (!call->input(3, "weights2", &arg_weights2)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(4, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::blendLinear(arg_src1, arg_src2, arg_weights1, arg_weights2, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 4) });
    return true;
}

// cv.blendLinear: its variants in their order.
js::Value fn_blendLinear(js::Args args) {
    cvjs::Call call(args, "blendLinear");
    js::Value result;
    if (blendLinear_0(&call, &result)) {
        return result;
    }

    return call.refused("  blendLinear(src1, src2, weights1, weights2[, dst]) -> dst");
}

// cvtColor(src, code[, dst[, dstCn[, hint]]]) -> dst
bool cvtColor_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 5
    if (!call->hasArguments(2, 5)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_code;
    if (!call->input(1, "code", &arg_code)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    int arg_dstCn = 0;
    if (!call->optional(3, "dstCn", &arg_dstCn)) {
        return false;
    }

    int arg_hint = cv::ALGO_HINT_DEFAULT;
    if (!call->optional(4, "hint", &arg_hint)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::cvtColor(arg_src, arg_dst, arg_code, arg_dstCn, (cv::AlgorithmHint)arg_hint);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.cvtColor: its variants in their order.
js::Value fn_cvtColor(js::Args args) {
    cvjs::Call call(args, "cvtColor");
    js::Value result;
    if (cvtColor_0(&call, &result)) {
        return result;
    }

    return call.refused("  cvtColor(src, code[, dst[, dstCn[, hint]]]) -> dst");
}

// cvtColorTwoPlane(src1, src2, code[, dst[, hint]]) -> dst
bool cvtColorTwoPlane_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 5
    if (!call->hasArguments(3, 5)) {
        return false;
    }

    cv::Mat arg_src1;
    if (!call->input(0, "src1", &arg_src1)) {
        return false;
    }

    cv::Mat arg_src2;
    if (!call->input(1, "src2", &arg_src2)) {
        return false;
    }

    int arg_code;
    if (!call->input(2, "code", &arg_code)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(3, "dst", &arg_dst)) {
        return false;
    }

    int arg_hint = cv::ALGO_HINT_DEFAULT;
    if (!call->optional(4, "hint", &arg_hint)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::cvtColorTwoPlane(arg_src1, arg_src2, arg_dst, arg_code, (cv::AlgorithmHint)arg_hint);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 3) });
    return true;
}

// cv.cvtColorTwoPlane: its variants in their order.
js::Value fn_cvtColorTwoPlane(js::Args args) {
    cvjs::Call call(args, "cvtColorTwoPlane");
    js::Value result;
    if (cvtColorTwoPlane_0(&call, &result)) {
        return result;
    }

    return call.refused("  cvtColorTwoPlane(src1, src2, code[, dst[, hint]]) -> dst");
}

// demosaicing(src, code[, dst[, dstCn]]) -> dst
bool demosaicing_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 4
    if (!call->hasArguments(2, 4)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_code;
    if (!call->input(1, "code", &arg_code)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    int arg_dstCn = 0;
    if (!call->optional(3, "dstCn", &arg_dstCn)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::demosaicing(arg_src, arg_dst, arg_code, arg_dstCn);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.demosaicing: its variants in their order.
js::Value fn_demosaicing(js::Args args) {
    cvjs::Call call(args, "demosaicing");
    js::Value result;
    if (demosaicing_0(&call, &result)) {
        return result;
    }

    return call.refused("  demosaicing(src, code[, dst[, dstCn]]) -> dst");
}

// moments(array[, binaryImage]) -> retval
bool moments_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_array;
    if (!call->input(0, "array", &arg_array)) {
        return false;
    }

    bool arg_binaryImage = false;
    if (!call->optional(1, "binaryImage", &arg_binaryImage)) {
        return false;
    }

    cv::Moments retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Moments)cv::moments(arg_array, arg_binaryImage);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.moments: its variants in their order.
js::Value fn_moments(js::Args args) {
    cvjs::Call call(args, "moments");
    js::Value result;
    if (moments_0(&call, &result)) {
        return result;
    }

    return call.refused("  moments(array[, binaryImage]) -> retval");
}

// matchTemplate(image, templ, method[, result[, mask]]) -> result
bool matchTemplate_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 5
    if (!call->hasArguments(3, 5)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    cv::Mat arg_templ;
    if (!call->input(1, "templ", &arg_templ)) {
        return false;
    }

    int arg_method;
    if (!call->input(2, "method", &arg_method)) {
        return false;
    }

    cv::Mat arg_result;
    if (!call->output(3, "result", &arg_result)) {
        return false;
    }

    cv::Mat arg_mask = Mat();
    if (!call->optional(4, "mask", &arg_mask)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::matchTemplate(arg_image, arg_templ, arg_result, arg_method, arg_mask);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_result, 3) });
    return true;
}

// cv.matchTemplate: its variants in their order.
js::Value fn_matchTemplate(js::Args args) {
    cvjs::Call call(args, "matchTemplate");
    js::Value result;
    if (matchTemplate_0(&call, &result)) {
        return result;
    }

    return call.refused("  matchTemplate(image, templ, method[, result[, mask]]) -> result");
}

// connectedComponentsWithAlgorithm(image, connectivity, ltype, ccltype[, labels]) -> retval, labels
bool connectedComponentsWithAlgorithm_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 5
    if (!call->hasArguments(4, 5)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    int arg_connectivity;
    if (!call->input(1, "connectivity", &arg_connectivity)) {
        return false;
    }

    int arg_ltype;
    if (!call->input(2, "ltype", &arg_ltype)) {
        return false;
    }

    int arg_ccltype;
    if (!call->input(3, "ccltype", &arg_ccltype)) {
        return false;
    }

    cv::Mat arg_labels;
    if (!call->output(4, "labels", &arg_labels)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)cv::connectedComponents(arg_image, arg_labels, arg_connectivity, arg_ltype, arg_ccltype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_labels, 4) });
    return true;
}

// cv.connectedComponentsWithAlgorithm: its variants in their order.
js::Value fn_connectedComponentsWithAlgorithm(js::Args args) {
    cvjs::Call call(args, "connectedComponentsWithAlgorithm");
    js::Value result;
    if (connectedComponentsWithAlgorithm_0(&call, &result)) {
        return result;
    }

    return call.refused("  connectedComponentsWithAlgorithm(image, connectivity, ltype, ccltype[, labels]) -> retval, labels");
}

// connectedComponents(image[, labels[, connectivity[, ltype]]]) -> retval, labels
bool connectedComponents_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 4
    if (!call->hasArguments(1, 4)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    cv::Mat arg_labels;
    if (!call->output(1, "labels", &arg_labels)) {
        return false;
    }

    int arg_connectivity = 8;
    if (!call->optional(2, "connectivity", &arg_connectivity)) {
        return false;
    }

    int arg_ltype = CV_32S;
    if (!call->optional(3, "ltype", &arg_ltype)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)cv::connectedComponents(arg_image, arg_labels, arg_connectivity, arg_ltype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_labels, 1) });
    return true;
}

// cv.connectedComponents: its variants in their order.
js::Value fn_connectedComponents(js::Args args) {
    cvjs::Call call(args, "connectedComponents");
    js::Value result;
    if (connectedComponents_0(&call, &result)) {
        return result;
    }

    return call.refused("  connectedComponents(image[, labels[, connectivity[, ltype]]]) -> retval, labels");
}

// connectedComponentsWithStatsWithAlgorithm(image, connectivity, ltype, ccltype[, labels[, stats[, centroids]]]) -> retval, labels, stats, centroids
bool connectedComponentsWithStatsWithAlgorithm_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 7
    if (!call->hasArguments(4, 7)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    int arg_connectivity;
    if (!call->input(1, "connectivity", &arg_connectivity)) {
        return false;
    }

    int arg_ltype;
    if (!call->input(2, "ltype", &arg_ltype)) {
        return false;
    }

    int arg_ccltype;
    if (!call->input(3, "ccltype", &arg_ccltype)) {
        return false;
    }

    cv::Mat arg_labels;
    if (!call->output(4, "labels", &arg_labels)) {
        return false;
    }

    cv::Mat arg_stats;
    if (!call->output(5, "stats", &arg_stats)) {
        return false;
    }

    cv::Mat arg_centroids;
    if (!call->output(6, "centroids", &arg_centroids)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)cv::connectedComponentsWithStats(arg_image, arg_labels, arg_stats, arg_centroids, arg_connectivity, arg_ltype, arg_ccltype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_labels, 4), call->value(arg_stats, 5), call->value(arg_centroids, 6) });
    return true;
}

// cv.connectedComponentsWithStatsWithAlgorithm: its variants in their order.
js::Value fn_connectedComponentsWithStatsWithAlgorithm(js::Args args) {
    cvjs::Call call(args, "connectedComponentsWithStatsWithAlgorithm");
    js::Value result;
    if (connectedComponentsWithStatsWithAlgorithm_0(&call, &result)) {
        return result;
    }

    return call.refused("  connectedComponentsWithStatsWithAlgorithm(image, connectivity, ltype, ccltype[, labels[, stats[, centroids]]]) -> retval, labels, stats, centroids");
}

// connectedComponentsWithStats(image[, labels[, stats[, centroids[, connectivity[, ltype]]]]]) -> retval, labels, stats, centroids
bool connectedComponentsWithStats_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 6
    if (!call->hasArguments(1, 6)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    cv::Mat arg_labels;
    if (!call->output(1, "labels", &arg_labels)) {
        return false;
    }

    cv::Mat arg_stats;
    if (!call->output(2, "stats", &arg_stats)) {
        return false;
    }

    cv::Mat arg_centroids;
    if (!call->output(3, "centroids", &arg_centroids)) {
        return false;
    }

    int arg_connectivity = 8;
    if (!call->optional(4, "connectivity", &arg_connectivity)) {
        return false;
    }

    int arg_ltype = CV_32S;
    if (!call->optional(5, "ltype", &arg_ltype)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)cv::connectedComponentsWithStats(arg_image, arg_labels, arg_stats, arg_centroids, arg_connectivity, arg_ltype);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_labels, 1), call->value(arg_stats, 2), call->value(arg_centroids, 3) });
    return true;
}

// cv.connectedComponentsWithStats: its variants in their order.
js::Value fn_connectedComponentsWithStats(js::Args args) {
    cvjs::Call call(args, "connectedComponentsWithStats");
    js::Value result;
    if (connectedComponentsWithStats_0(&call, &result)) {
        return result;
    }

    return call.refused("  connectedComponentsWithStats(image[, labels[, stats[, centroids[, connectivity[, ltype]]]]]) -> retval, labels, stats, centroids");
}

// findContours(image, mode, method[, contours[, hierarchy[, offset]]]) -> contours, hierarchy
bool findContours_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 6
    if (!call->hasArguments(3, 6)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    int arg_mode;
    if (!call->input(1, "mode", &arg_mode)) {
        return false;
    }

    int arg_method;
    if (!call->input(2, "method", &arg_method)) {
        return false;
    }

    std::vector<cv::Mat> arg_contours;
    cv::Mat arg_hierarchy;
    if (!call->output(4, "hierarchy", &arg_hierarchy)) {
        return false;
    }

    cv::Point arg_offset = Point();
    if (!call->optional(5, "offset", &arg_offset)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::findContours(arg_image, arg_contours, arg_hierarchy, arg_mode, arg_method, arg_offset);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_contours), call->value(arg_hierarchy, 4) });
    return true;
}

// cv.findContours: its variants in their order.
js::Value fn_findContours(js::Args args) {
    cvjs::Call call(args, "findContours");
    js::Value result;
    if (findContours_0(&call, &result)) {
        return result;
    }

    return call.refused("  findContours(image, mode, method[, contours[, hierarchy[, offset]]]) -> contours, hierarchy");
}

// findContoursLinkRuns(image[, contours[, hierarchy]]) -> contours, hierarchy
bool findContoursLinkRuns_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 3
    if (!call->hasArguments(1, 3)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    std::vector<cv::Mat> arg_contours;
    cv::Mat arg_hierarchy;
    if (!call->output(2, "hierarchy", &arg_hierarchy)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::findContoursLinkRuns(arg_image, arg_contours, arg_hierarchy);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_contours), call->value(arg_hierarchy, 2) });
    return true;
}

// findContoursLinkRuns(image[, contours]) -> contours
bool findContoursLinkRuns_1(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    std::vector<cv::Mat> arg_contours;
    // the call
    bool ran = call->run([&]() {
        cv::findContoursLinkRuns(arg_image, arg_contours);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_contours) });
    return true;
}

// cv.findContoursLinkRuns: its variants in their order.
js::Value fn_findContoursLinkRuns(js::Args args) {
    cvjs::Call call(args, "findContoursLinkRuns");
    js::Value result;
    if (findContoursLinkRuns_0(&call, &result)) {
        return result;
    }

    if (findContoursLinkRuns_1(&call, &result)) {
        return result;
    }

    return call.refused("  findContoursLinkRuns(image[, contours[, hierarchy]]) -> contours, hierarchy\n  findContoursLinkRuns(image[, contours]) -> contours");
}

// approxPolyDP(curve, epsilon, closed[, approxCurve]) -> approxCurve
bool approxPolyDP_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 4
    if (!call->hasArguments(3, 4)) {
        return false;
    }

    cv::Mat arg_curve;
    if (!call->input(0, "curve", &arg_curve)) {
        return false;
    }

    double arg_epsilon;
    if (!call->input(1, "epsilon", &arg_epsilon)) {
        return false;
    }

    bool arg_closed;
    if (!call->input(2, "closed", &arg_closed)) {
        return false;
    }

    cv::Mat arg_approxCurve;
    if (!call->output(3, "approxCurve", &arg_approxCurve)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::approxPolyDP(arg_curve, arg_approxCurve, arg_epsilon, arg_closed);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_approxCurve, 3) });
    return true;
}

// cv.approxPolyDP: its variants in their order.
js::Value fn_approxPolyDP(js::Args args) {
    cvjs::Call call(args, "approxPolyDP");
    js::Value result;
    if (approxPolyDP_0(&call, &result)) {
        return result;
    }

    return call.refused("  approxPolyDP(curve, epsilon, closed[, approxCurve]) -> approxCurve");
}

// approxPolyN(curve, nsides[, approxCurve[, epsilon_percentage[, ensure_convex]]]) -> approxCurve
bool approxPolyN_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 5
    if (!call->hasArguments(2, 5)) {
        return false;
    }

    cv::Mat arg_curve;
    if (!call->input(0, "curve", &arg_curve)) {
        return false;
    }

    int arg_nsides;
    if (!call->input(1, "nsides", &arg_nsides)) {
        return false;
    }

    cv::Mat arg_approxCurve;
    if (!call->output(2, "approxCurve", &arg_approxCurve)) {
        return false;
    }

    float arg_epsilon_percentage = -1.0;
    if (!call->optional(3, "epsilon_percentage", &arg_epsilon_percentage)) {
        return false;
    }

    bool arg_ensure_convex = true;
    if (!call->optional(4, "ensure_convex", &arg_ensure_convex)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::approxPolyN(arg_curve, arg_approxCurve, arg_nsides, arg_epsilon_percentage, arg_ensure_convex);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_approxCurve, 2) });
    return true;
}

// cv.approxPolyN: its variants in their order.
js::Value fn_approxPolyN(js::Args args) {
    cvjs::Call call(args, "approxPolyN");
    js::Value result;
    if (approxPolyN_0(&call, &result)) {
        return result;
    }

    return call.refused("  approxPolyN(curve, nsides[, approxCurve[, epsilon_percentage[, ensure_convex]]]) -> approxCurve");
}

// arcLength(curve, closed) -> retval
bool arcLength_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 2
    if (!call->hasArguments(2, 2)) {
        return false;
    }

    cv::Mat arg_curve;
    if (!call->input(0, "curve", &arg_curve)) {
        return false;
    }

    bool arg_closed;
    if (!call->input(1, "closed", &arg_closed)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::arcLength(arg_curve, arg_closed);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.arcLength: its variants in their order.
js::Value fn_arcLength(js::Args args) {
    cvjs::Call call(args, "arcLength");
    js::Value result;
    if (arcLength_0(&call, &result)) {
        return result;
    }

    return call.refused("  arcLength(curve, closed) -> retval");
}

// boundingRect(array) -> retval
bool boundingRect_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    cv::Mat arg_array;
    if (!call->input(0, "array", &arg_array)) {
        return false;
    }

    cv::Rect retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Rect)cv::boundingRect(arg_array);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.boundingRect: its variants in their order.
js::Value fn_boundingRect(js::Args args) {
    cvjs::Call call(args, "boundingRect");
    js::Value result;
    if (boundingRect_0(&call, &result)) {
        return result;
    }

    return call.refused("  boundingRect(array) -> retval");
}

// contourArea(contour[, oriented]) -> retval
bool contourArea_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_contour;
    if (!call->input(0, "contour", &arg_contour)) {
        return false;
    }

    bool arg_oriented = false;
    if (!call->optional(1, "oriented", &arg_oriented)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::contourArea(arg_contour, arg_oriented);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.contourArea: its variants in their order.
js::Value fn_contourArea(js::Args args) {
    cvjs::Call call(args, "contourArea");
    js::Value result;
    if (contourArea_0(&call, &result)) {
        return result;
    }

    return call.refused("  contourArea(contour[, oriented]) -> retval");
}

// minAreaRect(points) -> retval
bool minAreaRect_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    cv::Mat arg_points;
    if (!call->input(0, "points", &arg_points)) {
        return false;
    }

    cv::RotatedRect retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::RotatedRect)cv::minAreaRect(arg_points);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.minAreaRect: its variants in their order.
js::Value fn_minAreaRect(js::Args args) {
    cvjs::Call call(args, "minAreaRect");
    js::Value result;
    if (minAreaRect_0(&call, &result)) {
        return result;
    }

    return call.refused("  minAreaRect(points) -> retval");
}

// boxPoints(box[, points]) -> points
bool boxPoints_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::RotatedRect arg_box;
    if (!call->input(0, "box", &arg_box)) {
        return false;
    }

    cv::Mat arg_points;
    if (!call->output(1, "points", &arg_points)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::boxPoints(arg_box, arg_points);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_points, 1) });
    return true;
}

// cv.boxPoints: its variants in their order.
js::Value fn_boxPoints(js::Args args) {
    cvjs::Call call(args, "boxPoints");
    js::Value result;
    if (boxPoints_0(&call, &result)) {
        return result;
    }

    return call.refused("  boxPoints(box[, points]) -> points");
}

// minEnclosingCircle(points) -> center, radius
bool minEnclosingCircle_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    cv::Mat arg_points;
    if (!call->input(0, "points", &arg_points)) {
        return false;
    }

    cv::Point2f arg_center{};
    float arg_radius{};
    // the call
    bool ran = call->run([&]() {
        cv::minEnclosingCircle(arg_points, arg_center, arg_radius);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_center), call->value(arg_radius) });
    return true;
}

// cv.minEnclosingCircle: its variants in their order.
js::Value fn_minEnclosingCircle(js::Args args) {
    cvjs::Call call(args, "minEnclosingCircle");
    js::Value result;
    if (minEnclosingCircle_0(&call, &result)) {
        return result;
    }

    return call.refused("  minEnclosingCircle(points) -> center, radius");
}

// minEnclosingTriangle(points[, triangle]) -> retval, triangle
bool minEnclosingTriangle_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_points;
    if (!call->input(0, "points", &arg_points)) {
        return false;
    }

    cv::Mat arg_triangle;
    if (!call->output(1, "triangle", &arg_triangle)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::minEnclosingTriangle(arg_points, arg_triangle);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_triangle, 1) });
    return true;
}

// cv.minEnclosingTriangle: its variants in their order.
js::Value fn_minEnclosingTriangle(js::Args args) {
    cvjs::Call call(args, "minEnclosingTriangle");
    js::Value result;
    if (minEnclosingTriangle_0(&call, &result)) {
        return result;
    }

    return call.refused("  minEnclosingTriangle(points[, triangle]) -> retval, triangle");
}

// minEnclosingConvexPolygon(points, k[, polygon]) -> retval, polygon
bool minEnclosingConvexPolygon_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_points;
    if (!call->input(0, "points", &arg_points)) {
        return false;
    }

    int arg_k;
    if (!call->input(1, "k", &arg_k)) {
        return false;
    }

    cv::Mat arg_polygon;
    if (!call->output(2, "polygon", &arg_polygon)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::minEnclosingConvexPolygon(arg_points, arg_polygon, arg_k);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_polygon, 2) });
    return true;
}

// cv.minEnclosingConvexPolygon: its variants in their order.
js::Value fn_minEnclosingConvexPolygon(js::Args args) {
    cvjs::Call call(args, "minEnclosingConvexPolygon");
    js::Value result;
    if (minEnclosingConvexPolygon_0(&call, &result)) {
        return result;
    }

    return call.refused("  minEnclosingConvexPolygon(points, k[, polygon]) -> retval, polygon");
}

// matchShapes(contour1, contour2, method, parameter) -> retval
bool matchShapes_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 4
    if (!call->hasArguments(4, 4)) {
        return false;
    }

    cv::Mat arg_contour1;
    if (!call->input(0, "contour1", &arg_contour1)) {
        return false;
    }

    cv::Mat arg_contour2;
    if (!call->input(1, "contour2", &arg_contour2)) {
        return false;
    }

    int arg_method;
    if (!call->input(2, "method", &arg_method)) {
        return false;
    }

    double arg_parameter;
    if (!call->input(3, "parameter", &arg_parameter)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::matchShapes(arg_contour1, arg_contour2, arg_method, arg_parameter);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.matchShapes: its variants in their order.
js::Value fn_matchShapes(js::Args args) {
    cvjs::Call call(args, "matchShapes");
    js::Value result;
    if (matchShapes_0(&call, &result)) {
        return result;
    }

    return call.refused("  matchShapes(contour1, contour2, method, parameter) -> retval");
}

// convexHull(points[, hull[, clockwise[, returnPoints]]]) -> hull
bool convexHull_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 4
    if (!call->hasArguments(1, 4)) {
        return false;
    }

    cv::Mat arg_points;
    if (!call->input(0, "points", &arg_points)) {
        return false;
    }

    cv::Mat arg_hull;
    if (!call->output(1, "hull", &arg_hull)) {
        return false;
    }

    bool arg_clockwise = false;
    if (!call->optional(2, "clockwise", &arg_clockwise)) {
        return false;
    }

    bool arg_returnPoints = true;
    if (!call->optional(3, "returnPoints", &arg_returnPoints)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::convexHull(arg_points, arg_hull, arg_clockwise, arg_returnPoints);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_hull, 1) });
    return true;
}

// cv.convexHull: its variants in their order.
js::Value fn_convexHull(js::Args args) {
    cvjs::Call call(args, "convexHull");
    js::Value result;
    if (convexHull_0(&call, &result)) {
        return result;
    }

    return call.refused("  convexHull(points[, hull[, clockwise[, returnPoints]]]) -> hull");
}

// convexityDefects(contour, convexhull[, convexityDefects]) -> convexityDefects
bool convexityDefects_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_contour;
    if (!call->input(0, "contour", &arg_contour)) {
        return false;
    }

    cv::Mat arg_convexhull;
    if (!call->input(1, "convexhull", &arg_convexhull)) {
        return false;
    }

    cv::Mat arg_convexityDefects;
    if (!call->output(2, "convexityDefects", &arg_convexityDefects)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::convexityDefects(arg_contour, arg_convexhull, arg_convexityDefects);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_convexityDefects, 2) });
    return true;
}

// cv.convexityDefects: its variants in their order.
js::Value fn_convexityDefects(js::Args args) {
    cvjs::Call call(args, "convexityDefects");
    js::Value result;
    if (convexityDefects_0(&call, &result)) {
        return result;
    }

    return call.refused("  convexityDefects(contour, convexhull[, convexityDefects]) -> convexityDefects");
}

// isContourConvex(contour) -> retval
bool isContourConvex_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    cv::Mat arg_contour;
    if (!call->input(0, "contour", &arg_contour)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)cv::isContourConvex(arg_contour);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.isContourConvex: its variants in their order.
js::Value fn_isContourConvex(js::Args args) {
    cvjs::Call call(args, "isContourConvex");
    js::Value result;
    if (isContourConvex_0(&call, &result)) {
        return result;
    }

    return call.refused("  isContourConvex(contour) -> retval");
}

// intersectConvexConvex(p1, p2[, p12[, handleNested]]) -> retval, p12
bool intersectConvexConvex_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 4
    if (!call->hasArguments(2, 4)) {
        return false;
    }

    cv::Mat arg_p1;
    if (!call->input(0, "p1", &arg_p1)) {
        return false;
    }

    cv::Mat arg_p2;
    if (!call->input(1, "p2", &arg_p2)) {
        return false;
    }

    cv::Mat arg_p12;
    if (!call->output(2, "p12", &arg_p12)) {
        return false;
    }

    bool arg_handleNested = true;
    if (!call->optional(3, "handleNested", &arg_handleNested)) {
        return false;
    }

    float retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (float)cv::intersectConvexConvex(arg_p1, arg_p2, arg_p12, arg_handleNested);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_p12, 2) });
    return true;
}

// cv.intersectConvexConvex: its variants in their order.
js::Value fn_intersectConvexConvex(js::Args args) {
    cvjs::Call call(args, "intersectConvexConvex");
    js::Value result;
    if (intersectConvexConvex_0(&call, &result)) {
        return result;
    }

    return call.refused("  intersectConvexConvex(p1, p2[, p12[, handleNested]]) -> retval, p12");
}

// fitEllipse(points) -> retval
bool fitEllipse_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    cv::Mat arg_points;
    if (!call->input(0, "points", &arg_points)) {
        return false;
    }

    cv::RotatedRect retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::RotatedRect)cv::fitEllipse(arg_points);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.fitEllipse: its variants in their order.
js::Value fn_fitEllipse(js::Args args) {
    cvjs::Call call(args, "fitEllipse");
    js::Value result;
    if (fitEllipse_0(&call, &result)) {
        return result;
    }

    return call.refused("  fitEllipse(points) -> retval");
}

// fitEllipseAMS(points) -> retval
bool fitEllipseAMS_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    cv::Mat arg_points;
    if (!call->input(0, "points", &arg_points)) {
        return false;
    }

    cv::RotatedRect retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::RotatedRect)cv::fitEllipseAMS(arg_points);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.fitEllipseAMS: its variants in their order.
js::Value fn_fitEllipseAMS(js::Args args) {
    cvjs::Call call(args, "fitEllipseAMS");
    js::Value result;
    if (fitEllipseAMS_0(&call, &result)) {
        return result;
    }

    return call.refused("  fitEllipseAMS(points) -> retval");
}

// fitEllipseDirect(points) -> retval
bool fitEllipseDirect_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    cv::Mat arg_points;
    if (!call->input(0, "points", &arg_points)) {
        return false;
    }

    cv::RotatedRect retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::RotatedRect)cv::fitEllipseDirect(arg_points);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.fitEllipseDirect: its variants in their order.
js::Value fn_fitEllipseDirect(js::Args args) {
    cvjs::Call call(args, "fitEllipseDirect");
    js::Value result;
    if (fitEllipseDirect_0(&call, &result)) {
        return result;
    }

    return call.refused("  fitEllipseDirect(points) -> retval");
}

// getClosestEllipsePoints(ellipse_params, points[, closest_pts]) -> closest_pts
bool getClosestEllipsePoints_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::RotatedRect arg_ellipse_params;
    if (!call->input(0, "ellipse_params", &arg_ellipse_params)) {
        return false;
    }

    cv::Mat arg_points;
    if (!call->input(1, "points", &arg_points)) {
        return false;
    }

    cv::Mat arg_closest_pts;
    if (!call->output(2, "closest_pts", &arg_closest_pts)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::getClosestEllipsePoints(arg_ellipse_params, arg_points, arg_closest_pts);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_closest_pts, 2) });
    return true;
}

// cv.getClosestEllipsePoints: its variants in their order.
js::Value fn_getClosestEllipsePoints(js::Args args) {
    cvjs::Call call(args, "getClosestEllipsePoints");
    js::Value result;
    if (getClosestEllipsePoints_0(&call, &result)) {
        return result;
    }

    return call.refused("  getClosestEllipsePoints(ellipse_params, points[, closest_pts]) -> closest_pts");
}

// fitLine(points, distType, param, reps, aeps[, line]) -> line
bool fitLine_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 5 to 6
    if (!call->hasArguments(5, 6)) {
        return false;
    }

    cv::Mat arg_points;
    if (!call->input(0, "points", &arg_points)) {
        return false;
    }

    int arg_distType;
    if (!call->input(1, "distType", &arg_distType)) {
        return false;
    }

    double arg_param;
    if (!call->input(2, "param", &arg_param)) {
        return false;
    }

    double arg_reps;
    if (!call->input(3, "reps", &arg_reps)) {
        return false;
    }

    double arg_aeps;
    if (!call->input(4, "aeps", &arg_aeps)) {
        return false;
    }

    cv::Mat arg_line;
    if (!call->output(5, "line", &arg_line)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::fitLine(arg_points, arg_line, arg_distType, arg_param, arg_reps, arg_aeps);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_line, 5) });
    return true;
}

// cv.fitLine: its variants in their order.
js::Value fn_fitLine(js::Args args) {
    cvjs::Call call(args, "fitLine");
    js::Value result;
    if (fitLine_0(&call, &result)) {
        return result;
    }

    return call.refused("  fitLine(points, distType, param, reps, aeps[, line]) -> line");
}

// pointPolygonTest(contour, pt, measureDist) -> retval
bool pointPolygonTest_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 3
    if (!call->hasArguments(3, 3)) {
        return false;
    }

    cv::Mat arg_contour;
    if (!call->input(0, "contour", &arg_contour)) {
        return false;
    }

    cv::Point2f arg_pt;
    if (!call->input(1, "pt", &arg_pt)) {
        return false;
    }

    bool arg_measureDist;
    if (!call->input(2, "measureDist", &arg_measureDist)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::pointPolygonTest(arg_contour, arg_pt, arg_measureDist);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.pointPolygonTest: its variants in their order.
js::Value fn_pointPolygonTest(js::Args args) {
    cvjs::Call call(args, "pointPolygonTest");
    js::Value result;
    if (pointPolygonTest_0(&call, &result)) {
        return result;
    }

    return call.refused("  pointPolygonTest(contour, pt, measureDist) -> retval");
}

// rotatedRectangleIntersection(rect1, rect2[, intersectingRegion]) -> retval, intersectingRegion
bool rotatedRectangleIntersection_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::RotatedRect arg_rect1;
    if (!call->input(0, "rect1", &arg_rect1)) {
        return false;
    }

    cv::RotatedRect arg_rect2;
    if (!call->input(1, "rect2", &arg_rect2)) {
        return false;
    }

    cv::Mat arg_intersectingRegion;
    if (!call->output(2, "intersectingRegion", &arg_intersectingRegion)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)cv::rotatedRectangleIntersection(arg_rect1, arg_rect2, arg_intersectingRegion);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_intersectingRegion, 2) });
    return true;
}

// cv.rotatedRectangleIntersection: its variants in their order.
js::Value fn_rotatedRectangleIntersection(js::Args args) {
    cvjs::Call call(args, "rotatedRectangleIntersection");
    js::Value result;
    if (rotatedRectangleIntersection_0(&call, &result)) {
        return result;
    }

    return call.refused("  rotatedRectangleIntersection(rect1, rect2[, intersectingRegion]) -> retval, intersectingRegion");
}

// createGeneralizedHoughBallard() -> retval
bool createGeneralizedHoughBallard_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    cv::Ptr<cv::GeneralizedHoughBallard> retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Ptr<cv::GeneralizedHoughBallard>)cv::createGeneralizedHoughBallard();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ wrapObject<jscv::GeneralizedHoughBallard>(call, retval) });
    return true;
}

// cv.createGeneralizedHoughBallard: its variants in their order.
js::Value fn_createGeneralizedHoughBallard(js::Args args) {
    cvjs::Call call(args, "createGeneralizedHoughBallard");
    js::Value result;
    if (createGeneralizedHoughBallard_0(&call, &result)) {
        return result;
    }

    return call.refused("  createGeneralizedHoughBallard() -> retval");
}

// createGeneralizedHoughGuil() -> retval
bool createGeneralizedHoughGuil_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    cv::Ptr<cv::GeneralizedHoughGuil> retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Ptr<cv::GeneralizedHoughGuil>)cv::createGeneralizedHoughGuil();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ wrapObject<jscv::GeneralizedHoughGuil>(call, retval) });
    return true;
}

// cv.createGeneralizedHoughGuil: its variants in their order.
js::Value fn_createGeneralizedHoughGuil(js::Args args) {
    cvjs::Call call(args, "createGeneralizedHoughGuil");
    js::Value result;
    if (createGeneralizedHoughGuil_0(&call, &result)) {
        return result;
    }

    return call.refused("  createGeneralizedHoughGuil() -> retval");
}

// applyColorMap(src, colormap[, dst]) -> dst
bool applyColorMap_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    int arg_colormap;
    if (!call->input(1, "colormap", &arg_colormap)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::applyColorMap(arg_src, arg_dst, arg_colormap);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// applyColorMap(src, userColor[, dst]) -> dst
bool applyColorMap_1(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_userColor;
    if (!call->input(1, "userColor", &arg_userColor)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(2, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::applyColorMap(arg_src, arg_dst, arg_userColor);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 2) });
    return true;
}

// cv.applyColorMap: its variants in their order.
js::Value fn_applyColorMap(js::Args args) {
    cvjs::Call call(args, "applyColorMap");
    js::Value result;
    if (applyColorMap_0(&call, &result)) {
        return result;
    }

    if (applyColorMap_1(&call, &result)) {
        return result;
    }

    return call.refused("  applyColorMap(src, colormap[, dst]) -> dst\n  applyColorMap(src, userColor[, dst]) -> dst");
}

// line(img, pt1, pt2, color[, thickness[, lineType[, shift]]]) -> img
bool line_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 7
    if (!call->hasArguments(4, 7)) {
        return false;
    }

    cv::Mat arg_img;
    if (!call->input(0, "img", &arg_img)) {
        return false;
    }

    cv::Point arg_pt1;
    if (!call->input(1, "pt1", &arg_pt1)) {
        return false;
    }

    cv::Point arg_pt2;
    if (!call->input(2, "pt2", &arg_pt2)) {
        return false;
    }

    cv::Scalar arg_color;
    if (!call->input(3, "color", &arg_color)) {
        return false;
    }

    int arg_thickness = 1;
    if (!call->optional(4, "thickness", &arg_thickness)) {
        return false;
    }

    int arg_lineType = LINE_8;
    if (!call->optional(5, "lineType", &arg_lineType)) {
        return false;
    }

    int arg_shift = 0;
    if (!call->optional(6, "shift", &arg_shift)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::line(arg_img, arg_pt1, arg_pt2, arg_color, arg_thickness, arg_lineType, arg_shift);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_img, 0) });
    return true;
}

// cv.line: its variants in their order.
js::Value fn_line(js::Args args) {
    cvjs::Call call(args, "line");
    js::Value result;
    if (line_0(&call, &result)) {
        return result;
    }

    return call.refused("  line(img, pt1, pt2, color[, thickness[, lineType[, shift]]]) -> img");
}

// arrowedLine(img, pt1, pt2, color[, thickness[, line_type[, shift[, tipLength]]]]) -> img
bool arrowedLine_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 8
    if (!call->hasArguments(4, 8)) {
        return false;
    }

    cv::Mat arg_img;
    if (!call->input(0, "img", &arg_img)) {
        return false;
    }

    cv::Point arg_pt1;
    if (!call->input(1, "pt1", &arg_pt1)) {
        return false;
    }

    cv::Point arg_pt2;
    if (!call->input(2, "pt2", &arg_pt2)) {
        return false;
    }

    cv::Scalar arg_color;
    if (!call->input(3, "color", &arg_color)) {
        return false;
    }

    int arg_thickness = 1;
    if (!call->optional(4, "thickness", &arg_thickness)) {
        return false;
    }

    int arg_line_type = 8;
    if (!call->optional(5, "line_type", &arg_line_type)) {
        return false;
    }

    int arg_shift = 0;
    if (!call->optional(6, "shift", &arg_shift)) {
        return false;
    }

    double arg_tipLength = 0.1;
    if (!call->optional(7, "tipLength", &arg_tipLength)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::arrowedLine(arg_img, arg_pt1, arg_pt2, arg_color, arg_thickness, arg_line_type, arg_shift, arg_tipLength);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_img, 0) });
    return true;
}

// cv.arrowedLine: its variants in their order.
js::Value fn_arrowedLine(js::Args args) {
    cvjs::Call call(args, "arrowedLine");
    js::Value result;
    if (arrowedLine_0(&call, &result)) {
        return result;
    }

    return call.refused("  arrowedLine(img, pt1, pt2, color[, thickness[, line_type[, shift[, tipLength]]]]) -> img");
}

// rectangle(img, pt1, pt2, color[, thickness[, lineType[, shift]]]) -> img
bool rectangle_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 7
    if (!call->hasArguments(4, 7)) {
        return false;
    }

    cv::Mat arg_img;
    if (!call->input(0, "img", &arg_img)) {
        return false;
    }

    cv::Point arg_pt1;
    if (!call->input(1, "pt1", &arg_pt1)) {
        return false;
    }

    cv::Point arg_pt2;
    if (!call->input(2, "pt2", &arg_pt2)) {
        return false;
    }

    cv::Scalar arg_color;
    if (!call->input(3, "color", &arg_color)) {
        return false;
    }

    int arg_thickness = 1;
    if (!call->optional(4, "thickness", &arg_thickness)) {
        return false;
    }

    int arg_lineType = LINE_8;
    if (!call->optional(5, "lineType", &arg_lineType)) {
        return false;
    }

    int arg_shift = 0;
    if (!call->optional(6, "shift", &arg_shift)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::rectangle(arg_img, arg_pt1, arg_pt2, arg_color, arg_thickness, arg_lineType, arg_shift);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_img, 0) });
    return true;
}

// rectangle(img, rec, color[, thickness[, lineType[, shift]]]) -> img
bool rectangle_1(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 6
    if (!call->hasArguments(3, 6)) {
        return false;
    }

    cv::Mat arg_img;
    if (!call->input(0, "img", &arg_img)) {
        return false;
    }

    cv::Rect arg_rec;
    if (!call->input(1, "rec", &arg_rec)) {
        return false;
    }

    cv::Scalar arg_color;
    if (!call->input(2, "color", &arg_color)) {
        return false;
    }

    int arg_thickness = 1;
    if (!call->optional(3, "thickness", &arg_thickness)) {
        return false;
    }

    int arg_lineType = LINE_8;
    if (!call->optional(4, "lineType", &arg_lineType)) {
        return false;
    }

    int arg_shift = 0;
    if (!call->optional(5, "shift", &arg_shift)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::rectangle(arg_img, arg_rec, arg_color, arg_thickness, arg_lineType, arg_shift);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_img, 0) });
    return true;
}

// cv.rectangle: its variants in their order.
js::Value fn_rectangle(js::Args args) {
    cvjs::Call call(args, "rectangle");
    js::Value result;
    if (rectangle_0(&call, &result)) {
        return result;
    }

    if (rectangle_1(&call, &result)) {
        return result;
    }

    return call.refused("  rectangle(img, pt1, pt2, color[, thickness[, lineType[, shift]]]) -> img\n  rectangle(img, rec, color[, thickness[, lineType[, shift]]]) -> img");
}

// circle(img, center, radius, color[, thickness[, lineType[, shift]]]) -> img
bool circle_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 7
    if (!call->hasArguments(4, 7)) {
        return false;
    }

    cv::Mat arg_img;
    if (!call->input(0, "img", &arg_img)) {
        return false;
    }

    cv::Point arg_center;
    if (!call->input(1, "center", &arg_center)) {
        return false;
    }

    int arg_radius;
    if (!call->input(2, "radius", &arg_radius)) {
        return false;
    }

    cv::Scalar arg_color;
    if (!call->input(3, "color", &arg_color)) {
        return false;
    }

    int arg_thickness = 1;
    if (!call->optional(4, "thickness", &arg_thickness)) {
        return false;
    }

    int arg_lineType = LINE_8;
    if (!call->optional(5, "lineType", &arg_lineType)) {
        return false;
    }

    int arg_shift = 0;
    if (!call->optional(6, "shift", &arg_shift)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::circle(arg_img, arg_center, arg_radius, arg_color, arg_thickness, arg_lineType, arg_shift);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_img, 0) });
    return true;
}

// cv.circle: its variants in their order.
js::Value fn_circle(js::Args args) {
    cvjs::Call call(args, "circle");
    js::Value result;
    if (circle_0(&call, &result)) {
        return result;
    }

    return call.refused("  circle(img, center, radius, color[, thickness[, lineType[, shift]]]) -> img");
}

// ellipse(img, center, axes, angle, startAngle, endAngle, color[, thickness[, lineType[, shift]]]) -> img
bool ellipse_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 7 to 10
    if (!call->hasArguments(7, 10)) {
        return false;
    }

    cv::Mat arg_img;
    if (!call->input(0, "img", &arg_img)) {
        return false;
    }

    cv::Point arg_center;
    if (!call->input(1, "center", &arg_center)) {
        return false;
    }

    cv::Size arg_axes;
    if (!call->input(2, "axes", &arg_axes)) {
        return false;
    }

    double arg_angle;
    if (!call->input(3, "angle", &arg_angle)) {
        return false;
    }

    double arg_startAngle;
    if (!call->input(4, "startAngle", &arg_startAngle)) {
        return false;
    }

    double arg_endAngle;
    if (!call->input(5, "endAngle", &arg_endAngle)) {
        return false;
    }

    cv::Scalar arg_color;
    if (!call->input(6, "color", &arg_color)) {
        return false;
    }

    int arg_thickness = 1;
    if (!call->optional(7, "thickness", &arg_thickness)) {
        return false;
    }

    int arg_lineType = LINE_8;
    if (!call->optional(8, "lineType", &arg_lineType)) {
        return false;
    }

    int arg_shift = 0;
    if (!call->optional(9, "shift", &arg_shift)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::ellipse(arg_img, arg_center, arg_axes, arg_angle, arg_startAngle, arg_endAngle, arg_color, arg_thickness, arg_lineType, arg_shift);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_img, 0) });
    return true;
}

// ellipse(img, box, color[, thickness[, lineType]]) -> img
bool ellipse_1(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 5
    if (!call->hasArguments(3, 5)) {
        return false;
    }

    cv::Mat arg_img;
    if (!call->input(0, "img", &arg_img)) {
        return false;
    }

    cv::RotatedRect arg_box;
    if (!call->input(1, "box", &arg_box)) {
        return false;
    }

    cv::Scalar arg_color;
    if (!call->input(2, "color", &arg_color)) {
        return false;
    }

    int arg_thickness = 1;
    if (!call->optional(3, "thickness", &arg_thickness)) {
        return false;
    }

    int arg_lineType = LINE_8;
    if (!call->optional(4, "lineType", &arg_lineType)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::ellipse(arg_img, arg_box, arg_color, arg_thickness, arg_lineType);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_img, 0) });
    return true;
}

// cv.ellipse: its variants in their order.
js::Value fn_ellipse(js::Args args) {
    cvjs::Call call(args, "ellipse");
    js::Value result;
    if (ellipse_0(&call, &result)) {
        return result;
    }

    if (ellipse_1(&call, &result)) {
        return result;
    }

    return call.refused("  ellipse(img, center, axes, angle, startAngle, endAngle, color[, thickness[, lineType[, shift]]]) -> img\n  ellipse(img, box, color[, thickness[, lineType]]) -> img");
}

// drawMarker(img, position, color[, markerType[, markerSize[, thickness[, line_type]]]]) -> img
bool drawMarker_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 7
    if (!call->hasArguments(3, 7)) {
        return false;
    }

    cv::Mat arg_img;
    if (!call->input(0, "img", &arg_img)) {
        return false;
    }

    cv::Point arg_position;
    if (!call->input(1, "position", &arg_position)) {
        return false;
    }

    cv::Scalar arg_color;
    if (!call->input(2, "color", &arg_color)) {
        return false;
    }

    int arg_markerType = MARKER_CROSS;
    if (!call->optional(3, "markerType", &arg_markerType)) {
        return false;
    }

    int arg_markerSize = 20;
    if (!call->optional(4, "markerSize", &arg_markerSize)) {
        return false;
    }

    int arg_thickness = 1;
    if (!call->optional(5, "thickness", &arg_thickness)) {
        return false;
    }

    int arg_line_type = 8;
    if (!call->optional(6, "line_type", &arg_line_type)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::drawMarker(arg_img, arg_position, arg_color, arg_markerType, arg_markerSize, arg_thickness, arg_line_type);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_img, 0) });
    return true;
}

// cv.drawMarker: its variants in their order.
js::Value fn_drawMarker(js::Args args) {
    cvjs::Call call(args, "drawMarker");
    js::Value result;
    if (drawMarker_0(&call, &result)) {
        return result;
    }

    return call.refused("  drawMarker(img, position, color[, markerType[, markerSize[, thickness[, line_type]]]]) -> img");
}

// fillConvexPoly(img, points, color[, lineType[, shift]]) -> img
bool fillConvexPoly_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 5
    if (!call->hasArguments(3, 5)) {
        return false;
    }

    cv::Mat arg_img;
    if (!call->input(0, "img", &arg_img)) {
        return false;
    }

    cv::Mat arg_points;
    if (!call->input(1, "points", &arg_points)) {
        return false;
    }

    cv::Scalar arg_color;
    if (!call->input(2, "color", &arg_color)) {
        return false;
    }

    int arg_lineType = LINE_8;
    if (!call->optional(3, "lineType", &arg_lineType)) {
        return false;
    }

    int arg_shift = 0;
    if (!call->optional(4, "shift", &arg_shift)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::fillConvexPoly(arg_img, arg_points, arg_color, arg_lineType, arg_shift);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_img, 0) });
    return true;
}

// cv.fillConvexPoly: its variants in their order.
js::Value fn_fillConvexPoly(js::Args args) {
    cvjs::Call call(args, "fillConvexPoly");
    js::Value result;
    if (fillConvexPoly_0(&call, &result)) {
        return result;
    }

    return call.refused("  fillConvexPoly(img, points, color[, lineType[, shift]]) -> img");
}

// fillPoly(img, pts, color[, lineType[, shift[, offset]]]) -> img
bool fillPoly_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 6
    if (!call->hasArguments(3, 6)) {
        return false;
    }

    cv::Mat arg_img;
    if (!call->input(0, "img", &arg_img)) {
        return false;
    }

    std::vector<cv::Mat> arg_pts;
    if (!call->input(1, "pts", &arg_pts)) {
        return false;
    }

    cv::Scalar arg_color;
    if (!call->input(2, "color", &arg_color)) {
        return false;
    }

    int arg_lineType = LINE_8;
    if (!call->optional(3, "lineType", &arg_lineType)) {
        return false;
    }

    int arg_shift = 0;
    if (!call->optional(4, "shift", &arg_shift)) {
        return false;
    }

    cv::Point arg_offset = Point();
    if (!call->optional(5, "offset", &arg_offset)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::fillPoly(arg_img, arg_pts, arg_color, arg_lineType, arg_shift, arg_offset);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_img, 0) });
    return true;
}

// cv.fillPoly: its variants in their order.
js::Value fn_fillPoly(js::Args args) {
    cvjs::Call call(args, "fillPoly");
    js::Value result;
    if (fillPoly_0(&call, &result)) {
        return result;
    }

    return call.refused("  fillPoly(img, pts, color[, lineType[, shift[, offset]]]) -> img");
}

// polylines(img, pts, isClosed, color[, thickness[, lineType[, shift]]]) -> img
bool polylines_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 7
    if (!call->hasArguments(4, 7)) {
        return false;
    }

    cv::Mat arg_img;
    if (!call->input(0, "img", &arg_img)) {
        return false;
    }

    std::vector<cv::Mat> arg_pts;
    if (!call->input(1, "pts", &arg_pts)) {
        return false;
    }

    bool arg_isClosed;
    if (!call->input(2, "isClosed", &arg_isClosed)) {
        return false;
    }

    cv::Scalar arg_color;
    if (!call->input(3, "color", &arg_color)) {
        return false;
    }

    int arg_thickness = 1;
    if (!call->optional(4, "thickness", &arg_thickness)) {
        return false;
    }

    int arg_lineType = LINE_8;
    if (!call->optional(5, "lineType", &arg_lineType)) {
        return false;
    }

    int arg_shift = 0;
    if (!call->optional(6, "shift", &arg_shift)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::polylines(arg_img, arg_pts, arg_isClosed, arg_color, arg_thickness, arg_lineType, arg_shift);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_img, 0) });
    return true;
}

// cv.polylines: its variants in their order.
js::Value fn_polylines(js::Args args) {
    cvjs::Call call(args, "polylines");
    js::Value result;
    if (polylines_0(&call, &result)) {
        return result;
    }

    return call.refused("  polylines(img, pts, isClosed, color[, thickness[, lineType[, shift]]]) -> img");
}

// drawContours(image, contours, contourIdx, color[, thickness[, lineType[, hierarchy[, maxLevel[, offset]]]]]) -> image
bool drawContours_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 9
    if (!call->hasArguments(4, 9)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    std::vector<cv::Mat> arg_contours;
    if (!call->input(1, "contours", &arg_contours)) {
        return false;
    }

    int arg_contourIdx;
    if (!call->input(2, "contourIdx", &arg_contourIdx)) {
        return false;
    }

    cv::Scalar arg_color;
    if (!call->input(3, "color", &arg_color)) {
        return false;
    }

    int arg_thickness = 1;
    if (!call->optional(4, "thickness", &arg_thickness)) {
        return false;
    }

    int arg_lineType = LINE_8;
    if (!call->optional(5, "lineType", &arg_lineType)) {
        return false;
    }

    cv::Mat arg_hierarchy = Mat();
    if (!call->optional(6, "hierarchy", &arg_hierarchy)) {
        return false;
    }

    int arg_maxLevel = INT_MAX;
    if (!call->optional(7, "maxLevel", &arg_maxLevel)) {
        return false;
    }

    cv::Point arg_offset = Point();
    if (!call->optional(8, "offset", &arg_offset)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::drawContours(arg_image, arg_contours, arg_contourIdx, arg_color, arg_thickness, arg_lineType, arg_hierarchy, arg_maxLevel, arg_offset);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_image, 0) });
    return true;
}

// cv.drawContours: its variants in their order.
js::Value fn_drawContours(js::Args args) {
    cvjs::Call call(args, "drawContours");
    js::Value result;
    if (drawContours_0(&call, &result)) {
        return result;
    }

    return call.refused("  drawContours(image, contours, contourIdx, color[, thickness[, lineType[, hierarchy[, maxLevel[, offset]]]]]) -> image");
}

// clipLine(imgRect, pt1, pt2) -> retval, pt1, pt2
bool clipLine_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 3 to 3
    if (!call->hasArguments(3, 3)) {
        return false;
    }

    cv::Rect arg_imgRect;
    if (!call->input(0, "imgRect", &arg_imgRect)) {
        return false;
    }

    cv::Point arg_pt1;
    if (!call->input(1, "pt1", &arg_pt1)) {
        return false;
    }

    cv::Point arg_pt2;
    if (!call->input(2, "pt2", &arg_pt2)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)cv::clipLine(arg_imgRect, arg_pt1, arg_pt2);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_pt1), call->value(arg_pt2) });
    return true;
}

// cv.clipLine: its variants in their order.
js::Value fn_clipLine(js::Args args) {
    cvjs::Call call(args, "clipLine");
    js::Value result;
    if (clipLine_0(&call, &result)) {
        return result;
    }

    return call.refused("  clipLine(imgRect, pt1, pt2) -> retval, pt1, pt2");
}

// ellipse2Poly(center, axes, angle, arcStart, arcEnd, delta) -> pts
bool ellipse2Poly_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 6 to 6
    if (!call->hasArguments(6, 6)) {
        return false;
    }

    cv::Point arg_center;
    if (!call->input(0, "center", &arg_center)) {
        return false;
    }

    cv::Size arg_axes;
    if (!call->input(1, "axes", &arg_axes)) {
        return false;
    }

    int arg_angle;
    if (!call->input(2, "angle", &arg_angle)) {
        return false;
    }

    int arg_arcStart;
    if (!call->input(3, "arcStart", &arg_arcStart)) {
        return false;
    }

    int arg_arcEnd;
    if (!call->input(4, "arcEnd", &arg_arcEnd)) {
        return false;
    }

    int arg_delta;
    if (!call->input(5, "delta", &arg_delta)) {
        return false;
    }

    std::vector<cv::Point> arg_pts{};
    // the call
    bool ran = call->run([&]() {
        cv::ellipse2Poly(arg_center, arg_axes, arg_angle, arg_arcStart, arg_arcEnd, arg_delta, arg_pts);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_pts) });
    return true;
}

// cv.ellipse2Poly: its variants in their order.
js::Value fn_ellipse2Poly(js::Args args) {
    cvjs::Call call(args, "ellipse2Poly");
    js::Value result;
    if (ellipse2Poly_0(&call, &result)) {
        return result;
    }

    return call.refused("  ellipse2Poly(center, axes, angle, arcStart, arcEnd, delta) -> pts");
}

// putText(img, text, org, fontFace, fontScale, color[, thickness[, lineType[, bottomLeftOrigin]]]) -> img
bool putText_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 6 to 9
    if (!call->hasArguments(6, 9)) {
        return false;
    }

    cv::Mat arg_img;
    if (!call->input(0, "img", &arg_img)) {
        return false;
    }

    std::string arg_text;
    if (!call->input(1, "text", &arg_text)) {
        return false;
    }

    cv::Point arg_org;
    if (!call->input(2, "org", &arg_org)) {
        return false;
    }

    int arg_fontFace;
    if (!call->input(3, "fontFace", &arg_fontFace)) {
        return false;
    }

    double arg_fontScale;
    if (!call->input(4, "fontScale", &arg_fontScale)) {
        return false;
    }

    cv::Scalar arg_color;
    if (!call->input(5, "color", &arg_color)) {
        return false;
    }

    int arg_thickness = 1;
    if (!call->optional(6, "thickness", &arg_thickness)) {
        return false;
    }

    int arg_lineType = LINE_8;
    if (!call->optional(7, "lineType", &arg_lineType)) {
        return false;
    }

    bool arg_bottomLeftOrigin = false;
    if (!call->optional(8, "bottomLeftOrigin", &arg_bottomLeftOrigin)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        cv::putText(arg_img, arg_text, arg_org, arg_fontFace, arg_fontScale, arg_color, arg_thickness, arg_lineType, arg_bottomLeftOrigin);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_img, 0) });
    return true;
}

// cv.putText: its variants in their order.
js::Value fn_putText(js::Args args) {
    cvjs::Call call(args, "putText");
    js::Value result;
    if (putText_0(&call, &result)) {
        return result;
    }

    return call.refused("  putText(img, text, org, fontFace, fontScale, color[, thickness[, lineType[, bottomLeftOrigin]]]) -> img");
}

// getTextSize(text, fontFace, fontScale, thickness) -> retval, baseLine
bool getTextSize_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 4 to 4
    if (!call->hasArguments(4, 4)) {
        return false;
    }

    std::string arg_text;
    if (!call->input(0, "text", &arg_text)) {
        return false;
    }

    int arg_fontFace;
    if (!call->input(1, "fontFace", &arg_fontFace)) {
        return false;
    }

    double arg_fontScale;
    if (!call->input(2, "fontScale", &arg_fontScale)) {
        return false;
    }

    int arg_thickness;
    if (!call->input(3, "thickness", &arg_thickness)) {
        return false;
    }

    int arg_baseLine{};
    cv::Size retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Size)cv::getTextSize(arg_text, arg_fontFace, arg_fontScale, arg_thickness, &arg_baseLine);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_baseLine) });
    return true;
}

// cv.getTextSize: its variants in their order.
js::Value fn_getTextSize(js::Args args) {
    cvjs::Call call(args, "getTextSize");
    js::Value result;
    if (getTextSize_0(&call, &result)) {
        return result;
    }

    return call.refused("  getTextSize(text, fontFace, fontScale, thickness) -> retval, baseLine");
}

// getFontScaleFromHeight(fontFace, pixelHeight[, thickness]) -> retval
bool getFontScaleFromHeight_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    int arg_fontFace;
    if (!call->input(0, "fontFace", &arg_fontFace)) {
        return false;
    }

    int arg_pixelHeight;
    if (!call->input(1, "pixelHeight", &arg_pixelHeight)) {
        return false;
    }

    int arg_thickness = 1;
    if (!call->optional(2, "thickness", &arg_thickness)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)cv::getFontScaleFromHeight(arg_fontFace, arg_pixelHeight, arg_thickness);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.getFontScaleFromHeight: its variants in their order.
js::Value fn_getFontScaleFromHeight(js::Args args) {
    cvjs::Call call(args, "getFontScaleFromHeight");
    js::Value result;
    if (getFontScaleFromHeight_0(&call, &result)) {
        return result;
    }

    return call.refused("  getFontScaleFromHeight(fontFace, pixelHeight[, thickness]) -> retval");
}

// groupRectangles(rectList, groupThreshold[, eps]) -> rectList, weights
bool groupRectangles_0(cvjs::Call *call, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    std::vector<cv::Rect> arg_rectList;
    if (!call->input(0, "rectList", &arg_rectList)) {
        return false;
    }

    int arg_groupThreshold;
    if (!call->input(1, "groupThreshold", &arg_groupThreshold)) {
        return false;
    }

    double arg_eps = 0.2;
    if (!call->optional(2, "eps", &arg_eps)) {
        return false;
    }

    std::vector<int> arg_weights{};
    // the call
    bool ran = call->run([&]() {
        cv::groupRectangles(arg_rectList, arg_weights, arg_groupThreshold, arg_eps);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_rectList), call->value(arg_weights) });
    return true;
}

// cv.groupRectangles: its variants in their order.
js::Value fn_groupRectangles(js::Args args) {
    cvjs::Call call(args, "groupRectangles");
    js::Value result;
    if (groupRectangles_0(&call, &result)) {
        return result;
    }

    return call.refused("  groupRectangles(rectList, groupThreshold[, eps]) -> rectList, weights");
}

// CLAHE.clear()
bool CLAHE_clear_0(cvjs::Call *call, cv::CLAHE *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->clear();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.CLAHE.clear: its variants in their order.
js::Value method_CLAHE_clear(cv::CLAHE *self, js::Args args) {
    cvjs::Call call(args, "CLAHE.clear");
    if (self == nullptr) {
        return js::fail("cv.CLAHE.clear: the object is disposed");
    }

    js::Value result;
    if (CLAHE_clear_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CLAHE.clear()");
}

// CLAHE.write(fs)
bool CLAHE_write_0(cvjs::Call *call, cv::CLAHE *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    jscv::FileStorage *arg_fs = nullptr;
    if (!call->wrapper(0, "fs", "a FileStorage", &arg_fs)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->write(*arg_fs->object);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// CLAHE.write(fs, name)
bool CLAHE_write_1(cvjs::Call *call, cv::CLAHE *self, js::Value *result) {
    // its arguments: 2 to 2
    if (!call->hasArguments(2, 2)) {
        return false;
    }

    jscv::FileStorage *arg_fs = nullptr;
    if (!call->wrapper(0, "fs", "a FileStorage", &arg_fs)) {
        return false;
    }

    std::string arg_name;
    if (!call->input(1, "name", &arg_name)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->write(*arg_fs->object, arg_name);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.CLAHE.write: its variants in their order.
js::Value method_CLAHE_write(cv::CLAHE *self, js::Args args) {
    cvjs::Call call(args, "CLAHE.write");
    if (self == nullptr) {
        return js::fail("cv.CLAHE.write: the object is disposed");
    }

    js::Value result;
    if (CLAHE_write_0(&call, self, &result)) {
        return result;
    }

    if (CLAHE_write_1(&call, self, &result)) {
        return result;
    }

    return call.refused("  CLAHE.write(fs)\n  CLAHE.write(fs, name)");
}

// CLAHE.read(fn)
bool CLAHE_read_0(cvjs::Call *call, cv::CLAHE *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    jscv::FileNode *arg_fn = nullptr;
    if (!call->wrapper(0, "fn", "a FileNode", &arg_fn)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->read(*arg_fn->object);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.CLAHE.read: its variants in their order.
js::Value method_CLAHE_read(cv::CLAHE *self, js::Args args) {
    cvjs::Call call(args, "CLAHE.read");
    if (self == nullptr) {
        return js::fail("cv.CLAHE.read: the object is disposed");
    }

    js::Value result;
    if (CLAHE_read_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CLAHE.read(fn)");
}

// CLAHE.empty() -> retval
bool CLAHE_empty_0(cvjs::Call *call, cv::CLAHE *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->empty();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.CLAHE.empty: its variants in their order.
js::Value method_CLAHE_empty(cv::CLAHE *self, js::Args args) {
    cvjs::Call call(args, "CLAHE.empty");
    if (self == nullptr) {
        return js::fail("cv.CLAHE.empty: the object is disposed");
    }

    js::Value result;
    if (CLAHE_empty_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CLAHE.empty() -> retval");
}

// CLAHE.getDefaultName() -> retval
bool CLAHE_getDefaultName_0(cvjs::Call *call, cv::CLAHE *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    std::string retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (std::string)self->getDefaultName();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.CLAHE.getDefaultName: its variants in their order.
js::Value method_CLAHE_getDefaultName(cv::CLAHE *self, js::Args args) {
    cvjs::Call call(args, "CLAHE.getDefaultName");
    if (self == nullptr) {
        return js::fail("cv.CLAHE.getDefaultName: the object is disposed");
    }

    js::Value result;
    if (CLAHE_getDefaultName_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CLAHE.getDefaultName() -> retval");
}

// CLAHE.apply(src[, dst]) -> dst
bool CLAHE_apply_0(cvjs::Call *call, cv::CLAHE *self, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_src;
    if (!call->input(0, "src", &arg_src)) {
        return false;
    }

    cv::Mat arg_dst;
    if (!call->output(1, "dst", &arg_dst)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->apply(arg_src, arg_dst);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_dst, 1) });
    return true;
}

// cv.CLAHE.apply: its variants in their order.
js::Value method_CLAHE_apply(cv::CLAHE *self, js::Args args) {
    cvjs::Call call(args, "CLAHE.apply");
    if (self == nullptr) {
        return js::fail("cv.CLAHE.apply: the object is disposed");
    }

    js::Value result;
    if (CLAHE_apply_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CLAHE.apply(src[, dst]) -> dst");
}

// CLAHE.setClipLimit(clipLimit)
bool CLAHE_setClipLimit_0(cvjs::Call *call, cv::CLAHE *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    double arg_clipLimit;
    if (!call->input(0, "clipLimit", &arg_clipLimit)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setClipLimit(arg_clipLimit);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.CLAHE.setClipLimit: its variants in their order.
js::Value method_CLAHE_setClipLimit(cv::CLAHE *self, js::Args args) {
    cvjs::Call call(args, "CLAHE.setClipLimit");
    if (self == nullptr) {
        return js::fail("cv.CLAHE.setClipLimit: the object is disposed");
    }

    js::Value result;
    if (CLAHE_setClipLimit_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CLAHE.setClipLimit(clipLimit)");
}

// CLAHE.getClipLimit() -> retval
bool CLAHE_getClipLimit_0(cvjs::Call *call, cv::CLAHE *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)self->getClipLimit();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.CLAHE.getClipLimit: its variants in their order.
js::Value method_CLAHE_getClipLimit(cv::CLAHE *self, js::Args args) {
    cvjs::Call call(args, "CLAHE.getClipLimit");
    if (self == nullptr) {
        return js::fail("cv.CLAHE.getClipLimit: the object is disposed");
    }

    js::Value result;
    if (CLAHE_getClipLimit_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CLAHE.getClipLimit() -> retval");
}

// CLAHE.setTilesGridSize(tileGridSize)
bool CLAHE_setTilesGridSize_0(cvjs::Call *call, cv::CLAHE *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    cv::Size arg_tileGridSize;
    if (!call->input(0, "tileGridSize", &arg_tileGridSize)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setTilesGridSize(arg_tileGridSize);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.CLAHE.setTilesGridSize: its variants in their order.
js::Value method_CLAHE_setTilesGridSize(cv::CLAHE *self, js::Args args) {
    cvjs::Call call(args, "CLAHE.setTilesGridSize");
    if (self == nullptr) {
        return js::fail("cv.CLAHE.setTilesGridSize: the object is disposed");
    }

    js::Value result;
    if (CLAHE_setTilesGridSize_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CLAHE.setTilesGridSize(tileGridSize)");
}

// CLAHE.getTilesGridSize() -> retval
bool CLAHE_getTilesGridSize_0(cvjs::Call *call, cv::CLAHE *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    cv::Size retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Size)self->getTilesGridSize();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.CLAHE.getTilesGridSize: its variants in their order.
js::Value method_CLAHE_getTilesGridSize(cv::CLAHE *self, js::Args args) {
    cvjs::Call call(args, "CLAHE.getTilesGridSize");
    if (self == nullptr) {
        return js::fail("cv.CLAHE.getTilesGridSize: the object is disposed");
    }

    js::Value result;
    if (CLAHE_getTilesGridSize_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CLAHE.getTilesGridSize() -> retval");
}

// CLAHE.setBitShift(bitShift)
bool CLAHE_setBitShift_0(cvjs::Call *call, cv::CLAHE *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    int arg_bitShift;
    if (!call->input(0, "bitShift", &arg_bitShift)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setBitShift(arg_bitShift);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.CLAHE.setBitShift: its variants in their order.
js::Value method_CLAHE_setBitShift(cv::CLAHE *self, js::Args args) {
    cvjs::Call call(args, "CLAHE.setBitShift");
    if (self == nullptr) {
        return js::fail("cv.CLAHE.setBitShift: the object is disposed");
    }

    js::Value result;
    if (CLAHE_setBitShift_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CLAHE.setBitShift(bitShift)");
}

// CLAHE.getBitShift() -> retval
bool CLAHE_getBitShift_0(cvjs::Call *call, cv::CLAHE *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->getBitShift();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.CLAHE.getBitShift: its variants in their order.
js::Value method_CLAHE_getBitShift(cv::CLAHE *self, js::Args args) {
    cvjs::Call call(args, "CLAHE.getBitShift");
    if (self == nullptr) {
        return js::fail("cv.CLAHE.getBitShift: the object is disposed");
    }

    js::Value result;
    if (CLAHE_getBitShift_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CLAHE.getBitShift() -> retval");
}

// CLAHE.collectGarbage()
bool CLAHE_collectGarbage_0(cvjs::Call *call, cv::CLAHE *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->collectGarbage();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.CLAHE.collectGarbage: its variants in their order.
js::Value method_CLAHE_collectGarbage(cv::CLAHE *self, js::Args args) {
    cvjs::Call call(args, "CLAHE.collectGarbage");
    if (self == nullptr) {
        return js::fail("cv.CLAHE.collectGarbage: the object is disposed");
    }

    js::Value result;
    if (CLAHE_collectGarbage_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CLAHE.collectGarbage()");
}

// LineSegmentDetector.clear()
bool LineSegmentDetector_clear_0(cvjs::Call *call, cv::LineSegmentDetector *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->clear();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.LineSegmentDetector.clear: its variants in their order.
js::Value method_LineSegmentDetector_clear(cv::LineSegmentDetector *self, js::Args args) {
    cvjs::Call call(args, "LineSegmentDetector.clear");
    if (self == nullptr) {
        return js::fail("cv.LineSegmentDetector.clear: the object is disposed");
    }

    js::Value result;
    if (LineSegmentDetector_clear_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  LineSegmentDetector.clear()");
}

// LineSegmentDetector.write(fs)
bool LineSegmentDetector_write_0(cvjs::Call *call, cv::LineSegmentDetector *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    jscv::FileStorage *arg_fs = nullptr;
    if (!call->wrapper(0, "fs", "a FileStorage", &arg_fs)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->write(*arg_fs->object);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// LineSegmentDetector.write(fs, name)
bool LineSegmentDetector_write_1(cvjs::Call *call, cv::LineSegmentDetector *self, js::Value *result) {
    // its arguments: 2 to 2
    if (!call->hasArguments(2, 2)) {
        return false;
    }

    jscv::FileStorage *arg_fs = nullptr;
    if (!call->wrapper(0, "fs", "a FileStorage", &arg_fs)) {
        return false;
    }

    std::string arg_name;
    if (!call->input(1, "name", &arg_name)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->write(*arg_fs->object, arg_name);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.LineSegmentDetector.write: its variants in their order.
js::Value method_LineSegmentDetector_write(cv::LineSegmentDetector *self, js::Args args) {
    cvjs::Call call(args, "LineSegmentDetector.write");
    if (self == nullptr) {
        return js::fail("cv.LineSegmentDetector.write: the object is disposed");
    }

    js::Value result;
    if (LineSegmentDetector_write_0(&call, self, &result)) {
        return result;
    }

    if (LineSegmentDetector_write_1(&call, self, &result)) {
        return result;
    }

    return call.refused("  LineSegmentDetector.write(fs)\n  LineSegmentDetector.write(fs, name)");
}

// LineSegmentDetector.read(fn)
bool LineSegmentDetector_read_0(cvjs::Call *call, cv::LineSegmentDetector *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    jscv::FileNode *arg_fn = nullptr;
    if (!call->wrapper(0, "fn", "a FileNode", &arg_fn)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->read(*arg_fn->object);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.LineSegmentDetector.read: its variants in their order.
js::Value method_LineSegmentDetector_read(cv::LineSegmentDetector *self, js::Args args) {
    cvjs::Call call(args, "LineSegmentDetector.read");
    if (self == nullptr) {
        return js::fail("cv.LineSegmentDetector.read: the object is disposed");
    }

    js::Value result;
    if (LineSegmentDetector_read_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  LineSegmentDetector.read(fn)");
}

// LineSegmentDetector.empty() -> retval
bool LineSegmentDetector_empty_0(cvjs::Call *call, cv::LineSegmentDetector *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->empty();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.LineSegmentDetector.empty: its variants in their order.
js::Value method_LineSegmentDetector_empty(cv::LineSegmentDetector *self, js::Args args) {
    cvjs::Call call(args, "LineSegmentDetector.empty");
    if (self == nullptr) {
        return js::fail("cv.LineSegmentDetector.empty: the object is disposed");
    }

    js::Value result;
    if (LineSegmentDetector_empty_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  LineSegmentDetector.empty() -> retval");
}

// LineSegmentDetector.getDefaultName() -> retval
bool LineSegmentDetector_getDefaultName_0(cvjs::Call *call, cv::LineSegmentDetector *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    std::string retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (std::string)self->getDefaultName();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.LineSegmentDetector.getDefaultName: its variants in their order.
js::Value method_LineSegmentDetector_getDefaultName(cv::LineSegmentDetector *self, js::Args args) {
    cvjs::Call call(args, "LineSegmentDetector.getDefaultName");
    if (self == nullptr) {
        return js::fail("cv.LineSegmentDetector.getDefaultName: the object is disposed");
    }

    js::Value result;
    if (LineSegmentDetector_getDefaultName_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  LineSegmentDetector.getDefaultName() -> retval");
}

// LineSegmentDetector.detect(image[, lines[, width[, prec[, nfa]]]]) -> lines, width, prec, nfa
bool LineSegmentDetector_detect_0(cvjs::Call *call, cv::LineSegmentDetector *self, js::Value *result) {
    // its arguments: 1 to 5
    if (!call->hasArguments(1, 5)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    cv::Mat arg_lines;
    if (!call->output(1, "lines", &arg_lines)) {
        return false;
    }

    cv::Mat arg_width = Mat();
    if (!call->output(2, "width", &arg_width)) {
        return false;
    }

    cv::Mat arg_prec = Mat();
    if (!call->output(3, "prec", &arg_prec)) {
        return false;
    }

    cv::Mat arg_nfa = Mat();
    if (!call->output(4, "nfa", &arg_nfa)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->detect(arg_image, arg_lines, arg_width, arg_prec, arg_nfa);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_lines, 1), call->value(arg_width, 2), call->value(arg_prec, 3), call->value(arg_nfa, 4) });
    return true;
}

// cv.LineSegmentDetector.detect: its variants in their order.
js::Value method_LineSegmentDetector_detect(cv::LineSegmentDetector *self, js::Args args) {
    cvjs::Call call(args, "LineSegmentDetector.detect");
    if (self == nullptr) {
        return js::fail("cv.LineSegmentDetector.detect: the object is disposed");
    }

    js::Value result;
    if (LineSegmentDetector_detect_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  LineSegmentDetector.detect(image[, lines[, width[, prec[, nfa]]]]) -> lines, width, prec, nfa");
}

// LineSegmentDetector.drawSegments(image, lines) -> image
bool LineSegmentDetector_drawSegments_0(cvjs::Call *call, cv::LineSegmentDetector *self, js::Value *result) {
    // its arguments: 2 to 2
    if (!call->hasArguments(2, 2)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    cv::Mat arg_lines;
    if (!call->input(1, "lines", &arg_lines)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->drawSegments(arg_image, arg_lines);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_image, 0) });
    return true;
}

// cv.LineSegmentDetector.drawSegments: its variants in their order.
js::Value method_LineSegmentDetector_drawSegments(cv::LineSegmentDetector *self, js::Args args) {
    cvjs::Call call(args, "LineSegmentDetector.drawSegments");
    if (self == nullptr) {
        return js::fail("cv.LineSegmentDetector.drawSegments: the object is disposed");
    }

    js::Value result;
    if (LineSegmentDetector_drawSegments_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  LineSegmentDetector.drawSegments(image, lines) -> image");
}

// LineSegmentDetector.compareSegments(size, lines1, lines2[, image]) -> retval, image
bool LineSegmentDetector_compareSegments_0(cvjs::Call *call, cv::LineSegmentDetector *self, js::Value *result) {
    // its arguments: 3 to 4
    if (!call->hasArguments(3, 4)) {
        return false;
    }

    cv::Size arg_size;
    if (!call->input(0, "size", &arg_size)) {
        return false;
    }

    cv::Mat arg_lines1;
    if (!call->input(1, "lines1", &arg_lines1)) {
        return false;
    }

    cv::Mat arg_lines2;
    if (!call->input(2, "lines2", &arg_lines2)) {
        return false;
    }

    cv::Mat arg_image = Mat();
    if (!call->optional(3, "image", &arg_image)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->compareSegments(arg_size, arg_lines1, arg_lines2, arg_image);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval), call->value(arg_image, 3) });
    return true;
}

// cv.LineSegmentDetector.compareSegments: its variants in their order.
js::Value method_LineSegmentDetector_compareSegments(cv::LineSegmentDetector *self, js::Args args) {
    cvjs::Call call(args, "LineSegmentDetector.compareSegments");
    if (self == nullptr) {
        return js::fail("cv.LineSegmentDetector.compareSegments: the object is disposed");
    }

    js::Value result;
    if (LineSegmentDetector_compareSegments_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  LineSegmentDetector.compareSegments(size, lines1, lines2[, image]) -> retval, image");
}

// GeneralizedHoughBallard.clear()
bool GeneralizedHoughBallard_clear_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->clear();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughBallard.clear: its variants in their order.
js::Value method_GeneralizedHoughBallard_clear(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.clear");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.clear: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_clear_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.clear()");
}

// GeneralizedHoughBallard.write(fs)
bool GeneralizedHoughBallard_write_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    jscv::FileStorage *arg_fs = nullptr;
    if (!call->wrapper(0, "fs", "a FileStorage", &arg_fs)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->write(*arg_fs->object);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// GeneralizedHoughBallard.write(fs, name)
bool GeneralizedHoughBallard_write_1(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 2 to 2
    if (!call->hasArguments(2, 2)) {
        return false;
    }

    jscv::FileStorage *arg_fs = nullptr;
    if (!call->wrapper(0, "fs", "a FileStorage", &arg_fs)) {
        return false;
    }

    std::string arg_name;
    if (!call->input(1, "name", &arg_name)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->write(*arg_fs->object, arg_name);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughBallard.write: its variants in their order.
js::Value method_GeneralizedHoughBallard_write(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.write");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.write: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_write_0(&call, self, &result)) {
        return result;
    }

    if (GeneralizedHoughBallard_write_1(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.write(fs)\n  GeneralizedHoughBallard.write(fs, name)");
}

// GeneralizedHoughBallard.read(fn)
bool GeneralizedHoughBallard_read_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    jscv::FileNode *arg_fn = nullptr;
    if (!call->wrapper(0, "fn", "a FileNode", &arg_fn)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->read(*arg_fn->object);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughBallard.read: its variants in their order.
js::Value method_GeneralizedHoughBallard_read(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.read");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.read: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_read_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.read(fn)");
}

// GeneralizedHoughBallard.empty() -> retval
bool GeneralizedHoughBallard_empty_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->empty();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughBallard.empty: its variants in their order.
js::Value method_GeneralizedHoughBallard_empty(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.empty");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.empty: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_empty_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.empty() -> retval");
}

// GeneralizedHoughBallard.getDefaultName() -> retval
bool GeneralizedHoughBallard_getDefaultName_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    std::string retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (std::string)self->getDefaultName();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughBallard.getDefaultName: its variants in their order.
js::Value method_GeneralizedHoughBallard_getDefaultName(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.getDefaultName");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.getDefaultName: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_getDefaultName_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.getDefaultName() -> retval");
}

// GeneralizedHoughBallard.setTemplate(templ[, templCenter])
bool GeneralizedHoughBallard_setTemplate_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_templ;
    if (!call->input(0, "templ", &arg_templ)) {
        return false;
    }

    cv::Point arg_templCenter = Point(-1, -1);
    if (!call->optional(1, "templCenter", &arg_templCenter)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setTemplate(arg_templ, arg_templCenter);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// GeneralizedHoughBallard.setTemplate(edges, dx, dy[, templCenter])
bool GeneralizedHoughBallard_setTemplate_1(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 3 to 4
    if (!call->hasArguments(3, 4)) {
        return false;
    }

    cv::Mat arg_edges;
    if (!call->input(0, "edges", &arg_edges)) {
        return false;
    }

    cv::Mat arg_dx;
    if (!call->input(1, "dx", &arg_dx)) {
        return false;
    }

    cv::Mat arg_dy;
    if (!call->input(2, "dy", &arg_dy)) {
        return false;
    }

    cv::Point arg_templCenter = Point(-1, -1);
    if (!call->optional(3, "templCenter", &arg_templCenter)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setTemplate(arg_edges, arg_dx, arg_dy, arg_templCenter);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughBallard.setTemplate: its variants in their order.
js::Value method_GeneralizedHoughBallard_setTemplate(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.setTemplate");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.setTemplate: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_setTemplate_0(&call, self, &result)) {
        return result;
    }

    if (GeneralizedHoughBallard_setTemplate_1(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.setTemplate(templ[, templCenter])\n  GeneralizedHoughBallard.setTemplate(edges, dx, dy[, templCenter])");
}

// GeneralizedHoughBallard.detect(image[, positions[, votes]]) -> positions, votes
bool GeneralizedHoughBallard_detect_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 1 to 3
    if (!call->hasArguments(1, 3)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    cv::Mat arg_positions;
    if (!call->output(1, "positions", &arg_positions)) {
        return false;
    }

    cv::Mat arg_votes = Mat();
    if (!call->output(2, "votes", &arg_votes)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->detect(arg_image, arg_positions, arg_votes);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_positions, 1), call->value(arg_votes, 2) });
    return true;
}

// GeneralizedHoughBallard.detect(edges, dx, dy[, positions[, votes]]) -> positions, votes
bool GeneralizedHoughBallard_detect_1(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 3 to 5
    if (!call->hasArguments(3, 5)) {
        return false;
    }

    cv::Mat arg_edges;
    if (!call->input(0, "edges", &arg_edges)) {
        return false;
    }

    cv::Mat arg_dx;
    if (!call->input(1, "dx", &arg_dx)) {
        return false;
    }

    cv::Mat arg_dy;
    if (!call->input(2, "dy", &arg_dy)) {
        return false;
    }

    cv::Mat arg_positions;
    if (!call->output(3, "positions", &arg_positions)) {
        return false;
    }

    cv::Mat arg_votes = Mat();
    if (!call->output(4, "votes", &arg_votes)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->detect(arg_edges, arg_dx, arg_dy, arg_positions, arg_votes);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_positions, 3), call->value(arg_votes, 4) });
    return true;
}

// cv.GeneralizedHoughBallard.detect: its variants in their order.
js::Value method_GeneralizedHoughBallard_detect(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.detect");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.detect: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_detect_0(&call, self, &result)) {
        return result;
    }

    if (GeneralizedHoughBallard_detect_1(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.detect(image[, positions[, votes]]) -> positions, votes\n  GeneralizedHoughBallard.detect(edges, dx, dy[, positions[, votes]]) -> positions, votes");
}

// GeneralizedHoughBallard.setCannyLowThresh(cannyLowThresh)
bool GeneralizedHoughBallard_setCannyLowThresh_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    int arg_cannyLowThresh;
    if (!call->input(0, "cannyLowThresh", &arg_cannyLowThresh)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setCannyLowThresh(arg_cannyLowThresh);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughBallard.setCannyLowThresh: its variants in their order.
js::Value method_GeneralizedHoughBallard_setCannyLowThresh(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.setCannyLowThresh");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.setCannyLowThresh: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_setCannyLowThresh_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.setCannyLowThresh(cannyLowThresh)");
}

// GeneralizedHoughBallard.getCannyLowThresh() -> retval
bool GeneralizedHoughBallard_getCannyLowThresh_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->getCannyLowThresh();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughBallard.getCannyLowThresh: its variants in their order.
js::Value method_GeneralizedHoughBallard_getCannyLowThresh(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.getCannyLowThresh");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.getCannyLowThresh: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_getCannyLowThresh_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.getCannyLowThresh() -> retval");
}

// GeneralizedHoughBallard.setCannyHighThresh(cannyHighThresh)
bool GeneralizedHoughBallard_setCannyHighThresh_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    int arg_cannyHighThresh;
    if (!call->input(0, "cannyHighThresh", &arg_cannyHighThresh)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setCannyHighThresh(arg_cannyHighThresh);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughBallard.setCannyHighThresh: its variants in their order.
js::Value method_GeneralizedHoughBallard_setCannyHighThresh(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.setCannyHighThresh");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.setCannyHighThresh: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_setCannyHighThresh_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.setCannyHighThresh(cannyHighThresh)");
}

// GeneralizedHoughBallard.getCannyHighThresh() -> retval
bool GeneralizedHoughBallard_getCannyHighThresh_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->getCannyHighThresh();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughBallard.getCannyHighThresh: its variants in their order.
js::Value method_GeneralizedHoughBallard_getCannyHighThresh(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.getCannyHighThresh");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.getCannyHighThresh: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_getCannyHighThresh_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.getCannyHighThresh() -> retval");
}

// GeneralizedHoughBallard.setMinDist(minDist)
bool GeneralizedHoughBallard_setMinDist_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    double arg_minDist;
    if (!call->input(0, "minDist", &arg_minDist)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setMinDist(arg_minDist);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughBallard.setMinDist: its variants in their order.
js::Value method_GeneralizedHoughBallard_setMinDist(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.setMinDist");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.setMinDist: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_setMinDist_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.setMinDist(minDist)");
}

// GeneralizedHoughBallard.getMinDist() -> retval
bool GeneralizedHoughBallard_getMinDist_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)self->getMinDist();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughBallard.getMinDist: its variants in their order.
js::Value method_GeneralizedHoughBallard_getMinDist(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.getMinDist");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.getMinDist: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_getMinDist_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.getMinDist() -> retval");
}

// GeneralizedHoughBallard.setDp(dp)
bool GeneralizedHoughBallard_setDp_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    double arg_dp;
    if (!call->input(0, "dp", &arg_dp)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setDp(arg_dp);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughBallard.setDp: its variants in their order.
js::Value method_GeneralizedHoughBallard_setDp(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.setDp");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.setDp: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_setDp_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.setDp(dp)");
}

// GeneralizedHoughBallard.getDp() -> retval
bool GeneralizedHoughBallard_getDp_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)self->getDp();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughBallard.getDp: its variants in their order.
js::Value method_GeneralizedHoughBallard_getDp(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.getDp");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.getDp: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_getDp_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.getDp() -> retval");
}

// GeneralizedHoughBallard.setMaxBufferSize(maxBufferSize)
bool GeneralizedHoughBallard_setMaxBufferSize_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    int arg_maxBufferSize;
    if (!call->input(0, "maxBufferSize", &arg_maxBufferSize)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setMaxBufferSize(arg_maxBufferSize);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughBallard.setMaxBufferSize: its variants in their order.
js::Value method_GeneralizedHoughBallard_setMaxBufferSize(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.setMaxBufferSize");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.setMaxBufferSize: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_setMaxBufferSize_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.setMaxBufferSize(maxBufferSize)");
}

// GeneralizedHoughBallard.getMaxBufferSize() -> retval
bool GeneralizedHoughBallard_getMaxBufferSize_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->getMaxBufferSize();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughBallard.getMaxBufferSize: its variants in their order.
js::Value method_GeneralizedHoughBallard_getMaxBufferSize(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.getMaxBufferSize");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.getMaxBufferSize: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_getMaxBufferSize_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.getMaxBufferSize() -> retval");
}

// GeneralizedHoughBallard.setLevels(levels)
bool GeneralizedHoughBallard_setLevels_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    int arg_levels;
    if (!call->input(0, "levels", &arg_levels)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setLevels(arg_levels);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughBallard.setLevels: its variants in their order.
js::Value method_GeneralizedHoughBallard_setLevels(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.setLevels");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.setLevels: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_setLevels_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.setLevels(levels)");
}

// GeneralizedHoughBallard.getLevels() -> retval
bool GeneralizedHoughBallard_getLevels_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->getLevels();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughBallard.getLevels: its variants in their order.
js::Value method_GeneralizedHoughBallard_getLevels(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.getLevels");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.getLevels: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_getLevels_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.getLevels() -> retval");
}

// GeneralizedHoughBallard.setVotesThreshold(votesThreshold)
bool GeneralizedHoughBallard_setVotesThreshold_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    int arg_votesThreshold;
    if (!call->input(0, "votesThreshold", &arg_votesThreshold)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setVotesThreshold(arg_votesThreshold);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughBallard.setVotesThreshold: its variants in their order.
js::Value method_GeneralizedHoughBallard_setVotesThreshold(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.setVotesThreshold");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.setVotesThreshold: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_setVotesThreshold_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.setVotesThreshold(votesThreshold)");
}

// GeneralizedHoughBallard.getVotesThreshold() -> retval
bool GeneralizedHoughBallard_getVotesThreshold_0(cvjs::Call *call, cv::GeneralizedHoughBallard *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->getVotesThreshold();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughBallard.getVotesThreshold: its variants in their order.
js::Value method_GeneralizedHoughBallard_getVotesThreshold(cv::GeneralizedHoughBallard *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughBallard.getVotesThreshold");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughBallard.getVotesThreshold: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughBallard_getVotesThreshold_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughBallard.getVotesThreshold() -> retval");
}

// GeneralizedHoughGuil.clear()
bool GeneralizedHoughGuil_clear_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->clear();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.clear: its variants in their order.
js::Value method_GeneralizedHoughGuil_clear(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.clear");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.clear: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_clear_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.clear()");
}

// GeneralizedHoughGuil.write(fs)
bool GeneralizedHoughGuil_write_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    jscv::FileStorage *arg_fs = nullptr;
    if (!call->wrapper(0, "fs", "a FileStorage", &arg_fs)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->write(*arg_fs->object);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// GeneralizedHoughGuil.write(fs, name)
bool GeneralizedHoughGuil_write_1(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 2 to 2
    if (!call->hasArguments(2, 2)) {
        return false;
    }

    jscv::FileStorage *arg_fs = nullptr;
    if (!call->wrapper(0, "fs", "a FileStorage", &arg_fs)) {
        return false;
    }

    std::string arg_name;
    if (!call->input(1, "name", &arg_name)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->write(*arg_fs->object, arg_name);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.write: its variants in their order.
js::Value method_GeneralizedHoughGuil_write(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.write");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.write: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_write_0(&call, self, &result)) {
        return result;
    }

    if (GeneralizedHoughGuil_write_1(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.write(fs)\n  GeneralizedHoughGuil.write(fs, name)");
}

// GeneralizedHoughGuil.read(fn)
bool GeneralizedHoughGuil_read_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    jscv::FileNode *arg_fn = nullptr;
    if (!call->wrapper(0, "fn", "a FileNode", &arg_fn)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->read(*arg_fn->object);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.read: its variants in their order.
js::Value method_GeneralizedHoughGuil_read(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.read");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.read: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_read_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.read(fn)");
}

// GeneralizedHoughGuil.empty() -> retval
bool GeneralizedHoughGuil_empty_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->empty();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.empty: its variants in their order.
js::Value method_GeneralizedHoughGuil_empty(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.empty");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.empty: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_empty_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.empty() -> retval");
}

// GeneralizedHoughGuil.getDefaultName() -> retval
bool GeneralizedHoughGuil_getDefaultName_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    std::string retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (std::string)self->getDefaultName();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getDefaultName: its variants in their order.
js::Value method_GeneralizedHoughGuil_getDefaultName(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getDefaultName");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getDefaultName: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getDefaultName_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getDefaultName() -> retval");
}

// GeneralizedHoughGuil.setTemplate(templ[, templCenter])
bool GeneralizedHoughGuil_setTemplate_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    cv::Mat arg_templ;
    if (!call->input(0, "templ", &arg_templ)) {
        return false;
    }

    cv::Point arg_templCenter = Point(-1, -1);
    if (!call->optional(1, "templCenter", &arg_templCenter)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setTemplate(arg_templ, arg_templCenter);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// GeneralizedHoughGuil.setTemplate(edges, dx, dy[, templCenter])
bool GeneralizedHoughGuil_setTemplate_1(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 3 to 4
    if (!call->hasArguments(3, 4)) {
        return false;
    }

    cv::Mat arg_edges;
    if (!call->input(0, "edges", &arg_edges)) {
        return false;
    }

    cv::Mat arg_dx;
    if (!call->input(1, "dx", &arg_dx)) {
        return false;
    }

    cv::Mat arg_dy;
    if (!call->input(2, "dy", &arg_dy)) {
        return false;
    }

    cv::Point arg_templCenter = Point(-1, -1);
    if (!call->optional(3, "templCenter", &arg_templCenter)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setTemplate(arg_edges, arg_dx, arg_dy, arg_templCenter);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setTemplate: its variants in their order.
js::Value method_GeneralizedHoughGuil_setTemplate(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setTemplate");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setTemplate: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setTemplate_0(&call, self, &result)) {
        return result;
    }

    if (GeneralizedHoughGuil_setTemplate_1(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setTemplate(templ[, templCenter])\n  GeneralizedHoughGuil.setTemplate(edges, dx, dy[, templCenter])");
}

// GeneralizedHoughGuil.detect(image[, positions[, votes]]) -> positions, votes
bool GeneralizedHoughGuil_detect_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 3
    if (!call->hasArguments(1, 3)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    cv::Mat arg_positions;
    if (!call->output(1, "positions", &arg_positions)) {
        return false;
    }

    cv::Mat arg_votes = Mat();
    if (!call->output(2, "votes", &arg_votes)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->detect(arg_image, arg_positions, arg_votes);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_positions, 1), call->value(arg_votes, 2) });
    return true;
}

// GeneralizedHoughGuil.detect(edges, dx, dy[, positions[, votes]]) -> positions, votes
bool GeneralizedHoughGuil_detect_1(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 3 to 5
    if (!call->hasArguments(3, 5)) {
        return false;
    }

    cv::Mat arg_edges;
    if (!call->input(0, "edges", &arg_edges)) {
        return false;
    }

    cv::Mat arg_dx;
    if (!call->input(1, "dx", &arg_dx)) {
        return false;
    }

    cv::Mat arg_dy;
    if (!call->input(2, "dy", &arg_dy)) {
        return false;
    }

    cv::Mat arg_positions;
    if (!call->output(3, "positions", &arg_positions)) {
        return false;
    }

    cv::Mat arg_votes = Mat();
    if (!call->output(4, "votes", &arg_votes)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->detect(arg_edges, arg_dx, arg_dy, arg_positions, arg_votes);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_positions, 3), call->value(arg_votes, 4) });
    return true;
}

// cv.GeneralizedHoughGuil.detect: its variants in their order.
js::Value method_GeneralizedHoughGuil_detect(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.detect");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.detect: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_detect_0(&call, self, &result)) {
        return result;
    }

    if (GeneralizedHoughGuil_detect_1(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.detect(image[, positions[, votes]]) -> positions, votes\n  GeneralizedHoughGuil.detect(edges, dx, dy[, positions[, votes]]) -> positions, votes");
}

// GeneralizedHoughGuil.setCannyLowThresh(cannyLowThresh)
bool GeneralizedHoughGuil_setCannyLowThresh_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    int arg_cannyLowThresh;
    if (!call->input(0, "cannyLowThresh", &arg_cannyLowThresh)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setCannyLowThresh(arg_cannyLowThresh);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setCannyLowThresh: its variants in their order.
js::Value method_GeneralizedHoughGuil_setCannyLowThresh(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setCannyLowThresh");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setCannyLowThresh: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setCannyLowThresh_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setCannyLowThresh(cannyLowThresh)");
}

// GeneralizedHoughGuil.getCannyLowThresh() -> retval
bool GeneralizedHoughGuil_getCannyLowThresh_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->getCannyLowThresh();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getCannyLowThresh: its variants in their order.
js::Value method_GeneralizedHoughGuil_getCannyLowThresh(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getCannyLowThresh");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getCannyLowThresh: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getCannyLowThresh_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getCannyLowThresh() -> retval");
}

// GeneralizedHoughGuil.setCannyHighThresh(cannyHighThresh)
bool GeneralizedHoughGuil_setCannyHighThresh_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    int arg_cannyHighThresh;
    if (!call->input(0, "cannyHighThresh", &arg_cannyHighThresh)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setCannyHighThresh(arg_cannyHighThresh);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setCannyHighThresh: its variants in their order.
js::Value method_GeneralizedHoughGuil_setCannyHighThresh(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setCannyHighThresh");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setCannyHighThresh: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setCannyHighThresh_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setCannyHighThresh(cannyHighThresh)");
}

// GeneralizedHoughGuil.getCannyHighThresh() -> retval
bool GeneralizedHoughGuil_getCannyHighThresh_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->getCannyHighThresh();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getCannyHighThresh: its variants in their order.
js::Value method_GeneralizedHoughGuil_getCannyHighThresh(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getCannyHighThresh");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getCannyHighThresh: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getCannyHighThresh_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getCannyHighThresh() -> retval");
}

// GeneralizedHoughGuil.setMinDist(minDist)
bool GeneralizedHoughGuil_setMinDist_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    double arg_minDist;
    if (!call->input(0, "minDist", &arg_minDist)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setMinDist(arg_minDist);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setMinDist: its variants in their order.
js::Value method_GeneralizedHoughGuil_setMinDist(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setMinDist");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setMinDist: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setMinDist_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setMinDist(minDist)");
}

// GeneralizedHoughGuil.getMinDist() -> retval
bool GeneralizedHoughGuil_getMinDist_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)self->getMinDist();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getMinDist: its variants in their order.
js::Value method_GeneralizedHoughGuil_getMinDist(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getMinDist");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getMinDist: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getMinDist_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getMinDist() -> retval");
}

// GeneralizedHoughGuil.setDp(dp)
bool GeneralizedHoughGuil_setDp_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    double arg_dp;
    if (!call->input(0, "dp", &arg_dp)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setDp(arg_dp);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setDp: its variants in their order.
js::Value method_GeneralizedHoughGuil_setDp(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setDp");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setDp: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setDp_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setDp(dp)");
}

// GeneralizedHoughGuil.getDp() -> retval
bool GeneralizedHoughGuil_getDp_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)self->getDp();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getDp: its variants in their order.
js::Value method_GeneralizedHoughGuil_getDp(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getDp");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getDp: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getDp_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getDp() -> retval");
}

// GeneralizedHoughGuil.setMaxBufferSize(maxBufferSize)
bool GeneralizedHoughGuil_setMaxBufferSize_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    int arg_maxBufferSize;
    if (!call->input(0, "maxBufferSize", &arg_maxBufferSize)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setMaxBufferSize(arg_maxBufferSize);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setMaxBufferSize: its variants in their order.
js::Value method_GeneralizedHoughGuil_setMaxBufferSize(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setMaxBufferSize");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setMaxBufferSize: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setMaxBufferSize_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setMaxBufferSize(maxBufferSize)");
}

// GeneralizedHoughGuil.getMaxBufferSize() -> retval
bool GeneralizedHoughGuil_getMaxBufferSize_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->getMaxBufferSize();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getMaxBufferSize: its variants in their order.
js::Value method_GeneralizedHoughGuil_getMaxBufferSize(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getMaxBufferSize");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getMaxBufferSize: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getMaxBufferSize_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getMaxBufferSize() -> retval");
}

// GeneralizedHoughGuil.setXi(xi)
bool GeneralizedHoughGuil_setXi_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    double arg_xi;
    if (!call->input(0, "xi", &arg_xi)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setXi(arg_xi);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setXi: its variants in their order.
js::Value method_GeneralizedHoughGuil_setXi(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setXi");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setXi: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setXi_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setXi(xi)");
}

// GeneralizedHoughGuil.getXi() -> retval
bool GeneralizedHoughGuil_getXi_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)self->getXi();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getXi: its variants in their order.
js::Value method_GeneralizedHoughGuil_getXi(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getXi");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getXi: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getXi_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getXi() -> retval");
}

// GeneralizedHoughGuil.setLevels(levels)
bool GeneralizedHoughGuil_setLevels_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    int arg_levels;
    if (!call->input(0, "levels", &arg_levels)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setLevels(arg_levels);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setLevels: its variants in their order.
js::Value method_GeneralizedHoughGuil_setLevels(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setLevels");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setLevels: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setLevels_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setLevels(levels)");
}

// GeneralizedHoughGuil.getLevels() -> retval
bool GeneralizedHoughGuil_getLevels_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->getLevels();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getLevels: its variants in their order.
js::Value method_GeneralizedHoughGuil_getLevels(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getLevels");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getLevels: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getLevels_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getLevels() -> retval");
}

// GeneralizedHoughGuil.setAngleEpsilon(angleEpsilon)
bool GeneralizedHoughGuil_setAngleEpsilon_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    double arg_angleEpsilon;
    if (!call->input(0, "angleEpsilon", &arg_angleEpsilon)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setAngleEpsilon(arg_angleEpsilon);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setAngleEpsilon: its variants in their order.
js::Value method_GeneralizedHoughGuil_setAngleEpsilon(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setAngleEpsilon");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setAngleEpsilon: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setAngleEpsilon_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setAngleEpsilon(angleEpsilon)");
}

// GeneralizedHoughGuil.getAngleEpsilon() -> retval
bool GeneralizedHoughGuil_getAngleEpsilon_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)self->getAngleEpsilon();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getAngleEpsilon: its variants in their order.
js::Value method_GeneralizedHoughGuil_getAngleEpsilon(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getAngleEpsilon");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getAngleEpsilon: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getAngleEpsilon_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getAngleEpsilon() -> retval");
}

// GeneralizedHoughGuil.setMinAngle(minAngle)
bool GeneralizedHoughGuil_setMinAngle_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    double arg_minAngle;
    if (!call->input(0, "minAngle", &arg_minAngle)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setMinAngle(arg_minAngle);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setMinAngle: its variants in their order.
js::Value method_GeneralizedHoughGuil_setMinAngle(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setMinAngle");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setMinAngle: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setMinAngle_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setMinAngle(minAngle)");
}

// GeneralizedHoughGuil.getMinAngle() -> retval
bool GeneralizedHoughGuil_getMinAngle_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)self->getMinAngle();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getMinAngle: its variants in their order.
js::Value method_GeneralizedHoughGuil_getMinAngle(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getMinAngle");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getMinAngle: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getMinAngle_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getMinAngle() -> retval");
}

// GeneralizedHoughGuil.setMaxAngle(maxAngle)
bool GeneralizedHoughGuil_setMaxAngle_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    double arg_maxAngle;
    if (!call->input(0, "maxAngle", &arg_maxAngle)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setMaxAngle(arg_maxAngle);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setMaxAngle: its variants in their order.
js::Value method_GeneralizedHoughGuil_setMaxAngle(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setMaxAngle");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setMaxAngle: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setMaxAngle_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setMaxAngle(maxAngle)");
}

// GeneralizedHoughGuil.getMaxAngle() -> retval
bool GeneralizedHoughGuil_getMaxAngle_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)self->getMaxAngle();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getMaxAngle: its variants in their order.
js::Value method_GeneralizedHoughGuil_getMaxAngle(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getMaxAngle");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getMaxAngle: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getMaxAngle_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getMaxAngle() -> retval");
}

// GeneralizedHoughGuil.setAngleStep(angleStep)
bool GeneralizedHoughGuil_setAngleStep_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    double arg_angleStep;
    if (!call->input(0, "angleStep", &arg_angleStep)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setAngleStep(arg_angleStep);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setAngleStep: its variants in their order.
js::Value method_GeneralizedHoughGuil_setAngleStep(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setAngleStep");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setAngleStep: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setAngleStep_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setAngleStep(angleStep)");
}

// GeneralizedHoughGuil.getAngleStep() -> retval
bool GeneralizedHoughGuil_getAngleStep_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)self->getAngleStep();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getAngleStep: its variants in their order.
js::Value method_GeneralizedHoughGuil_getAngleStep(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getAngleStep");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getAngleStep: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getAngleStep_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getAngleStep() -> retval");
}

// GeneralizedHoughGuil.setAngleThresh(angleThresh)
bool GeneralizedHoughGuil_setAngleThresh_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    int arg_angleThresh;
    if (!call->input(0, "angleThresh", &arg_angleThresh)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setAngleThresh(arg_angleThresh);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setAngleThresh: its variants in their order.
js::Value method_GeneralizedHoughGuil_setAngleThresh(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setAngleThresh");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setAngleThresh: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setAngleThresh_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setAngleThresh(angleThresh)");
}

// GeneralizedHoughGuil.getAngleThresh() -> retval
bool GeneralizedHoughGuil_getAngleThresh_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->getAngleThresh();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getAngleThresh: its variants in their order.
js::Value method_GeneralizedHoughGuil_getAngleThresh(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getAngleThresh");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getAngleThresh: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getAngleThresh_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getAngleThresh() -> retval");
}

// GeneralizedHoughGuil.setMinScale(minScale)
bool GeneralizedHoughGuil_setMinScale_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    double arg_minScale;
    if (!call->input(0, "minScale", &arg_minScale)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setMinScale(arg_minScale);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setMinScale: its variants in their order.
js::Value method_GeneralizedHoughGuil_setMinScale(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setMinScale");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setMinScale: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setMinScale_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setMinScale(minScale)");
}

// GeneralizedHoughGuil.getMinScale() -> retval
bool GeneralizedHoughGuil_getMinScale_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)self->getMinScale();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getMinScale: its variants in their order.
js::Value method_GeneralizedHoughGuil_getMinScale(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getMinScale");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getMinScale: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getMinScale_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getMinScale() -> retval");
}

// GeneralizedHoughGuil.setMaxScale(maxScale)
bool GeneralizedHoughGuil_setMaxScale_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    double arg_maxScale;
    if (!call->input(0, "maxScale", &arg_maxScale)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setMaxScale(arg_maxScale);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setMaxScale: its variants in their order.
js::Value method_GeneralizedHoughGuil_setMaxScale(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setMaxScale");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setMaxScale: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setMaxScale_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setMaxScale(maxScale)");
}

// GeneralizedHoughGuil.getMaxScale() -> retval
bool GeneralizedHoughGuil_getMaxScale_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)self->getMaxScale();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getMaxScale: its variants in their order.
js::Value method_GeneralizedHoughGuil_getMaxScale(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getMaxScale");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getMaxScale: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getMaxScale_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getMaxScale() -> retval");
}

// GeneralizedHoughGuil.setScaleStep(scaleStep)
bool GeneralizedHoughGuil_setScaleStep_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    double arg_scaleStep;
    if (!call->input(0, "scaleStep", &arg_scaleStep)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setScaleStep(arg_scaleStep);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setScaleStep: its variants in their order.
js::Value method_GeneralizedHoughGuil_setScaleStep(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setScaleStep");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setScaleStep: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setScaleStep_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setScaleStep(scaleStep)");
}

// GeneralizedHoughGuil.getScaleStep() -> retval
bool GeneralizedHoughGuil_getScaleStep_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)self->getScaleStep();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getScaleStep: its variants in their order.
js::Value method_GeneralizedHoughGuil_getScaleStep(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getScaleStep");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getScaleStep: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getScaleStep_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getScaleStep() -> retval");
}

// GeneralizedHoughGuil.setScaleThresh(scaleThresh)
bool GeneralizedHoughGuil_setScaleThresh_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    int arg_scaleThresh;
    if (!call->input(0, "scaleThresh", &arg_scaleThresh)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setScaleThresh(arg_scaleThresh);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setScaleThresh: its variants in their order.
js::Value method_GeneralizedHoughGuil_setScaleThresh(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setScaleThresh");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setScaleThresh: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setScaleThresh_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setScaleThresh(scaleThresh)");
}

// GeneralizedHoughGuil.getScaleThresh() -> retval
bool GeneralizedHoughGuil_getScaleThresh_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->getScaleThresh();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getScaleThresh: its variants in their order.
js::Value method_GeneralizedHoughGuil_getScaleThresh(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getScaleThresh");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getScaleThresh: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getScaleThresh_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getScaleThresh() -> retval");
}

// GeneralizedHoughGuil.setPosThresh(posThresh)
bool GeneralizedHoughGuil_setPosThresh_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    int arg_posThresh;
    if (!call->input(0, "posThresh", &arg_posThresh)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->setPosThresh(arg_posThresh);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.GeneralizedHoughGuil.setPosThresh: its variants in their order.
js::Value method_GeneralizedHoughGuil_setPosThresh(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.setPosThresh");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.setPosThresh: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_setPosThresh_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.setPosThresh(posThresh)");
}

// GeneralizedHoughGuil.getPosThresh() -> retval
bool GeneralizedHoughGuil_getPosThresh_0(cvjs::Call *call, cv::GeneralizedHoughGuil *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->getPosThresh();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.GeneralizedHoughGuil.getPosThresh: its variants in their order.
js::Value method_GeneralizedHoughGuil_getPosThresh(cv::GeneralizedHoughGuil *self, js::Args args) {
    cvjs::Call call(args, "GeneralizedHoughGuil.getPosThresh");
    if (self == nullptr) {
        return js::fail("cv.GeneralizedHoughGuil.getPosThresh: the object is disposed");
    }

    js::Value result;
    if (GeneralizedHoughGuil_getPosThresh_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  GeneralizedHoughGuil.getPosThresh() -> retval");
}

// FileStorage()
bool FileStorage_new_0(cvjs::Call *call, cv::Ptr<cv::FileStorage> *constructed, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        *constructed = cv::makePtr<cv::FileStorage>();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// FileStorage(filename, flags[, encoding])
bool FileStorage_new_1(cvjs::Call *call, cv::Ptr<cv::FileStorage> *constructed, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    std::string arg_filename;
    if (!call->input(0, "filename", &arg_filename)) {
        return false;
    }

    int arg_flags;
    if (!call->input(1, "flags", &arg_flags)) {
        return false;
    }

    std::string arg_encoding = String();
    if (!call->optional(2, "encoding", &arg_encoding)) {
        return false;
    }

    // its guard (bindings.json)
    if (!cvjs::fileStorageInMemory(call, arg_flags)) {
        *result = js::Value();
        return true;
    }

    // the call
    bool ran = call->run([&]() {
        *constructed = cv::makePtr<cv::FileStorage>(arg_filename, arg_flags, arg_encoding);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.FileStorage: its variants in their order.
js::Value construct_FileStorage_new(cv::Ptr<cv::FileStorage> *constructed, js::Args args) {
    cvjs::Call call(args, "FileStorage");
    js::Value result;
    if (FileStorage_new_0(&call, constructed, &result)) {
        return result;
    }

    if (FileStorage_new_1(&call, constructed, &result)) {
        return result;
    }

    return call.refused("  FileStorage()\n  FileStorage(filename, flags[, encoding])");
}

// FileStorage.isOpened() -> retval
bool FileStorage_isOpened_0(cvjs::Call *call, cv::FileStorage *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->isOpened();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileStorage.isOpened: its variants in their order.
js::Value method_FileStorage_isOpened(cv::FileStorage *self, js::Args args) {
    cvjs::Call call(args, "FileStorage.isOpened");
    if (self == nullptr) {
        return js::fail("cv.FileStorage.isOpened: the object is disposed");
    }

    js::Value result;
    if (FileStorage_isOpened_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileStorage.isOpened() -> retval");
}

// FileStorage.release()
bool FileStorage_release_0(cvjs::Call *call, cv::FileStorage *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->release();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.FileStorage.release: its variants in their order.
js::Value method_FileStorage_release(cv::FileStorage *self, js::Args args) {
    cvjs::Call call(args, "FileStorage.release");
    if (self == nullptr) {
        return js::fail("cv.FileStorage.release: the object is disposed");
    }

    js::Value result;
    if (FileStorage_release_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileStorage.release()");
}

// FileStorage.releaseAndGetString() -> retval
bool FileStorage_releaseAndGetString_0(cvjs::Call *call, cv::FileStorage *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    std::string retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (std::string)self->releaseAndGetString();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileStorage.releaseAndGetString: its variants in their order.
js::Value method_FileStorage_releaseAndGetString(cv::FileStorage *self, js::Args args) {
    cvjs::Call call(args, "FileStorage.releaseAndGetString");
    if (self == nullptr) {
        return js::fail("cv.FileStorage.releaseAndGetString: the object is disposed");
    }

    js::Value result;
    if (FileStorage_releaseAndGetString_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileStorage.releaseAndGetString() -> retval");
}

// FileStorage.getFirstTopLevelNode() -> retval
bool FileStorage_getFirstTopLevelNode_0(cvjs::Call *call, cv::FileStorage *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    cv::FileNode retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::FileNode)self->getFirstTopLevelNode();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ wrapObject<jscv::FileNode>(call, cv::makePtr<cv::FileNode>(retval)) });
    return true;
}

// cv.FileStorage.getFirstTopLevelNode: its variants in their order.
js::Value method_FileStorage_getFirstTopLevelNode(cv::FileStorage *self, js::Args args) {
    cvjs::Call call(args, "FileStorage.getFirstTopLevelNode");
    if (self == nullptr) {
        return js::fail("cv.FileStorage.getFirstTopLevelNode: the object is disposed");
    }

    js::Value result;
    if (FileStorage_getFirstTopLevelNode_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileStorage.getFirstTopLevelNode() -> retval");
}

// FileStorage.root([streamidx]) -> retval
bool FileStorage_root_0(cvjs::Call *call, cv::FileStorage *self, js::Value *result) {
    // its arguments: 0 to 1
    if (!call->hasArguments(0, 1)) {
        return false;
    }

    int arg_streamidx = 0;
    if (!call->optional(0, "streamidx", &arg_streamidx)) {
        return false;
    }

    cv::FileNode retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::FileNode)self->root(arg_streamidx);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ wrapObject<jscv::FileNode>(call, cv::makePtr<cv::FileNode>(retval)) });
    return true;
}

// cv.FileStorage.root: its variants in their order.
js::Value method_FileStorage_root(cv::FileStorage *self, js::Args args) {
    cvjs::Call call(args, "FileStorage.root");
    if (self == nullptr) {
        return js::fail("cv.FileStorage.root: the object is disposed");
    }

    js::Value result;
    if (FileStorage_root_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileStorage.root([streamidx]) -> retval");
}

// FileStorage.getNode(nodename) -> retval
bool FileStorage_getNode_0(cvjs::Call *call, cv::FileStorage *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    std::string arg_nodename;
    if (!call->input(0, "nodename", &arg_nodename)) {
        return false;
    }

    cv::FileNode retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::FileNode)self->operator[](arg_nodename);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ wrapObject<jscv::FileNode>(call, cv::makePtr<cv::FileNode>(retval)) });
    return true;
}

// cv.FileStorage.getNode: its variants in their order.
js::Value method_FileStorage_getNode(cv::FileStorage *self, js::Args args) {
    cvjs::Call call(args, "FileStorage.getNode");
    if (self == nullptr) {
        return js::fail("cv.FileStorage.getNode: the object is disposed");
    }

    js::Value result;
    if (FileStorage_getNode_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileStorage.getNode(nodename) -> retval");
}

// FileStorage.write(name, val)
bool FileStorage_write_0(cvjs::Call *call, cv::FileStorage *self, js::Value *result) {
    // its arguments: 2 to 2
    if (!call->hasArguments(2, 2)) {
        return false;
    }

    std::string arg_name;
    if (!call->input(0, "name", &arg_name)) {
        return false;
    }

    int arg_val;
    if (!call->input(1, "val", &arg_val)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->write(arg_name, arg_val);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// FileStorage.write(name, val)
bool FileStorage_write_1(cvjs::Call *call, cv::FileStorage *self, js::Value *result) {
    // its arguments: 2 to 2
    if (!call->hasArguments(2, 2)) {
        return false;
    }

    std::string arg_name;
    if (!call->input(0, "name", &arg_name)) {
        return false;
    }

    double arg_val;
    if (!call->input(1, "val", &arg_val)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->write(arg_name, arg_val);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// FileStorage.write(name, val)
bool FileStorage_write_2(cvjs::Call *call, cv::FileStorage *self, js::Value *result) {
    // its arguments: 2 to 2
    if (!call->hasArguments(2, 2)) {
        return false;
    }

    std::string arg_name;
    if (!call->input(0, "name", &arg_name)) {
        return false;
    }

    std::string arg_val;
    if (!call->input(1, "val", &arg_val)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->write(arg_name, arg_val);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// FileStorage.write(name, val)
bool FileStorage_write_3(cvjs::Call *call, cv::FileStorage *self, js::Value *result) {
    // its arguments: 2 to 2
    if (!call->hasArguments(2, 2)) {
        return false;
    }

    std::string arg_name;
    if (!call->input(0, "name", &arg_name)) {
        return false;
    }

    cv::Mat arg_val;
    if (!call->input(1, "val", &arg_val)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->write(arg_name, arg_val);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// FileStorage.write(name, val)
bool FileStorage_write_4(cvjs::Call *call, cv::FileStorage *self, js::Value *result) {
    // its arguments: 2 to 2
    if (!call->hasArguments(2, 2)) {
        return false;
    }

    std::string arg_name;
    if (!call->input(0, "name", &arg_name)) {
        return false;
    }

    std::vector<std::string> arg_val;
    if (!call->input(1, "val", &arg_val)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->write(arg_name, arg_val);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.FileStorage.write: its variants in their order.
js::Value method_FileStorage_write(cv::FileStorage *self, js::Args args) {
    cvjs::Call call(args, "FileStorage.write");
    if (self == nullptr) {
        return js::fail("cv.FileStorage.write: the object is disposed");
    }

    js::Value result;
    if (FileStorage_write_0(&call, self, &result)) {
        return result;
    }

    if (FileStorage_write_1(&call, self, &result)) {
        return result;
    }

    if (FileStorage_write_2(&call, self, &result)) {
        return result;
    }

    if (FileStorage_write_3(&call, self, &result)) {
        return result;
    }

    if (FileStorage_write_4(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileStorage.write(name, val)\n  FileStorage.write(name, val)\n  FileStorage.write(name, val)\n  FileStorage.write(name, val)\n  FileStorage.write(name, val)");
}

// FileStorage.writeComment(comment[, append])
bool FileStorage_writeComment_0(cvjs::Call *call, cv::FileStorage *self, js::Value *result) {
    // its arguments: 1 to 2
    if (!call->hasArguments(1, 2)) {
        return false;
    }

    std::string arg_comment;
    if (!call->input(0, "comment", &arg_comment)) {
        return false;
    }

    bool arg_append = false;
    if (!call->optional(1, "append", &arg_append)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->writeComment(arg_comment, arg_append);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.FileStorage.writeComment: its variants in their order.
js::Value method_FileStorage_writeComment(cv::FileStorage *self, js::Args args) {
    cvjs::Call call(args, "FileStorage.writeComment");
    if (self == nullptr) {
        return js::fail("cv.FileStorage.writeComment: the object is disposed");
    }

    js::Value result;
    if (FileStorage_writeComment_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileStorage.writeComment(comment[, append])");
}

// FileStorage.startWriteStruct(name, flags[, typeName])
bool FileStorage_startWriteStruct_0(cvjs::Call *call, cv::FileStorage *self, js::Value *result) {
    // its arguments: 2 to 3
    if (!call->hasArguments(2, 3)) {
        return false;
    }

    std::string arg_name;
    if (!call->input(0, "name", &arg_name)) {
        return false;
    }

    int arg_flags;
    if (!call->input(1, "flags", &arg_flags)) {
        return false;
    }

    std::string arg_typeName = String();
    if (!call->optional(2, "typeName", &arg_typeName)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->startWriteStruct(arg_name, arg_flags, arg_typeName);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.FileStorage.startWriteStruct: its variants in their order.
js::Value method_FileStorage_startWriteStruct(cv::FileStorage *self, js::Args args) {
    cvjs::Call call(args, "FileStorage.startWriteStruct");
    if (self == nullptr) {
        return js::fail("cv.FileStorage.startWriteStruct: the object is disposed");
    }

    js::Value result;
    if (FileStorage_startWriteStruct_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileStorage.startWriteStruct(name, flags[, typeName])");
}

// FileStorage.endWriteStruct()
bool FileStorage_endWriteStruct_0(cvjs::Call *call, cv::FileStorage *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        self->endWriteStruct();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.FileStorage.endWriteStruct: its variants in their order.
js::Value method_FileStorage_endWriteStruct(cv::FileStorage *self, js::Args args) {
    cvjs::Call call(args, "FileStorage.endWriteStruct");
    if (self == nullptr) {
        return js::fail("cv.FileStorage.endWriteStruct: the object is disposed");
    }

    js::Value result;
    if (FileStorage_endWriteStruct_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileStorage.endWriteStruct()");
}

// FileStorage.getFormat() -> retval
bool FileStorage_getFormat_0(cvjs::Call *call, cv::FileStorage *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->getFormat();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileStorage.getFormat: its variants in their order.
js::Value method_FileStorage_getFormat(cv::FileStorage *self, js::Args args) {
    cvjs::Call call(args, "FileStorage.getFormat");
    if (self == nullptr) {
        return js::fail("cv.FileStorage.getFormat: the object is disposed");
    }

    js::Value result;
    if (FileStorage_getFormat_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileStorage.getFormat() -> retval");
}

// FileNode()
bool FileNode_new_0(cvjs::Call *call, cv::Ptr<cv::FileNode> *constructed, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        *constructed = cv::makePtr<cv::FileNode>();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.FileNode: its variants in their order.
js::Value construct_FileNode_new(cv::Ptr<cv::FileNode> *constructed, js::Args args) {
    cvjs::Call call(args, "FileNode");
    js::Value result;
    if (FileNode_new_0(&call, constructed, &result)) {
        return result;
    }

    return call.refused("  FileNode()");
}

// FileNode.getNode(nodename) -> retval
bool FileNode_getNode_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    std::string arg_nodename;
    if (!call->input(0, "nodename", &arg_nodename)) {
        return false;
    }

    cv::FileNode retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::FileNode)self->operator[](arg_nodename);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ wrapObject<jscv::FileNode>(call, cv::makePtr<cv::FileNode>(retval)) });
    return true;
}

// cv.FileNode.getNode: its variants in their order.
js::Value method_FileNode_getNode(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.getNode");
    if (self == nullptr) {
        return js::fail("cv.FileNode.getNode: the object is disposed");
    }

    js::Value result;
    if (FileNode_getNode_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.getNode(nodename) -> retval");
}

// FileNode.at(i) -> retval
bool FileNode_at_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    int arg_i;
    if (!call->input(0, "i", &arg_i)) {
        return false;
    }

    cv::FileNode retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::FileNode)self->operator[](arg_i);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ wrapObject<jscv::FileNode>(call, cv::makePtr<cv::FileNode>(retval)) });
    return true;
}

// cv.FileNode.at: its variants in their order.
js::Value method_FileNode_at(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.at");
    if (self == nullptr) {
        return js::fail("cv.FileNode.at: the object is disposed");
    }

    js::Value result;
    if (FileNode_at_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.at(i) -> retval");
}

// FileNode.keys() -> retval
bool FileNode_keys_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    std::vector<std::string> retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (std::vector<std::string>)self->keys();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.keys: its variants in their order.
js::Value method_FileNode_keys(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.keys");
    if (self == nullptr) {
        return js::fail("cv.FileNode.keys: the object is disposed");
    }

    js::Value result;
    if (FileNode_keys_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.keys() -> retval");
}

// FileNode.type() -> retval
bool FileNode_type_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->type();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.type: its variants in their order.
js::Value method_FileNode_type(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.type");
    if (self == nullptr) {
        return js::fail("cv.FileNode.type: the object is disposed");
    }

    js::Value result;
    if (FileNode_type_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.type() -> retval");
}

// FileNode.empty() -> retval
bool FileNode_empty_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->empty();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.empty: its variants in their order.
js::Value method_FileNode_empty(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.empty");
    if (self == nullptr) {
        return js::fail("cv.FileNode.empty: the object is disposed");
    }

    js::Value result;
    if (FileNode_empty_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.empty() -> retval");
}

// FileNode.isNone() -> retval
bool FileNode_isNone_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->isNone();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.isNone: its variants in their order.
js::Value method_FileNode_isNone(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.isNone");
    if (self == nullptr) {
        return js::fail("cv.FileNode.isNone: the object is disposed");
    }

    js::Value result;
    if (FileNode_isNone_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.isNone() -> retval");
}

// FileNode.isSeq() -> retval
bool FileNode_isSeq_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->isSeq();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.isSeq: its variants in their order.
js::Value method_FileNode_isSeq(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.isSeq");
    if (self == nullptr) {
        return js::fail("cv.FileNode.isSeq: the object is disposed");
    }

    js::Value result;
    if (FileNode_isSeq_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.isSeq() -> retval");
}

// FileNode.isMap() -> retval
bool FileNode_isMap_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->isMap();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.isMap: its variants in their order.
js::Value method_FileNode_isMap(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.isMap");
    if (self == nullptr) {
        return js::fail("cv.FileNode.isMap: the object is disposed");
    }

    js::Value result;
    if (FileNode_isMap_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.isMap() -> retval");
}

// FileNode.isInt() -> retval
bool FileNode_isInt_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->isInt();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.isInt: its variants in their order.
js::Value method_FileNode_isInt(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.isInt");
    if (self == nullptr) {
        return js::fail("cv.FileNode.isInt: the object is disposed");
    }

    js::Value result;
    if (FileNode_isInt_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.isInt() -> retval");
}

// FileNode.isReal() -> retval
bool FileNode_isReal_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->isReal();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.isReal: its variants in their order.
js::Value method_FileNode_isReal(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.isReal");
    if (self == nullptr) {
        return js::fail("cv.FileNode.isReal: the object is disposed");
    }

    js::Value result;
    if (FileNode_isReal_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.isReal() -> retval");
}

// FileNode.isString() -> retval
bool FileNode_isString_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->isString();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.isString: its variants in their order.
js::Value method_FileNode_isString(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.isString");
    if (self == nullptr) {
        return js::fail("cv.FileNode.isString: the object is disposed");
    }

    js::Value result;
    if (FileNode_isString_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.isString() -> retval");
}

// FileNode.isNamed() -> retval
bool FileNode_isNamed_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->isNamed();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.isNamed: its variants in their order.
js::Value method_FileNode_isNamed(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.isNamed");
    if (self == nullptr) {
        return js::fail("cv.FileNode.isNamed: the object is disposed");
    }

    js::Value result;
    if (FileNode_isNamed_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.isNamed() -> retval");
}

// FileNode.name() -> retval
bool FileNode_name_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    std::string retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (std::string)self->name();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.name: its variants in their order.
js::Value method_FileNode_name(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.name");
    if (self == nullptr) {
        return js::fail("cv.FileNode.name: the object is disposed");
    }

    js::Value result;
    if (FileNode_name_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.name() -> retval");
}

// FileNode.size() -> retval
bool FileNode_size_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    size_t retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (size_t)self->size();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.size: its variants in their order.
js::Value method_FileNode_size(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.size");
    if (self == nullptr) {
        return js::fail("cv.FileNode.size: the object is disposed");
    }

    js::Value result;
    if (FileNode_size_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.size() -> retval");
}

// FileNode.rawSize() -> retval
bool FileNode_rawSize_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    size_t retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (size_t)self->rawSize();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.rawSize: its variants in their order.
js::Value method_FileNode_rawSize(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.rawSize");
    if (self == nullptr) {
        return js::fail("cv.FileNode.rawSize: the object is disposed");
    }

    js::Value result;
    if (FileNode_rawSize_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.rawSize() -> retval");
}

// FileNode.real() -> retval
bool FileNode_real_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    double retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (double)self->real();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.real: its variants in their order.
js::Value method_FileNode_real(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.real");
    if (self == nullptr) {
        return js::fail("cv.FileNode.real: the object is disposed");
    }

    js::Value result;
    if (FileNode_real_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.real() -> retval");
}

// FileNode.string() -> retval
bool FileNode_string_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    std::string retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (std::string)self->string();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.string: its variants in their order.
js::Value method_FileNode_string(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.string");
    if (self == nullptr) {
        return js::fail("cv.FileNode.string: the object is disposed");
    }

    js::Value result;
    if (FileNode_string_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.string() -> retval");
}

// FileNode.mat() -> retval
bool FileNode_mat_0(cvjs::Call *call, cv::FileNode *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    cv::Mat retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Mat)self->mat();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.FileNode.mat: its variants in their order.
js::Value method_FileNode_mat(cv::FileNode *self, js::Args args) {
    cvjs::Call call(args, "FileNode.mat");
    if (self == nullptr) {
        return js::fail("cv.FileNode.mat: the object is disposed");
    }

    js::Value result;
    if (FileNode_mat_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  FileNode.mat() -> retval");
}

// CascadeClassifier()
bool CascadeClassifier_new_0(cvjs::Call *call, cv::Ptr<cv::CascadeClassifier> *constructed, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    // the call
    bool ran = call->run([&]() {
        *constructed = cv::makePtr<cv::CascadeClassifier>();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({  });
    return true;
}

// cv.CascadeClassifier: its variants in their order.
js::Value construct_CascadeClassifier_new(cv::Ptr<cv::CascadeClassifier> *constructed, js::Args args) {
    cvjs::Call call(args, "CascadeClassifier");
    js::Value result;
    if (CascadeClassifier_new_0(&call, constructed, &result)) {
        return result;
    }

    return call.refused("  CascadeClassifier()");
}

// CascadeClassifier.empty() -> retval
bool CascadeClassifier_empty_0(cvjs::Call *call, cv::CascadeClassifier *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->empty();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.CascadeClassifier.empty: its variants in their order.
js::Value method_CascadeClassifier_empty(cv::CascadeClassifier *self, js::Args args) {
    cvjs::Call call(args, "CascadeClassifier.empty");
    if (self == nullptr) {
        return js::fail("cv.CascadeClassifier.empty: the object is disposed");
    }

    js::Value result;
    if (CascadeClassifier_empty_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CascadeClassifier.empty() -> retval");
}

// CascadeClassifier.read(node) -> retval
bool CascadeClassifier_read_0(cvjs::Call *call, cv::CascadeClassifier *self, js::Value *result) {
    // its arguments: 1 to 1
    if (!call->hasArguments(1, 1)) {
        return false;
    }

    jscv::FileNode *arg_node = nullptr;
    if (!call->wrapper(0, "node", "a FileNode", &arg_node)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->read(*arg_node->object);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.CascadeClassifier.read: its variants in their order.
js::Value method_CascadeClassifier_read(cv::CascadeClassifier *self, js::Args args) {
    cvjs::Call call(args, "CascadeClassifier.read");
    if (self == nullptr) {
        return js::fail("cv.CascadeClassifier.read: the object is disposed");
    }

    js::Value result;
    if (CascadeClassifier_read_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CascadeClassifier.read(node) -> retval");
}

// CascadeClassifier.detectMultiScale(image[, scaleFactor[, minNeighbors[, flags[, minSize[, maxSize]]]]]) -> objects
bool CascadeClassifier_detectMultiScale_0(cvjs::Call *call, cv::CascadeClassifier *self, js::Value *result) {
    // its arguments: 1 to 6
    if (!call->hasArguments(1, 6)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    double arg_scaleFactor = 1.1;
    if (!call->optional(1, "scaleFactor", &arg_scaleFactor)) {
        return false;
    }

    int arg_minNeighbors = 3;
    if (!call->optional(2, "minNeighbors", &arg_minNeighbors)) {
        return false;
    }

    int arg_flags = 0;
    if (!call->optional(3, "flags", &arg_flags)) {
        return false;
    }

    cv::Size arg_minSize = Size();
    if (!call->optional(4, "minSize", &arg_minSize)) {
        return false;
    }

    cv::Size arg_maxSize = Size();
    if (!call->optional(5, "maxSize", &arg_maxSize)) {
        return false;
    }

    std::vector<cv::Rect> arg_objects{};
    // the call
    bool ran = call->run([&]() {
        self->detectMultiScale(arg_image, arg_objects, arg_scaleFactor, arg_minNeighbors, arg_flags, arg_minSize, arg_maxSize);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_objects) });
    return true;
}

// cv.CascadeClassifier.detectMultiScale: its variants in their order.
js::Value method_CascadeClassifier_detectMultiScale(cv::CascadeClassifier *self, js::Args args) {
    cvjs::Call call(args, "CascadeClassifier.detectMultiScale");
    if (self == nullptr) {
        return js::fail("cv.CascadeClassifier.detectMultiScale: the object is disposed");
    }

    js::Value result;
    if (CascadeClassifier_detectMultiScale_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CascadeClassifier.detectMultiScale(image[, scaleFactor[, minNeighbors[, flags[, minSize[, maxSize]]]]]) -> objects");
}

// CascadeClassifier.detectMultiScale2(image[, scaleFactor[, minNeighbors[, flags[, minSize[, maxSize]]]]]) -> objects, numDetections
bool CascadeClassifier_detectMultiScale2_0(cvjs::Call *call, cv::CascadeClassifier *self, js::Value *result) {
    // its arguments: 1 to 6
    if (!call->hasArguments(1, 6)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    double arg_scaleFactor = 1.1;
    if (!call->optional(1, "scaleFactor", &arg_scaleFactor)) {
        return false;
    }

    int arg_minNeighbors = 3;
    if (!call->optional(2, "minNeighbors", &arg_minNeighbors)) {
        return false;
    }

    int arg_flags = 0;
    if (!call->optional(3, "flags", &arg_flags)) {
        return false;
    }

    cv::Size arg_minSize = Size();
    if (!call->optional(4, "minSize", &arg_minSize)) {
        return false;
    }

    cv::Size arg_maxSize = Size();
    if (!call->optional(5, "maxSize", &arg_maxSize)) {
        return false;
    }

    std::vector<cv::Rect> arg_objects{};
    std::vector<int> arg_numDetections{};
    // the call
    bool ran = call->run([&]() {
        self->detectMultiScale(arg_image, arg_objects, arg_numDetections, arg_scaleFactor, arg_minNeighbors, arg_flags, arg_minSize, arg_maxSize);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_objects), call->value(arg_numDetections) });
    return true;
}

// cv.CascadeClassifier.detectMultiScale2: its variants in their order.
js::Value method_CascadeClassifier_detectMultiScale2(cv::CascadeClassifier *self, js::Args args) {
    cvjs::Call call(args, "CascadeClassifier.detectMultiScale2");
    if (self == nullptr) {
        return js::fail("cv.CascadeClassifier.detectMultiScale2: the object is disposed");
    }

    js::Value result;
    if (CascadeClassifier_detectMultiScale2_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CascadeClassifier.detectMultiScale2(image[, scaleFactor[, minNeighbors[, flags[, minSize[, maxSize]]]]]) -> objects, numDetections");
}

// CascadeClassifier.detectMultiScale3(image[, scaleFactor[, minNeighbors[, flags[, minSize[, maxSize[, outputRejectLevels]]]]]]) -> objects, rejectLevels, levelWeights
bool CascadeClassifier_detectMultiScale3_0(cvjs::Call *call, cv::CascadeClassifier *self, js::Value *result) {
    // its arguments: 1 to 7
    if (!call->hasArguments(1, 7)) {
        return false;
    }

    cv::Mat arg_image;
    if (!call->input(0, "image", &arg_image)) {
        return false;
    }

    double arg_scaleFactor = 1.1;
    if (!call->optional(1, "scaleFactor", &arg_scaleFactor)) {
        return false;
    }

    int arg_minNeighbors = 3;
    if (!call->optional(2, "minNeighbors", &arg_minNeighbors)) {
        return false;
    }

    int arg_flags = 0;
    if (!call->optional(3, "flags", &arg_flags)) {
        return false;
    }

    cv::Size arg_minSize = Size();
    if (!call->optional(4, "minSize", &arg_minSize)) {
        return false;
    }

    cv::Size arg_maxSize = Size();
    if (!call->optional(5, "maxSize", &arg_maxSize)) {
        return false;
    }

    bool arg_outputRejectLevels = false;
    if (!call->optional(6, "outputRejectLevels", &arg_outputRejectLevels)) {
        return false;
    }

    std::vector<cv::Rect> arg_objects{};
    std::vector<int> arg_rejectLevels{};
    std::vector<double> arg_levelWeights{};
    // the call
    bool ran = call->run([&]() {
        self->detectMultiScale(arg_image, arg_objects, arg_rejectLevels, arg_levelWeights, arg_scaleFactor, arg_minNeighbors, arg_flags, arg_minSize, arg_maxSize, arg_outputRejectLevels);
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(arg_objects), call->value(arg_rejectLevels), call->value(arg_levelWeights) });
    return true;
}

// cv.CascadeClassifier.detectMultiScale3: its variants in their order.
js::Value method_CascadeClassifier_detectMultiScale3(cv::CascadeClassifier *self, js::Args args) {
    cvjs::Call call(args, "CascadeClassifier.detectMultiScale3");
    if (self == nullptr) {
        return js::fail("cv.CascadeClassifier.detectMultiScale3: the object is disposed");
    }

    js::Value result;
    if (CascadeClassifier_detectMultiScale3_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CascadeClassifier.detectMultiScale3(image[, scaleFactor[, minNeighbors[, flags[, minSize[, maxSize[, outputRejectLevels]]]]]]) -> objects, rejectLevels, levelWeights");
}

// CascadeClassifier.isOldFormatCascade() -> retval
bool CascadeClassifier_isOldFormatCascade_0(cvjs::Call *call, cv::CascadeClassifier *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    bool retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (bool)self->isOldFormatCascade();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.CascadeClassifier.isOldFormatCascade: its variants in their order.
js::Value method_CascadeClassifier_isOldFormatCascade(cv::CascadeClassifier *self, js::Args args) {
    cvjs::Call call(args, "CascadeClassifier.isOldFormatCascade");
    if (self == nullptr) {
        return js::fail("cv.CascadeClassifier.isOldFormatCascade: the object is disposed");
    }

    js::Value result;
    if (CascadeClassifier_isOldFormatCascade_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CascadeClassifier.isOldFormatCascade() -> retval");
}

// CascadeClassifier.getOriginalWindowSize() -> retval
bool CascadeClassifier_getOriginalWindowSize_0(cvjs::Call *call, cv::CascadeClassifier *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    cv::Size retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (cv::Size)self->getOriginalWindowSize();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.CascadeClassifier.getOriginalWindowSize: its variants in their order.
js::Value method_CascadeClassifier_getOriginalWindowSize(cv::CascadeClassifier *self, js::Args args) {
    cvjs::Call call(args, "CascadeClassifier.getOriginalWindowSize");
    if (self == nullptr) {
        return js::fail("cv.CascadeClassifier.getOriginalWindowSize: the object is disposed");
    }

    js::Value result;
    if (CascadeClassifier_getOriginalWindowSize_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CascadeClassifier.getOriginalWindowSize() -> retval");
}

// CascadeClassifier.getFeatureType() -> retval
bool CascadeClassifier_getFeatureType_0(cvjs::Call *call, cv::CascadeClassifier *self, js::Value *result) {
    // its arguments: 0 to 0
    if (!call->hasArguments(0, 0)) {
        return false;
    }

    int retval{};
    // the call
    bool ran = call->run([&]() {
        retval = (int)self->getFeatureType();
    });
    if (!ran) {
        *result = js::Value();
        return true;
    }

    // its results
    *result = call->results({ call->value(retval) });
    return true;
}

// cv.CascadeClassifier.getFeatureType: its variants in their order.
js::Value method_CascadeClassifier_getFeatureType(cv::CascadeClassifier *self, js::Args args) {
    cvjs::Call call(args, "CascadeClassifier.getFeatureType");
    if (self == nullptr) {
        return js::fail("cv.CascadeClassifier.getFeatureType: the object is disposed");
    }

    js::Value result;
    if (CascadeClassifier_getFeatureType_0(&call, self, &result)) {
        return result;
    }

    return call.refused("  CascadeClassifier.getFeatureType() -> retval");
}

} // namespace

/**
 * CLAHE.clear: its dispatcher.
 */
js::Value jscv::CLAHE::clear(js::Args args) {
    return method_CLAHE_clear(object.get(), args);
}

/**
 * CLAHE.write: its dispatcher.
 */
js::Value jscv::CLAHE::write(js::Args args) {
    return method_CLAHE_write(object.get(), args);
}

/**
 * CLAHE.read: its dispatcher.
 */
js::Value jscv::CLAHE::read(js::Args args) {
    return method_CLAHE_read(object.get(), args);
}

/**
 * CLAHE.empty: its dispatcher.
 */
js::Value jscv::CLAHE::empty(js::Args args) {
    return method_CLAHE_empty(object.get(), args);
}

/**
 * CLAHE.getDefaultName: its dispatcher.
 */
js::Value jscv::CLAHE::getDefaultName(js::Args args) {
    return method_CLAHE_getDefaultName(object.get(), args);
}

/**
 * CLAHE.apply: its dispatcher.
 */
js::Value jscv::CLAHE::apply(js::Args args) {
    return method_CLAHE_apply(object.get(), args);
}

/**
 * CLAHE.setClipLimit: its dispatcher.
 */
js::Value jscv::CLAHE::setClipLimit(js::Args args) {
    return method_CLAHE_setClipLimit(object.get(), args);
}

/**
 * CLAHE.getClipLimit: its dispatcher.
 */
js::Value jscv::CLAHE::getClipLimit(js::Args args) {
    return method_CLAHE_getClipLimit(object.get(), args);
}

/**
 * CLAHE.setTilesGridSize: its dispatcher.
 */
js::Value jscv::CLAHE::setTilesGridSize(js::Args args) {
    return method_CLAHE_setTilesGridSize(object.get(), args);
}

/**
 * CLAHE.getTilesGridSize: its dispatcher.
 */
js::Value jscv::CLAHE::getTilesGridSize(js::Args args) {
    return method_CLAHE_getTilesGridSize(object.get(), args);
}

/**
 * CLAHE.setBitShift: its dispatcher.
 */
js::Value jscv::CLAHE::setBitShift(js::Args args) {
    return method_CLAHE_setBitShift(object.get(), args);
}

/**
 * CLAHE.getBitShift: its dispatcher.
 */
js::Value jscv::CLAHE::getBitShift(js::Args args) {
    return method_CLAHE_getBitShift(object.get(), args);
}

/**
 * CLAHE.collectGarbage: its dispatcher.
 */
js::Value jscv::CLAHE::collectGarbage(js::Args args) {
    return method_CLAHE_collectGarbage(object.get(), args);
}

/**
 * The object let go.
 */
void jscv::CLAHE::dispose() {
    object.release();
}

/**
 * LineSegmentDetector.clear: its dispatcher.
 */
js::Value jscv::LineSegmentDetector::clear(js::Args args) {
    return method_LineSegmentDetector_clear(object.get(), args);
}

/**
 * LineSegmentDetector.write: its dispatcher.
 */
js::Value jscv::LineSegmentDetector::write(js::Args args) {
    return method_LineSegmentDetector_write(object.get(), args);
}

/**
 * LineSegmentDetector.read: its dispatcher.
 */
js::Value jscv::LineSegmentDetector::read(js::Args args) {
    return method_LineSegmentDetector_read(object.get(), args);
}

/**
 * LineSegmentDetector.empty: its dispatcher.
 */
js::Value jscv::LineSegmentDetector::empty(js::Args args) {
    return method_LineSegmentDetector_empty(object.get(), args);
}

/**
 * LineSegmentDetector.getDefaultName: its dispatcher.
 */
js::Value jscv::LineSegmentDetector::getDefaultName(js::Args args) {
    return method_LineSegmentDetector_getDefaultName(object.get(), args);
}

/**
 * LineSegmentDetector.detect: its dispatcher.
 */
js::Value jscv::LineSegmentDetector::detect(js::Args args) {
    return method_LineSegmentDetector_detect(object.get(), args);
}

/**
 * LineSegmentDetector.drawSegments: its dispatcher.
 */
js::Value jscv::LineSegmentDetector::drawSegments(js::Args args) {
    return method_LineSegmentDetector_drawSegments(object.get(), args);
}

/**
 * LineSegmentDetector.compareSegments: its dispatcher.
 */
js::Value jscv::LineSegmentDetector::compareSegments(js::Args args) {
    return method_LineSegmentDetector_compareSegments(object.get(), args);
}

/**
 * The object let go.
 */
void jscv::LineSegmentDetector::dispose() {
    object.release();
}

/**
 * GeneralizedHoughBallard.clear: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::clear(js::Args args) {
    return method_GeneralizedHoughBallard_clear(object.get(), args);
}

/**
 * GeneralizedHoughBallard.write: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::write(js::Args args) {
    return method_GeneralizedHoughBallard_write(object.get(), args);
}

/**
 * GeneralizedHoughBallard.read: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::read(js::Args args) {
    return method_GeneralizedHoughBallard_read(object.get(), args);
}

/**
 * GeneralizedHoughBallard.empty: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::empty(js::Args args) {
    return method_GeneralizedHoughBallard_empty(object.get(), args);
}

/**
 * GeneralizedHoughBallard.getDefaultName: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::getDefaultName(js::Args args) {
    return method_GeneralizedHoughBallard_getDefaultName(object.get(), args);
}

/**
 * GeneralizedHoughBallard.setTemplate: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::setTemplate(js::Args args) {
    return method_GeneralizedHoughBallard_setTemplate(object.get(), args);
}

/**
 * GeneralizedHoughBallard.detect: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::detect(js::Args args) {
    return method_GeneralizedHoughBallard_detect(object.get(), args);
}

/**
 * GeneralizedHoughBallard.setCannyLowThresh: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::setCannyLowThresh(js::Args args) {
    return method_GeneralizedHoughBallard_setCannyLowThresh(object.get(), args);
}

/**
 * GeneralizedHoughBallard.getCannyLowThresh: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::getCannyLowThresh(js::Args args) {
    return method_GeneralizedHoughBallard_getCannyLowThresh(object.get(), args);
}

/**
 * GeneralizedHoughBallard.setCannyHighThresh: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::setCannyHighThresh(js::Args args) {
    return method_GeneralizedHoughBallard_setCannyHighThresh(object.get(), args);
}

/**
 * GeneralizedHoughBallard.getCannyHighThresh: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::getCannyHighThresh(js::Args args) {
    return method_GeneralizedHoughBallard_getCannyHighThresh(object.get(), args);
}

/**
 * GeneralizedHoughBallard.setMinDist: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::setMinDist(js::Args args) {
    return method_GeneralizedHoughBallard_setMinDist(object.get(), args);
}

/**
 * GeneralizedHoughBallard.getMinDist: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::getMinDist(js::Args args) {
    return method_GeneralizedHoughBallard_getMinDist(object.get(), args);
}

/**
 * GeneralizedHoughBallard.setDp: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::setDp(js::Args args) {
    return method_GeneralizedHoughBallard_setDp(object.get(), args);
}

/**
 * GeneralizedHoughBallard.getDp: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::getDp(js::Args args) {
    return method_GeneralizedHoughBallard_getDp(object.get(), args);
}

/**
 * GeneralizedHoughBallard.setMaxBufferSize: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::setMaxBufferSize(js::Args args) {
    return method_GeneralizedHoughBallard_setMaxBufferSize(object.get(), args);
}

/**
 * GeneralizedHoughBallard.getMaxBufferSize: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::getMaxBufferSize(js::Args args) {
    return method_GeneralizedHoughBallard_getMaxBufferSize(object.get(), args);
}

/**
 * GeneralizedHoughBallard.setLevels: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::setLevels(js::Args args) {
    return method_GeneralizedHoughBallard_setLevels(object.get(), args);
}

/**
 * GeneralizedHoughBallard.getLevels: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::getLevels(js::Args args) {
    return method_GeneralizedHoughBallard_getLevels(object.get(), args);
}

/**
 * GeneralizedHoughBallard.setVotesThreshold: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::setVotesThreshold(js::Args args) {
    return method_GeneralizedHoughBallard_setVotesThreshold(object.get(), args);
}

/**
 * GeneralizedHoughBallard.getVotesThreshold: its dispatcher.
 */
js::Value jscv::GeneralizedHoughBallard::getVotesThreshold(js::Args args) {
    return method_GeneralizedHoughBallard_getVotesThreshold(object.get(), args);
}

/**
 * The object let go.
 */
void jscv::GeneralizedHoughBallard::dispose() {
    object.release();
}

/**
 * GeneralizedHoughGuil.clear: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::clear(js::Args args) {
    return method_GeneralizedHoughGuil_clear(object.get(), args);
}

/**
 * GeneralizedHoughGuil.write: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::write(js::Args args) {
    return method_GeneralizedHoughGuil_write(object.get(), args);
}

/**
 * GeneralizedHoughGuil.read: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::read(js::Args args) {
    return method_GeneralizedHoughGuil_read(object.get(), args);
}

/**
 * GeneralizedHoughGuil.empty: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::empty(js::Args args) {
    return method_GeneralizedHoughGuil_empty(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getDefaultName: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getDefaultName(js::Args args) {
    return method_GeneralizedHoughGuil_getDefaultName(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setTemplate: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setTemplate(js::Args args) {
    return method_GeneralizedHoughGuil_setTemplate(object.get(), args);
}

/**
 * GeneralizedHoughGuil.detect: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::detect(js::Args args) {
    return method_GeneralizedHoughGuil_detect(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setCannyLowThresh: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setCannyLowThresh(js::Args args) {
    return method_GeneralizedHoughGuil_setCannyLowThresh(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getCannyLowThresh: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getCannyLowThresh(js::Args args) {
    return method_GeneralizedHoughGuil_getCannyLowThresh(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setCannyHighThresh: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setCannyHighThresh(js::Args args) {
    return method_GeneralizedHoughGuil_setCannyHighThresh(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getCannyHighThresh: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getCannyHighThresh(js::Args args) {
    return method_GeneralizedHoughGuil_getCannyHighThresh(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setMinDist: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setMinDist(js::Args args) {
    return method_GeneralizedHoughGuil_setMinDist(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getMinDist: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getMinDist(js::Args args) {
    return method_GeneralizedHoughGuil_getMinDist(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setDp: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setDp(js::Args args) {
    return method_GeneralizedHoughGuil_setDp(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getDp: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getDp(js::Args args) {
    return method_GeneralizedHoughGuil_getDp(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setMaxBufferSize: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setMaxBufferSize(js::Args args) {
    return method_GeneralizedHoughGuil_setMaxBufferSize(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getMaxBufferSize: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getMaxBufferSize(js::Args args) {
    return method_GeneralizedHoughGuil_getMaxBufferSize(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setXi: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setXi(js::Args args) {
    return method_GeneralizedHoughGuil_setXi(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getXi: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getXi(js::Args args) {
    return method_GeneralizedHoughGuil_getXi(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setLevels: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setLevels(js::Args args) {
    return method_GeneralizedHoughGuil_setLevels(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getLevels: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getLevels(js::Args args) {
    return method_GeneralizedHoughGuil_getLevels(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setAngleEpsilon: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setAngleEpsilon(js::Args args) {
    return method_GeneralizedHoughGuil_setAngleEpsilon(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getAngleEpsilon: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getAngleEpsilon(js::Args args) {
    return method_GeneralizedHoughGuil_getAngleEpsilon(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setMinAngle: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setMinAngle(js::Args args) {
    return method_GeneralizedHoughGuil_setMinAngle(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getMinAngle: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getMinAngle(js::Args args) {
    return method_GeneralizedHoughGuil_getMinAngle(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setMaxAngle: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setMaxAngle(js::Args args) {
    return method_GeneralizedHoughGuil_setMaxAngle(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getMaxAngle: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getMaxAngle(js::Args args) {
    return method_GeneralizedHoughGuil_getMaxAngle(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setAngleStep: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setAngleStep(js::Args args) {
    return method_GeneralizedHoughGuil_setAngleStep(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getAngleStep: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getAngleStep(js::Args args) {
    return method_GeneralizedHoughGuil_getAngleStep(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setAngleThresh: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setAngleThresh(js::Args args) {
    return method_GeneralizedHoughGuil_setAngleThresh(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getAngleThresh: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getAngleThresh(js::Args args) {
    return method_GeneralizedHoughGuil_getAngleThresh(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setMinScale: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setMinScale(js::Args args) {
    return method_GeneralizedHoughGuil_setMinScale(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getMinScale: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getMinScale(js::Args args) {
    return method_GeneralizedHoughGuil_getMinScale(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setMaxScale: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setMaxScale(js::Args args) {
    return method_GeneralizedHoughGuil_setMaxScale(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getMaxScale: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getMaxScale(js::Args args) {
    return method_GeneralizedHoughGuil_getMaxScale(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setScaleStep: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setScaleStep(js::Args args) {
    return method_GeneralizedHoughGuil_setScaleStep(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getScaleStep: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getScaleStep(js::Args args) {
    return method_GeneralizedHoughGuil_getScaleStep(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setScaleThresh: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setScaleThresh(js::Args args) {
    return method_GeneralizedHoughGuil_setScaleThresh(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getScaleThresh: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getScaleThresh(js::Args args) {
    return method_GeneralizedHoughGuil_getScaleThresh(object.get(), args);
}

/**
 * GeneralizedHoughGuil.setPosThresh: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::setPosThresh(js::Args args) {
    return method_GeneralizedHoughGuil_setPosThresh(object.get(), args);
}

/**
 * GeneralizedHoughGuil.getPosThresh: its dispatcher.
 */
js::Value jscv::GeneralizedHoughGuil::getPosThresh(js::Args args) {
    return method_GeneralizedHoughGuil_getPosThresh(object.get(), args);
}

/**
 * The object let go.
 */
void jscv::GeneralizedHoughGuil::dispose() {
    object.release();
}

/**
 * new cv.FileStorage(...): its dispatcher fills the object.
 */
js::Value jscv::FileStorage::init(js::Args args) {
    return construct_FileStorage_new(&object, args);
}

/**
 * FileStorage.isOpened: its dispatcher.
 */
js::Value jscv::FileStorage::isOpened(js::Args args) {
    return method_FileStorage_isOpened(object.get(), args);
}

/**
 * FileStorage.release: its dispatcher.
 */
js::Value jscv::FileStorage::release(js::Args args) {
    return method_FileStorage_release(object.get(), args);
}

/**
 * FileStorage.releaseAndGetString: its dispatcher.
 */
js::Value jscv::FileStorage::releaseAndGetString(js::Args args) {
    return method_FileStorage_releaseAndGetString(object.get(), args);
}

/**
 * FileStorage.getFirstTopLevelNode: its dispatcher.
 */
js::Value jscv::FileStorage::getFirstTopLevelNode(js::Args args) {
    js::Value result = method_FileStorage_getFirstTopLevelNode(object.get(), args);
    keepSource<jscv::FileNode>(result, object);
    return result;
}

/**
 * FileStorage.root: its dispatcher.
 */
js::Value jscv::FileStorage::root(js::Args args) {
    js::Value result = method_FileStorage_root(object.get(), args);
    keepSource<jscv::FileNode>(result, object);
    return result;
}

/**
 * FileStorage.getNode: its dispatcher.
 */
js::Value jscv::FileStorage::getNode(js::Args args) {
    js::Value result = method_FileStorage_getNode(object.get(), args);
    keepSource<jscv::FileNode>(result, object);
    return result;
}

/**
 * FileStorage.write: its dispatcher.
 */
js::Value jscv::FileStorage::write(js::Args args) {
    return method_FileStorage_write(object.get(), args);
}

/**
 * FileStorage.writeComment: its dispatcher.
 */
js::Value jscv::FileStorage::writeComment(js::Args args) {
    return method_FileStorage_writeComment(object.get(), args);
}

/**
 * FileStorage.startWriteStruct: its dispatcher.
 */
js::Value jscv::FileStorage::startWriteStruct(js::Args args) {
    return method_FileStorage_startWriteStruct(object.get(), args);
}

/**
 * FileStorage.endWriteStruct: its dispatcher.
 */
js::Value jscv::FileStorage::endWriteStruct(js::Args args) {
    return method_FileStorage_endWriteStruct(object.get(), args);
}

/**
 * FileStorage.getFormat: its dispatcher.
 */
js::Value jscv::FileStorage::getFormat(js::Args args) {
    return method_FileStorage_getFormat(object.get(), args);
}

/**
 * The object let go.
 */
void jscv::FileStorage::dispose() {
    object.release();
}

/**
 * new cv.FileNode(...): its dispatcher fills the object.
 */
js::Value jscv::FileNode::init(js::Args args) {
    return construct_FileNode_new(&object, args);
}

/**
 * FileNode.getNode: its dispatcher.
 */
js::Value jscv::FileNode::getNode(js::Args args) {
    js::Value result = method_FileNode_getNode(object.get(), args);
    keepSource<jscv::FileNode>(result, source);
    return result;
}

/**
 * FileNode.at: its dispatcher.
 */
js::Value jscv::FileNode::at(js::Args args) {
    js::Value result = method_FileNode_at(object.get(), args);
    keepSource<jscv::FileNode>(result, source);
    return result;
}

/**
 * FileNode.keys: its dispatcher.
 */
js::Value jscv::FileNode::keys(js::Args args) {
    return method_FileNode_keys(object.get(), args);
}

/**
 * FileNode.type: its dispatcher.
 */
js::Value jscv::FileNode::type(js::Args args) {
    return method_FileNode_type(object.get(), args);
}

/**
 * FileNode.empty: its dispatcher.
 */
js::Value jscv::FileNode::empty(js::Args args) {
    return method_FileNode_empty(object.get(), args);
}

/**
 * FileNode.isNone: its dispatcher.
 */
js::Value jscv::FileNode::isNone(js::Args args) {
    return method_FileNode_isNone(object.get(), args);
}

/**
 * FileNode.isSeq: its dispatcher.
 */
js::Value jscv::FileNode::isSeq(js::Args args) {
    return method_FileNode_isSeq(object.get(), args);
}

/**
 * FileNode.isMap: its dispatcher.
 */
js::Value jscv::FileNode::isMap(js::Args args) {
    return method_FileNode_isMap(object.get(), args);
}

/**
 * FileNode.isInt: its dispatcher.
 */
js::Value jscv::FileNode::isInt(js::Args args) {
    return method_FileNode_isInt(object.get(), args);
}

/**
 * FileNode.isReal: its dispatcher.
 */
js::Value jscv::FileNode::isReal(js::Args args) {
    return method_FileNode_isReal(object.get(), args);
}

/**
 * FileNode.isString: its dispatcher.
 */
js::Value jscv::FileNode::isString(js::Args args) {
    return method_FileNode_isString(object.get(), args);
}

/**
 * FileNode.isNamed: its dispatcher.
 */
js::Value jscv::FileNode::isNamed(js::Args args) {
    return method_FileNode_isNamed(object.get(), args);
}

/**
 * FileNode.name: its dispatcher.
 */
js::Value jscv::FileNode::name(js::Args args) {
    return method_FileNode_name(object.get(), args);
}

/**
 * FileNode.size: its dispatcher.
 */
js::Value jscv::FileNode::size(js::Args args) {
    return method_FileNode_size(object.get(), args);
}

/**
 * FileNode.rawSize: its dispatcher.
 */
js::Value jscv::FileNode::rawSize(js::Args args) {
    return method_FileNode_rawSize(object.get(), args);
}

/**
 * FileNode.real: its dispatcher.
 */
js::Value jscv::FileNode::real(js::Args args) {
    return method_FileNode_real(object.get(), args);
}

/**
 * FileNode.string: its dispatcher.
 */
js::Value jscv::FileNode::string(js::Args args) {
    return method_FileNode_string(object.get(), args);
}

/**
 * FileNode.mat: its dispatcher.
 */
js::Value jscv::FileNode::mat(js::Args args) {
    return method_FileNode_mat(object.get(), args);
}

/**
 * The object let go.
 */
void jscv::FileNode::dispose() {
    object.release();
    source.release();
}

/**
 * new cv.CascadeClassifier(...): its dispatcher fills the object.
 */
js::Value jscv::CascadeClassifier::init(js::Args args) {
    return construct_CascadeClassifier_new(&object, args);
}

/**
 * CascadeClassifier.empty: its dispatcher.
 */
js::Value jscv::CascadeClassifier::empty(js::Args args) {
    return method_CascadeClassifier_empty(object.get(), args);
}

/**
 * CascadeClassifier.read: its dispatcher.
 */
js::Value jscv::CascadeClassifier::read(js::Args args) {
    return method_CascadeClassifier_read(object.get(), args);
}

/**
 * CascadeClassifier.detectMultiScale: its dispatcher.
 */
js::Value jscv::CascadeClassifier::detectMultiScale(js::Args args) {
    return method_CascadeClassifier_detectMultiScale(object.get(), args);
}

/**
 * CascadeClassifier.detectMultiScale2: its dispatcher.
 */
js::Value jscv::CascadeClassifier::detectMultiScale2(js::Args args) {
    return method_CascadeClassifier_detectMultiScale2(object.get(), args);
}

/**
 * CascadeClassifier.detectMultiScale3: its dispatcher.
 */
js::Value jscv::CascadeClassifier::detectMultiScale3(js::Args args) {
    return method_CascadeClassifier_detectMultiScale3(object.get(), args);
}

/**
 * CascadeClassifier.isOldFormatCascade: its dispatcher.
 */
js::Value jscv::CascadeClassifier::isOldFormatCascade(js::Args args) {
    return method_CascadeClassifier_isOldFormatCascade(object.get(), args);
}

/**
 * CascadeClassifier.getOriginalWindowSize: its dispatcher.
 */
js::Value jscv::CascadeClassifier::getOriginalWindowSize(js::Args args) {
    return method_CascadeClassifier_getOriginalWindowSize(object.get(), args);
}

/**
 * CascadeClassifier.getFeatureType: its dispatcher.
 */
js::Value jscv::CascadeClassifier::getFeatureType(js::Args args) {
    return method_CascadeClassifier_getFeatureType(object.get(), args);
}

/**
 * The object let go.
 */
void jscv::CascadeClassifier::dispose() {
    object.release();
}

/**
 * The functions, the classes, then the constants.
 */
void registerOpenCvFunctions(js::ModuleBuilder &module) {
    JS_FUNCTION_AS(module, fn_borderInterpolate, "borderInterpolate");
    JS_FUNCTION_AS(module, fn_copyMakeBorder, "copyMakeBorder");
    JS_FUNCTION_AS(module, fn_add, "add");
    JS_FUNCTION_AS(module, fn_subtract, "subtract");
    JS_FUNCTION_AS(module, fn_multiply, "multiply");
    JS_FUNCTION_AS(module, fn_divide, "divide");
    JS_FUNCTION_AS(module, fn_scaleAdd, "scaleAdd");
    JS_FUNCTION_AS(module, fn_addWeighted, "addWeighted");
    JS_FUNCTION_AS(module, fn_convertScaleAbs, "convertScaleAbs");
    JS_FUNCTION_AS(module, fn_convertFp16, "convertFp16");
    JS_FUNCTION_AS(module, fn_LUT, "LUT");
    JS_FUNCTION_AS(module, fn_sumElems, "sumElems");
    JS_FUNCTION_AS(module, fn_hasNonZero, "hasNonZero");
    JS_FUNCTION_AS(module, fn_countNonZero, "countNonZero");
    JS_FUNCTION_AS(module, fn_findNonZero, "findNonZero");
    JS_FUNCTION_AS(module, fn_mean, "mean");
    JS_FUNCTION_AS(module, fn_meanStdDev, "meanStdDev");
    JS_FUNCTION_AS(module, fn_norm, "norm");
    JS_FUNCTION_AS(module, fn_PSNR, "PSNR");
    JS_FUNCTION_AS(module, fn_batchDistance, "batchDistance");
    JS_FUNCTION_AS(module, fn_normalize, "normalize");
    JS_FUNCTION_AS(module, fn_minMaxLoc, "minMaxLoc");
    JS_FUNCTION_AS(module, fn_reduceArgMin, "reduceArgMin");
    JS_FUNCTION_AS(module, fn_reduceArgMax, "reduceArgMax");
    JS_FUNCTION_AS(module, fn_reduce, "reduce");
    JS_FUNCTION_AS(module, fn_merge, "merge");
    JS_FUNCTION_AS(module, fn_split, "split");
    JS_FUNCTION_AS(module, fn_mixChannels, "mixChannels");
    JS_FUNCTION_AS(module, fn_extractChannel, "extractChannel");
    JS_FUNCTION_AS(module, fn_insertChannel, "insertChannel");
    JS_FUNCTION_AS(module, fn_flip, "flip");
    JS_FUNCTION_AS(module, fn_flipND, "flipND");
    JS_FUNCTION_AS(module, fn_broadcast, "broadcast");
    JS_FUNCTION_AS(module, fn_rotate, "rotate");
    JS_FUNCTION_AS(module, fn_repeat, "repeat");
    JS_FUNCTION_AS(module, fn_hconcat, "hconcat");
    JS_FUNCTION_AS(module, fn_vconcat, "vconcat");
    JS_FUNCTION_AS(module, fn_bitwise_and, "bitwise_and");
    JS_FUNCTION_AS(module, fn_bitwise_or, "bitwise_or");
    JS_FUNCTION_AS(module, fn_bitwise_xor, "bitwise_xor");
    JS_FUNCTION_AS(module, fn_bitwise_not, "bitwise_not");
    JS_FUNCTION_AS(module, fn_absdiff, "absdiff");
    JS_FUNCTION_AS(module, fn_copyTo, "copyTo");
    JS_FUNCTION_AS(module, fn_inRange, "inRange");
    JS_FUNCTION_AS(module, fn_compare, "compare");
    JS_FUNCTION_AS(module, fn_min, "min");
    JS_FUNCTION_AS(module, fn_max, "max");
    JS_FUNCTION_AS(module, fn_sqrt, "sqrt");
    JS_FUNCTION_AS(module, fn_pow, "pow");
    JS_FUNCTION_AS(module, fn_exp, "exp");
    JS_FUNCTION_AS(module, fn_log, "log");
    JS_FUNCTION_AS(module, fn_polarToCart, "polarToCart");
    JS_FUNCTION_AS(module, fn_cartToPolar, "cartToPolar");
    JS_FUNCTION_AS(module, fn_phase, "phase");
    JS_FUNCTION_AS(module, fn_magnitude, "magnitude");
    JS_FUNCTION_AS(module, fn_checkRange, "checkRange");
    JS_FUNCTION_AS(module, fn_patchNaNs, "patchNaNs");
    JS_FUNCTION_AS(module, fn_gemm, "gemm");
    JS_FUNCTION_AS(module, fn_mulTransposed, "mulTransposed");
    JS_FUNCTION_AS(module, fn_transpose, "transpose");
    JS_FUNCTION_AS(module, fn_transposeND, "transposeND");
    JS_FUNCTION_AS(module, fn_transform, "transform");
    JS_FUNCTION_AS(module, fn_perspectiveTransform, "perspectiveTransform");
    JS_FUNCTION_AS(module, fn_completeSymm, "completeSymm");
    JS_FUNCTION_AS(module, fn_setIdentity, "setIdentity");
    JS_FUNCTION_AS(module, fn_determinant, "determinant");
    JS_FUNCTION_AS(module, fn_trace, "trace");
    JS_FUNCTION_AS(module, fn_invert, "invert");
    JS_FUNCTION_AS(module, fn_solve, "solve");
    JS_FUNCTION_AS(module, fn_sort, "sort");
    JS_FUNCTION_AS(module, fn_sortIdx, "sortIdx");
    JS_FUNCTION_AS(module, fn_solveCubic, "solveCubic");
    JS_FUNCTION_AS(module, fn_solvePoly, "solvePoly");
    JS_FUNCTION_AS(module, fn_eigen, "eigen");
    JS_FUNCTION_AS(module, fn_eigenNonSymmetric, "eigenNonSymmetric");
    JS_FUNCTION_AS(module, fn_calcCovarMatrix, "calcCovarMatrix");
    JS_FUNCTION_AS(module, fn_PCACompute, "PCACompute");
    JS_FUNCTION_AS(module, fn_PCACompute2, "PCACompute2");
    JS_FUNCTION_AS(module, fn_PCAProject, "PCAProject");
    JS_FUNCTION_AS(module, fn_PCABackProject, "PCABackProject");
    JS_FUNCTION_AS(module, fn_SVDecomp, "SVDecomp");
    JS_FUNCTION_AS(module, fn_SVBackSubst, "SVBackSubst");
    JS_FUNCTION_AS(module, fn_Mahalanobis, "Mahalanobis");
    JS_FUNCTION_AS(module, fn_dft, "dft");
    JS_FUNCTION_AS(module, fn_idft, "idft");
    JS_FUNCTION_AS(module, fn_dct, "dct");
    JS_FUNCTION_AS(module, fn_idct, "idct");
    JS_FUNCTION_AS(module, fn_mulSpectrums, "mulSpectrums");
    JS_FUNCTION_AS(module, fn_getOptimalDFTSize, "getOptimalDFTSize");
    JS_FUNCTION_AS(module, fn_randu, "randu");
    JS_FUNCTION_AS(module, fn_randn, "randn");
    JS_FUNCTION_AS(module, fn_kmeans, "kmeans");
    JS_FUNCTION_AS(module, fn_createLineSegmentDetector, "createLineSegmentDetector");
    JS_FUNCTION_AS(module, fn_getGaussianKernel, "getGaussianKernel");
    JS_FUNCTION_AS(module, fn_getDerivKernels, "getDerivKernels");
    JS_FUNCTION_AS(module, fn_getGaborKernel, "getGaborKernel");
    JS_FUNCTION_AS(module, fn_getStructuringElement, "getStructuringElement");
    JS_FUNCTION_AS(module, fn_medianBlur, "medianBlur");
    JS_FUNCTION_AS(module, fn_GaussianBlur, "GaussianBlur");
    JS_FUNCTION_AS(module, fn_bilateralFilter, "bilateralFilter");
    JS_FUNCTION_AS(module, fn_boxFilter, "boxFilter");
    JS_FUNCTION_AS(module, fn_sqrBoxFilter, "sqrBoxFilter");
    JS_FUNCTION_AS(module, fn_blur, "blur");
    JS_FUNCTION_AS(module, fn_stackBlur, "stackBlur");
    JS_FUNCTION_AS(module, fn_filter2D, "filter2D");
    JS_FUNCTION_AS(module, fn_sepFilter2D, "sepFilter2D");
    JS_FUNCTION_AS(module, fn_Sobel, "Sobel");
    JS_FUNCTION_AS(module, fn_spatialGradient, "spatialGradient");
    JS_FUNCTION_AS(module, fn_Scharr, "Scharr");
    JS_FUNCTION_AS(module, fn_Laplacian, "Laplacian");
    JS_FUNCTION_AS(module, fn_Canny, "Canny");
    JS_FUNCTION_AS(module, fn_cornerMinEigenVal, "cornerMinEigenVal");
    JS_FUNCTION_AS(module, fn_cornerHarris, "cornerHarris");
    JS_FUNCTION_AS(module, fn_cornerEigenValsAndVecs, "cornerEigenValsAndVecs");
    JS_FUNCTION_AS(module, fn_preCornerDetect, "preCornerDetect");
    JS_FUNCTION_AS(module, fn_cornerSubPix, "cornerSubPix");
    JS_FUNCTION_AS(module, fn_goodFeaturesToTrack, "goodFeaturesToTrack");
    JS_FUNCTION_AS(module, fn_goodFeaturesToTrackWithQuality, "goodFeaturesToTrackWithQuality");
    JS_FUNCTION_AS(module, fn_HoughLines, "HoughLines");
    JS_FUNCTION_AS(module, fn_HoughLinesP, "HoughLinesP");
    JS_FUNCTION_AS(module, fn_HoughLinesPointSet, "HoughLinesPointSet");
    JS_FUNCTION_AS(module, fn_HoughCircles, "HoughCircles");
    JS_FUNCTION_AS(module, fn_erode, "erode");
    JS_FUNCTION_AS(module, fn_dilate, "dilate");
    JS_FUNCTION_AS(module, fn_morphologyEx, "morphologyEx");
    JS_FUNCTION_AS(module, fn_resize, "resize");
    JS_FUNCTION_AS(module, fn_warpAffine, "warpAffine");
    JS_FUNCTION_AS(module, fn_warpPerspective, "warpPerspective");
    JS_FUNCTION_AS(module, fn_remap, "remap");
    JS_FUNCTION_AS(module, fn_convertMaps, "convertMaps");
    JS_FUNCTION_AS(module, fn_getRotationMatrix2D, "getRotationMatrix2D");
    JS_FUNCTION_AS(module, fn_invertAffineTransform, "invertAffineTransform");
    JS_FUNCTION_AS(module, fn_getPerspectiveTransform, "getPerspectiveTransform");
    JS_FUNCTION_AS(module, fn_getAffineTransform, "getAffineTransform");
    JS_FUNCTION_AS(module, fn_getRectSubPix, "getRectSubPix");
    JS_FUNCTION_AS(module, fn_logPolar, "logPolar");
    JS_FUNCTION_AS(module, fn_linearPolar, "linearPolar");
    JS_FUNCTION_AS(module, fn_warpPolar, "warpPolar");
    JS_FUNCTION_AS(module, fn_integral3, "integral3");
    JS_FUNCTION_AS(module, fn_integral, "integral");
    JS_FUNCTION_AS(module, fn_integral2, "integral2");
    JS_FUNCTION_AS(module, fn_accumulate, "accumulate");
    JS_FUNCTION_AS(module, fn_accumulateSquare, "accumulateSquare");
    JS_FUNCTION_AS(module, fn_accumulateProduct, "accumulateProduct");
    JS_FUNCTION_AS(module, fn_accumulateWeighted, "accumulateWeighted");
    JS_FUNCTION_AS(module, fn_phaseCorrelate, "phaseCorrelate");
    JS_FUNCTION_AS(module, fn_phaseCorrelateIterative, "phaseCorrelateIterative");
    JS_FUNCTION_AS(module, fn_createHanningWindow, "createHanningWindow");
    JS_FUNCTION_AS(module, fn_divSpectrums, "divSpectrums");
    JS_FUNCTION_AS(module, fn_threshold, "threshold");
    JS_FUNCTION_AS(module, fn_thresholdWithMask, "thresholdWithMask");
    JS_FUNCTION_AS(module, fn_adaptiveThreshold, "adaptiveThreshold");
    JS_FUNCTION_AS(module, fn_pyrDown, "pyrDown");
    JS_FUNCTION_AS(module, fn_pyrUp, "pyrUp");
    JS_FUNCTION_AS(module, fn_calcHist, "calcHist");
    JS_FUNCTION_AS(module, fn_calcBackProject, "calcBackProject");
    JS_FUNCTION_AS(module, fn_compareHist, "compareHist");
    JS_FUNCTION_AS(module, fn_equalizeHist, "equalizeHist");
    JS_FUNCTION_AS(module, fn_createCLAHE, "createCLAHE");
    JS_FUNCTION_AS(module, fn_watershed, "watershed");
    JS_FUNCTION_AS(module, fn_pyrMeanShiftFiltering, "pyrMeanShiftFiltering");
    JS_FUNCTION_AS(module, fn_grabCut, "grabCut");
    JS_FUNCTION_AS(module, fn_distanceTransformWithLabels, "distanceTransformWithLabels");
    JS_FUNCTION_AS(module, fn_distanceTransform, "distanceTransform");
    JS_FUNCTION_AS(module, fn_floodFill, "floodFill");
    JS_FUNCTION_AS(module, fn_blendLinear, "blendLinear");
    JS_FUNCTION_AS(module, fn_cvtColor, "cvtColor");
    JS_FUNCTION_AS(module, fn_cvtColorTwoPlane, "cvtColorTwoPlane");
    JS_FUNCTION_AS(module, fn_demosaicing, "demosaicing");
    JS_FUNCTION_AS(module, fn_moments, "moments");
    JS_FUNCTION_AS(module, fn_matchTemplate, "matchTemplate");
    JS_FUNCTION_AS(module, fn_connectedComponentsWithAlgorithm, "connectedComponentsWithAlgorithm");
    JS_FUNCTION_AS(module, fn_connectedComponents, "connectedComponents");
    JS_FUNCTION_AS(module, fn_connectedComponentsWithStatsWithAlgorithm, "connectedComponentsWithStatsWithAlgorithm");
    JS_FUNCTION_AS(module, fn_connectedComponentsWithStats, "connectedComponentsWithStats");
    JS_FUNCTION_AS(module, fn_findContours, "findContours");
    JS_FUNCTION_AS(module, fn_findContoursLinkRuns, "findContoursLinkRuns");
    JS_FUNCTION_AS(module, fn_approxPolyDP, "approxPolyDP");
    JS_FUNCTION_AS(module, fn_approxPolyN, "approxPolyN");
    JS_FUNCTION_AS(module, fn_arcLength, "arcLength");
    JS_FUNCTION_AS(module, fn_boundingRect, "boundingRect");
    JS_FUNCTION_AS(module, fn_contourArea, "contourArea");
    JS_FUNCTION_AS(module, fn_minAreaRect, "minAreaRect");
    JS_FUNCTION_AS(module, fn_boxPoints, "boxPoints");
    JS_FUNCTION_AS(module, fn_minEnclosingCircle, "minEnclosingCircle");
    JS_FUNCTION_AS(module, fn_minEnclosingTriangle, "minEnclosingTriangle");
    JS_FUNCTION_AS(module, fn_minEnclosingConvexPolygon, "minEnclosingConvexPolygon");
    JS_FUNCTION_AS(module, fn_matchShapes, "matchShapes");
    JS_FUNCTION_AS(module, fn_convexHull, "convexHull");
    JS_FUNCTION_AS(module, fn_convexityDefects, "convexityDefects");
    JS_FUNCTION_AS(module, fn_isContourConvex, "isContourConvex");
    JS_FUNCTION_AS(module, fn_intersectConvexConvex, "intersectConvexConvex");
    JS_FUNCTION_AS(module, fn_fitEllipse, "fitEllipse");
    JS_FUNCTION_AS(module, fn_fitEllipseAMS, "fitEllipseAMS");
    JS_FUNCTION_AS(module, fn_fitEllipseDirect, "fitEllipseDirect");
    JS_FUNCTION_AS(module, fn_getClosestEllipsePoints, "getClosestEllipsePoints");
    JS_FUNCTION_AS(module, fn_fitLine, "fitLine");
    JS_FUNCTION_AS(module, fn_pointPolygonTest, "pointPolygonTest");
    JS_FUNCTION_AS(module, fn_rotatedRectangleIntersection, "rotatedRectangleIntersection");
    JS_FUNCTION_AS(module, fn_createGeneralizedHoughBallard, "createGeneralizedHoughBallard");
    JS_FUNCTION_AS(module, fn_createGeneralizedHoughGuil, "createGeneralizedHoughGuil");
    JS_FUNCTION_AS(module, fn_applyColorMap, "applyColorMap");
    JS_FUNCTION_AS(module, fn_line, "line");
    JS_FUNCTION_AS(module, fn_arrowedLine, "arrowedLine");
    JS_FUNCTION_AS(module, fn_rectangle, "rectangle");
    JS_FUNCTION_AS(module, fn_circle, "circle");
    JS_FUNCTION_AS(module, fn_ellipse, "ellipse");
    JS_FUNCTION_AS(module, fn_drawMarker, "drawMarker");
    JS_FUNCTION_AS(module, fn_fillConvexPoly, "fillConvexPoly");
    JS_FUNCTION_AS(module, fn_fillPoly, "fillPoly");
    JS_FUNCTION_AS(module, fn_polylines, "polylines");
    JS_FUNCTION_AS(module, fn_drawContours, "drawContours");
    JS_FUNCTION_AS(module, fn_clipLine, "clipLine");
    JS_FUNCTION_AS(module, fn_ellipse2Poly, "ellipse2Poly");
    JS_FUNCTION_AS(module, fn_putText, "putText");
    JS_FUNCTION_AS(module, fn_getTextSize, "getTextSize");
    JS_FUNCTION_AS(module, fn_getFontScaleFromHeight, "getFontScaleFromHeight");
    JS_FUNCTION_AS(module, fn_groupRectangles, "groupRectangles");

    JS_ADD_CLASS(module, jscv::CLAHE);
    JS_ADD_CLASS(module, jscv::LineSegmentDetector);
    JS_ADD_CLASS(module, jscv::GeneralizedHoughBallard);
    JS_ADD_CLASS(module, jscv::GeneralizedHoughGuil);
    JS_ADD_CLASS(module, jscv::FileStorage);
    JS_ADD_CLASS(module, jscv::FileNode);
    JS_ADD_CLASS(module, jscv::CascadeClassifier);

    module.constant("SORT_EVERY_ROW", (double)(cv::SORT_EVERY_ROW));
    module.constant("SORT_EVERY_COLUMN", (double)(cv::SORT_EVERY_COLUMN));
    module.constant("SORT_ASCENDING", (double)(cv::SORT_ASCENDING));
    module.constant("SORT_DESCENDING", (double)(cv::SORT_DESCENDING));
    module.constant("COVAR_SCRAMBLED", (double)(cv::COVAR_SCRAMBLED));
    module.constant("COVAR_NORMAL", (double)(cv::COVAR_NORMAL));
    module.constant("COVAR_USE_AVG", (double)(cv::COVAR_USE_AVG));
    module.constant("COVAR_SCALE", (double)(cv::COVAR_SCALE));
    module.constant("COVAR_ROWS", (double)(cv::COVAR_ROWS));
    module.constant("COVAR_COLS", (double)(cv::COVAR_COLS));
    module.constant("REDUCE_SUM", (double)(cv::REDUCE_SUM));
    module.constant("REDUCE_AVG", (double)(cv::REDUCE_AVG));
    module.constant("REDUCE_MAX", (double)(cv::REDUCE_MAX));
    module.constant("REDUCE_MIN", (double)(cv::REDUCE_MIN));
    module.constant("REDUCE_SUM2", (double)(cv::REDUCE_SUM2));
    module.constant("ROTATE_90_CLOCKWISE", (double)(cv::ROTATE_90_CLOCKWISE));
    module.constant("ROTATE_180", (double)(cv::ROTATE_180));
    module.constant("ROTATE_90_COUNTERCLOCKWISE", (double)(cv::ROTATE_90_COUNTERCLOCKWISE));
    module.constant("PCA_DATA_AS_ROW", (double)(cv::PCA::DATA_AS_ROW));
    module.constant("PCA_DATA_AS_COL", (double)(cv::PCA::DATA_AS_COL));
    module.constant("PCA_USE_AVG", (double)(cv::PCA::USE_AVG));
    module.constant("SVD_MODIFY_A", (double)(cv::SVD::MODIFY_A));
    module.constant("SVD_NO_UV", (double)(cv::SVD::NO_UV));
    module.constant("SVD_FULL_UV", (double)(cv::SVD::FULL_UV));
    module.constant("RNG_UNIFORM", (double)(cv::RNG::UNIFORM));
    module.constant("RNG_NORMAL", (double)(cv::RNG::NORMAL));
    module.constant("KMEANS_RANDOM_CENTERS", (double)(cv::KMEANS_RANDOM_CENTERS));
    module.constant("KMEANS_PP_CENTERS", (double)(cv::KMEANS_PP_CENTERS));
    module.constant("KMEANS_USE_INITIAL_LABELS", (double)(cv::KMEANS_USE_INITIAL_LABELS));
    module.constant("DECOMP_LU", (double)(cv::DECOMP_LU));
    module.constant("DECOMP_SVD", (double)(cv::DECOMP_SVD));
    module.constant("DECOMP_EIG", (double)(cv::DECOMP_EIG));
    module.constant("DECOMP_CHOLESKY", (double)(cv::DECOMP_CHOLESKY));
    module.constant("DECOMP_QR", (double)(cv::DECOMP_QR));
    module.constant("DECOMP_NORMAL", (double)(cv::DECOMP_NORMAL));
    module.constant("NORM_INF", (double)(cv::NORM_INF));
    module.constant("NORM_L1", (double)(cv::NORM_L1));
    module.constant("NORM_L2", (double)(cv::NORM_L2));
    module.constant("NORM_L2SQR", (double)(cv::NORM_L2SQR));
    module.constant("NORM_HAMMING", (double)(cv::NORM_HAMMING));
    module.constant("NORM_HAMMING2", (double)(cv::NORM_HAMMING2));
    module.constant("NORM_TYPE_MASK", (double)(cv::NORM_TYPE_MASK));
    module.constant("NORM_RELATIVE", (double)(cv::NORM_RELATIVE));
    module.constant("NORM_MINMAX", (double)(cv::NORM_MINMAX));
    module.constant("CMP_EQ", (double)(cv::CMP_EQ));
    module.constant("CMP_GT", (double)(cv::CMP_GT));
    module.constant("CMP_GE", (double)(cv::CMP_GE));
    module.constant("CMP_LT", (double)(cv::CMP_LT));
    module.constant("CMP_LE", (double)(cv::CMP_LE));
    module.constant("CMP_NE", (double)(cv::CMP_NE));
    module.constant("GEMM_1_T", (double)(cv::GEMM_1_T));
    module.constant("GEMM_2_T", (double)(cv::GEMM_2_T));
    module.constant("GEMM_3_T", (double)(cv::GEMM_3_T));
    module.constant("DFT_INVERSE", (double)(cv::DFT_INVERSE));
    module.constant("DFT_SCALE", (double)(cv::DFT_SCALE));
    module.constant("DFT_ROWS", (double)(cv::DFT_ROWS));
    module.constant("DFT_COMPLEX_OUTPUT", (double)(cv::DFT_COMPLEX_OUTPUT));
    module.constant("DFT_REAL_OUTPUT", (double)(cv::DFT_REAL_OUTPUT));
    module.constant("DFT_COMPLEX_INPUT", (double)(cv::DFT_COMPLEX_INPUT));
    module.constant("DCT_INVERSE", (double)(cv::DCT_INVERSE));
    module.constant("DCT_ROWS", (double)(cv::DCT_ROWS));
    module.constant("BORDER_CONSTANT", (double)(cv::BORDER_CONSTANT));
    module.constant("BORDER_REPLICATE", (double)(cv::BORDER_REPLICATE));
    module.constant("BORDER_REFLECT", (double)(cv::BORDER_REFLECT));
    module.constant("BORDER_WRAP", (double)(cv::BORDER_WRAP));
    module.constant("BORDER_REFLECT_101", (double)(cv::BORDER_REFLECT_101));
    module.constant("BORDER_TRANSPARENT", (double)(cv::BORDER_TRANSPARENT));
    module.constant("BORDER_REFLECT101", (double)(cv::BORDER_REFLECT101));
    module.constant("BORDER_DEFAULT", (double)(cv::BORDER_DEFAULT));
    module.constant("BORDER_ISOLATED", (double)(cv::BORDER_ISOLATED));
    module.constant("FileStorage_READ", (double)(cv::FileStorage::READ));
    module.constant("FileStorage_WRITE", (double)(cv::FileStorage::WRITE));
    module.constant("FileStorage_APPEND", (double)(cv::FileStorage::APPEND));
    module.constant("FileStorage_MEMORY", (double)(cv::FileStorage::MEMORY));
    module.constant("FileStorage_FORMAT_MASK", (double)(cv::FileStorage::FORMAT_MASK));
    module.constant("FileStorage_FORMAT_AUTO", (double)(cv::FileStorage::FORMAT_AUTO));
    module.constant("FileStorage_FORMAT_XML", (double)(cv::FileStorage::FORMAT_XML));
    module.constant("FileStorage_FORMAT_YAML", (double)(cv::FileStorage::FORMAT_YAML));
    module.constant("FileStorage_FORMAT_JSON", (double)(cv::FileStorage::FORMAT_JSON));
    module.constant("FileStorage_BASE64", (double)(cv::FileStorage::BASE64));
    module.constant("FileStorage_WRITE_BASE64", (double)(cv::FileStorage::WRITE_BASE64));
    module.constant("FileStorage_UNDEFINED", (double)(cv::FileStorage::UNDEFINED));
    module.constant("FileStorage_VALUE_EXPECTED", (double)(cv::FileStorage::VALUE_EXPECTED));
    module.constant("FileStorage_NAME_EXPECTED", (double)(cv::FileStorage::NAME_EXPECTED));
    module.constant("FileStorage_INSIDE_MAP", (double)(cv::FileStorage::INSIDE_MAP));
    module.constant("FileNode_NONE", (double)(cv::FileNode::NONE));
    module.constant("FileNode_INT", (double)(cv::FileNode::INT));
    module.constant("FileNode_REAL", (double)(cv::FileNode::REAL));
    module.constant("FileNode_FLOAT", (double)(cv::FileNode::FLOAT));
    module.constant("FileNode_STR", (double)(cv::FileNode::STR));
    module.constant("FileNode_STRING", (double)(cv::FileNode::STRING));
    module.constant("FileNode_SEQ", (double)(cv::FileNode::SEQ));
    module.constant("FileNode_MAP", (double)(cv::FileNode::MAP));
    module.constant("FileNode_TYPE_MASK", (double)(cv::FileNode::TYPE_MASK));
    module.constant("FileNode_FLOW", (double)(cv::FileNode::FLOW));
    module.constant("FileNode_UNIFORM", (double)(cv::FileNode::UNIFORM));
    module.constant("FileNode_EMPTY", (double)(cv::FileNode::EMPTY));
    module.constant("FileNode_NAMED", (double)(cv::FileNode::NAMED));
    module.constant("TermCriteria_COUNT", (double)(cv::TermCriteria::COUNT));
    module.constant("TermCriteria_MAX_ITER", (double)(cv::TermCriteria::MAX_ITER));
    module.constant("TermCriteria_EPS", (double)(cv::TermCriteria::EPS));
    module.constant("ALGO_HINT_DEFAULT", (double)(cv::ALGO_HINT_DEFAULT));
    module.constant("ALGO_HINT_ACCURATE", (double)(cv::ALGO_HINT_ACCURATE));
    module.constant("ALGO_HINT_APPROX", (double)(cv::ALGO_HINT_APPROX));
    module.constant("FILTER_SCHARR", (double)(cv::FILTER_SCHARR));
    module.constant("MORPH_ERODE", (double)(cv::MORPH_ERODE));
    module.constant("MORPH_DILATE", (double)(cv::MORPH_DILATE));
    module.constant("MORPH_OPEN", (double)(cv::MORPH_OPEN));
    module.constant("MORPH_CLOSE", (double)(cv::MORPH_CLOSE));
    module.constant("MORPH_GRADIENT", (double)(cv::MORPH_GRADIENT));
    module.constant("MORPH_TOPHAT", (double)(cv::MORPH_TOPHAT));
    module.constant("MORPH_BLACKHAT", (double)(cv::MORPH_BLACKHAT));
    module.constant("MORPH_HITMISS", (double)(cv::MORPH_HITMISS));
    module.constant("MORPH_RECT", (double)(cv::MORPH_RECT));
    module.constant("MORPH_CROSS", (double)(cv::MORPH_CROSS));
    module.constant("MORPH_ELLIPSE", (double)(cv::MORPH_ELLIPSE));
    module.constant("MORPH_DIAMOND", (double)(cv::MORPH_DIAMOND));
    module.constant("INTER_NEAREST", (double)(cv::INTER_NEAREST));
    module.constant("INTER_LINEAR", (double)(cv::INTER_LINEAR));
    module.constant("INTER_CUBIC", (double)(cv::INTER_CUBIC));
    module.constant("INTER_AREA", (double)(cv::INTER_AREA));
    module.constant("INTER_LANCZOS4", (double)(cv::INTER_LANCZOS4));
    module.constant("INTER_LINEAR_EXACT", (double)(cv::INTER_LINEAR_EXACT));
    module.constant("INTER_NEAREST_EXACT", (double)(cv::INTER_NEAREST_EXACT));
    module.constant("INTER_MAX", (double)(cv::INTER_MAX));
    module.constant("WARP_FILL_OUTLIERS", (double)(cv::WARP_FILL_OUTLIERS));
    module.constant("WARP_INVERSE_MAP", (double)(cv::WARP_INVERSE_MAP));
    module.constant("WARP_RELATIVE_MAP", (double)(cv::WARP_RELATIVE_MAP));
    module.constant("WARP_POLAR_LINEAR", (double)(cv::WARP_POLAR_LINEAR));
    module.constant("WARP_POLAR_LOG", (double)(cv::WARP_POLAR_LOG));
    module.constant("INTER_BITS", (double)(cv::INTER_BITS));
    module.constant("INTER_BITS2", (double)(cv::INTER_BITS2));
    module.constant("INTER_TAB_SIZE", (double)(cv::INTER_TAB_SIZE));
    module.constant("INTER_TAB_SIZE2", (double)(cv::INTER_TAB_SIZE2));
    module.constant("DIST_USER", (double)(cv::DIST_USER));
    module.constant("DIST_L1", (double)(cv::DIST_L1));
    module.constant("DIST_L2", (double)(cv::DIST_L2));
    module.constant("DIST_C", (double)(cv::DIST_C));
    module.constant("DIST_L12", (double)(cv::DIST_L12));
    module.constant("DIST_FAIR", (double)(cv::DIST_FAIR));
    module.constant("DIST_WELSCH", (double)(cv::DIST_WELSCH));
    module.constant("DIST_HUBER", (double)(cv::DIST_HUBER));
    module.constant("DIST_MASK_3", (double)(cv::DIST_MASK_3));
    module.constant("DIST_MASK_5", (double)(cv::DIST_MASK_5));
    module.constant("DIST_MASK_PRECISE", (double)(cv::DIST_MASK_PRECISE));
    module.constant("THRESH_BINARY", (double)(cv::THRESH_BINARY));
    module.constant("THRESH_BINARY_INV", (double)(cv::THRESH_BINARY_INV));
    module.constant("THRESH_TRUNC", (double)(cv::THRESH_TRUNC));
    module.constant("THRESH_TOZERO", (double)(cv::THRESH_TOZERO));
    module.constant("THRESH_TOZERO_INV", (double)(cv::THRESH_TOZERO_INV));
    module.constant("THRESH_MASK", (double)(cv::THRESH_MASK));
    module.constant("THRESH_OTSU", (double)(cv::THRESH_OTSU));
    module.constant("THRESH_TRIANGLE", (double)(cv::THRESH_TRIANGLE));
    module.constant("THRESH_DRYRUN", (double)(cv::THRESH_DRYRUN));
    module.constant("ADAPTIVE_THRESH_MEAN_C", (double)(cv::ADAPTIVE_THRESH_MEAN_C));
    module.constant("ADAPTIVE_THRESH_GAUSSIAN_C", (double)(cv::ADAPTIVE_THRESH_GAUSSIAN_C));
    module.constant("GC_BGD", (double)(cv::GC_BGD));
    module.constant("GC_FGD", (double)(cv::GC_FGD));
    module.constant("GC_PR_BGD", (double)(cv::GC_PR_BGD));
    module.constant("GC_PR_FGD", (double)(cv::GC_PR_FGD));
    module.constant("GC_INIT_WITH_RECT", (double)(cv::GC_INIT_WITH_RECT));
    module.constant("GC_INIT_WITH_MASK", (double)(cv::GC_INIT_WITH_MASK));
    module.constant("GC_EVAL", (double)(cv::GC_EVAL));
    module.constant("GC_EVAL_FREEZE_MODEL", (double)(cv::GC_EVAL_FREEZE_MODEL));
    module.constant("DIST_LABEL_CCOMP", (double)(cv::DIST_LABEL_CCOMP));
    module.constant("DIST_LABEL_PIXEL", (double)(cv::DIST_LABEL_PIXEL));
    module.constant("FLOODFILL_FIXED_RANGE", (double)(cv::FLOODFILL_FIXED_RANGE));
    module.constant("FLOODFILL_MASK_ONLY", (double)(cv::FLOODFILL_MASK_ONLY));
    module.constant("CC_STAT_LEFT", (double)(cv::CC_STAT_LEFT));
    module.constant("CC_STAT_TOP", (double)(cv::CC_STAT_TOP));
    module.constant("CC_STAT_WIDTH", (double)(cv::CC_STAT_WIDTH));
    module.constant("CC_STAT_HEIGHT", (double)(cv::CC_STAT_HEIGHT));
    module.constant("CC_STAT_AREA", (double)(cv::CC_STAT_AREA));
    module.constant("CC_STAT_MAX", (double)(cv::CC_STAT_MAX));
    module.constant("CCL_DEFAULT", (double)(cv::CCL_DEFAULT));
    module.constant("CCL_WU", (double)(cv::CCL_WU));
    module.constant("CCL_GRANA", (double)(cv::CCL_GRANA));
    module.constant("CCL_BOLELLI", (double)(cv::CCL_BOLELLI));
    module.constant("CCL_SAUF", (double)(cv::CCL_SAUF));
    module.constant("CCL_BBDT", (double)(cv::CCL_BBDT));
    module.constant("CCL_SPAGHETTI", (double)(cv::CCL_SPAGHETTI));
    module.constant("RETR_EXTERNAL", (double)(cv::RETR_EXTERNAL));
    module.constant("RETR_LIST", (double)(cv::RETR_LIST));
    module.constant("RETR_CCOMP", (double)(cv::RETR_CCOMP));
    module.constant("RETR_TREE", (double)(cv::RETR_TREE));
    module.constant("RETR_FLOODFILL", (double)(cv::RETR_FLOODFILL));
    module.constant("CHAIN_APPROX_NONE", (double)(cv::CHAIN_APPROX_NONE));
    module.constant("CHAIN_APPROX_SIMPLE", (double)(cv::CHAIN_APPROX_SIMPLE));
    module.constant("CHAIN_APPROX_TC89_L1", (double)(cv::CHAIN_APPROX_TC89_L1));
    module.constant("CHAIN_APPROX_TC89_KCOS", (double)(cv::CHAIN_APPROX_TC89_KCOS));
    module.constant("CONTOURS_MATCH_I1", (double)(cv::CONTOURS_MATCH_I1));
    module.constant("CONTOURS_MATCH_I2", (double)(cv::CONTOURS_MATCH_I2));
    module.constant("CONTOURS_MATCH_I3", (double)(cv::CONTOURS_MATCH_I3));
    module.constant("HOUGH_STANDARD", (double)(cv::HOUGH_STANDARD));
    module.constant("HOUGH_PROBABILISTIC", (double)(cv::HOUGH_PROBABILISTIC));
    module.constant("HOUGH_MULTI_SCALE", (double)(cv::HOUGH_MULTI_SCALE));
    module.constant("HOUGH_GRADIENT", (double)(cv::HOUGH_GRADIENT));
    module.constant("HOUGH_GRADIENT_ALT", (double)(cv::HOUGH_GRADIENT_ALT));
    module.constant("LSD_REFINE_NONE", (double)(cv::LSD_REFINE_NONE));
    module.constant("LSD_REFINE_STD", (double)(cv::LSD_REFINE_STD));
    module.constant("LSD_REFINE_ADV", (double)(cv::LSD_REFINE_ADV));
    module.constant("HISTCMP_CORREL", (double)(cv::HISTCMP_CORREL));
    module.constant("HISTCMP_CHISQR", (double)(cv::HISTCMP_CHISQR));
    module.constant("HISTCMP_INTERSECT", (double)(cv::HISTCMP_INTERSECT));
    module.constant("HISTCMP_BHATTACHARYYA", (double)(cv::HISTCMP_BHATTACHARYYA));
    module.constant("HISTCMP_HELLINGER", (double)(cv::HISTCMP_HELLINGER));
    module.constant("HISTCMP_CHISQR_ALT", (double)(cv::HISTCMP_CHISQR_ALT));
    module.constant("HISTCMP_KL_DIV", (double)(cv::HISTCMP_KL_DIV));
    module.constant("COLOR_BGR2BGRA", (double)(cv::COLOR_BGR2BGRA));
    module.constant("COLOR_RGB2RGBA", (double)(cv::COLOR_RGB2RGBA));
    module.constant("COLOR_BGRA2BGR", (double)(cv::COLOR_BGRA2BGR));
    module.constant("COLOR_RGBA2RGB", (double)(cv::COLOR_RGBA2RGB));
    module.constant("COLOR_BGR2RGBA", (double)(cv::COLOR_BGR2RGBA));
    module.constant("COLOR_RGB2BGRA", (double)(cv::COLOR_RGB2BGRA));
    module.constant("COLOR_RGBA2BGR", (double)(cv::COLOR_RGBA2BGR));
    module.constant("COLOR_BGRA2RGB", (double)(cv::COLOR_BGRA2RGB));
    module.constant("COLOR_BGR2RGB", (double)(cv::COLOR_BGR2RGB));
    module.constant("COLOR_RGB2BGR", (double)(cv::COLOR_RGB2BGR));
    module.constant("COLOR_BGRA2RGBA", (double)(cv::COLOR_BGRA2RGBA));
    module.constant("COLOR_RGBA2BGRA", (double)(cv::COLOR_RGBA2BGRA));
    module.constant("COLOR_BGR2GRAY", (double)(cv::COLOR_BGR2GRAY));
    module.constant("COLOR_RGB2GRAY", (double)(cv::COLOR_RGB2GRAY));
    module.constant("COLOR_GRAY2BGR", (double)(cv::COLOR_GRAY2BGR));
    module.constant("COLOR_GRAY2RGB", (double)(cv::COLOR_GRAY2RGB));
    module.constant("COLOR_GRAY2BGRA", (double)(cv::COLOR_GRAY2BGRA));
    module.constant("COLOR_GRAY2RGBA", (double)(cv::COLOR_GRAY2RGBA));
    module.constant("COLOR_BGRA2GRAY", (double)(cv::COLOR_BGRA2GRAY));
    module.constant("COLOR_RGBA2GRAY", (double)(cv::COLOR_RGBA2GRAY));
    module.constant("COLOR_BGR2BGR565", (double)(cv::COLOR_BGR2BGR565));
    module.constant("COLOR_RGB2BGR565", (double)(cv::COLOR_RGB2BGR565));
    module.constant("COLOR_BGR5652BGR", (double)(cv::COLOR_BGR5652BGR));
    module.constant("COLOR_BGR5652RGB", (double)(cv::COLOR_BGR5652RGB));
    module.constant("COLOR_BGRA2BGR565", (double)(cv::COLOR_BGRA2BGR565));
    module.constant("COLOR_RGBA2BGR565", (double)(cv::COLOR_RGBA2BGR565));
    module.constant("COLOR_BGR5652BGRA", (double)(cv::COLOR_BGR5652BGRA));
    module.constant("COLOR_BGR5652RGBA", (double)(cv::COLOR_BGR5652RGBA));
    module.constant("COLOR_GRAY2BGR565", (double)(cv::COLOR_GRAY2BGR565));
    module.constant("COLOR_BGR5652GRAY", (double)(cv::COLOR_BGR5652GRAY));
    module.constant("COLOR_BGR2BGR555", (double)(cv::COLOR_BGR2BGR555));
    module.constant("COLOR_RGB2BGR555", (double)(cv::COLOR_RGB2BGR555));
    module.constant("COLOR_BGR5552BGR", (double)(cv::COLOR_BGR5552BGR));
    module.constant("COLOR_BGR5552RGB", (double)(cv::COLOR_BGR5552RGB));
    module.constant("COLOR_BGRA2BGR555", (double)(cv::COLOR_BGRA2BGR555));
    module.constant("COLOR_RGBA2BGR555", (double)(cv::COLOR_RGBA2BGR555));
    module.constant("COLOR_BGR5552BGRA", (double)(cv::COLOR_BGR5552BGRA));
    module.constant("COLOR_BGR5552RGBA", (double)(cv::COLOR_BGR5552RGBA));
    module.constant("COLOR_GRAY2BGR555", (double)(cv::COLOR_GRAY2BGR555));
    module.constant("COLOR_BGR5552GRAY", (double)(cv::COLOR_BGR5552GRAY));
    module.constant("COLOR_BGR2XYZ", (double)(cv::COLOR_BGR2XYZ));
    module.constant("COLOR_RGB2XYZ", (double)(cv::COLOR_RGB2XYZ));
    module.constant("COLOR_XYZ2BGR", (double)(cv::COLOR_XYZ2BGR));
    module.constant("COLOR_XYZ2RGB", (double)(cv::COLOR_XYZ2RGB));
    module.constant("COLOR_BGR2YCrCb", (double)(cv::COLOR_BGR2YCrCb));
    module.constant("COLOR_RGB2YCrCb", (double)(cv::COLOR_RGB2YCrCb));
    module.constant("COLOR_YCrCb2BGR", (double)(cv::COLOR_YCrCb2BGR));
    module.constant("COLOR_YCrCb2RGB", (double)(cv::COLOR_YCrCb2RGB));
    module.constant("COLOR_BGR2HSV", (double)(cv::COLOR_BGR2HSV));
    module.constant("COLOR_RGB2HSV", (double)(cv::COLOR_RGB2HSV));
    module.constant("COLOR_BGR2Lab", (double)(cv::COLOR_BGR2Lab));
    module.constant("COLOR_RGB2Lab", (double)(cv::COLOR_RGB2Lab));
    module.constant("COLOR_BGR2Luv", (double)(cv::COLOR_BGR2Luv));
    module.constant("COLOR_RGB2Luv", (double)(cv::COLOR_RGB2Luv));
    module.constant("COLOR_BGR2HLS", (double)(cv::COLOR_BGR2HLS));
    module.constant("COLOR_RGB2HLS", (double)(cv::COLOR_RGB2HLS));
    module.constant("COLOR_HSV2BGR", (double)(cv::COLOR_HSV2BGR));
    module.constant("COLOR_HSV2RGB", (double)(cv::COLOR_HSV2RGB));
    module.constant("COLOR_Lab2BGR", (double)(cv::COLOR_Lab2BGR));
    module.constant("COLOR_Lab2RGB", (double)(cv::COLOR_Lab2RGB));
    module.constant("COLOR_Luv2BGR", (double)(cv::COLOR_Luv2BGR));
    module.constant("COLOR_Luv2RGB", (double)(cv::COLOR_Luv2RGB));
    module.constant("COLOR_HLS2BGR", (double)(cv::COLOR_HLS2BGR));
    module.constant("COLOR_HLS2RGB", (double)(cv::COLOR_HLS2RGB));
    module.constant("COLOR_BGR2HSV_FULL", (double)(cv::COLOR_BGR2HSV_FULL));
    module.constant("COLOR_RGB2HSV_FULL", (double)(cv::COLOR_RGB2HSV_FULL));
    module.constant("COLOR_BGR2HLS_FULL", (double)(cv::COLOR_BGR2HLS_FULL));
    module.constant("COLOR_RGB2HLS_FULL", (double)(cv::COLOR_RGB2HLS_FULL));
    module.constant("COLOR_HSV2BGR_FULL", (double)(cv::COLOR_HSV2BGR_FULL));
    module.constant("COLOR_HSV2RGB_FULL", (double)(cv::COLOR_HSV2RGB_FULL));
    module.constant("COLOR_HLS2BGR_FULL", (double)(cv::COLOR_HLS2BGR_FULL));
    module.constant("COLOR_HLS2RGB_FULL", (double)(cv::COLOR_HLS2RGB_FULL));
    module.constant("COLOR_LBGR2Lab", (double)(cv::COLOR_LBGR2Lab));
    module.constant("COLOR_LRGB2Lab", (double)(cv::COLOR_LRGB2Lab));
    module.constant("COLOR_LBGR2Luv", (double)(cv::COLOR_LBGR2Luv));
    module.constant("COLOR_LRGB2Luv", (double)(cv::COLOR_LRGB2Luv));
    module.constant("COLOR_Lab2LBGR", (double)(cv::COLOR_Lab2LBGR));
    module.constant("COLOR_Lab2LRGB", (double)(cv::COLOR_Lab2LRGB));
    module.constant("COLOR_Luv2LBGR", (double)(cv::COLOR_Luv2LBGR));
    module.constant("COLOR_Luv2LRGB", (double)(cv::COLOR_Luv2LRGB));
    module.constant("COLOR_BGR2YUV", (double)(cv::COLOR_BGR2YUV));
    module.constant("COLOR_RGB2YUV", (double)(cv::COLOR_RGB2YUV));
    module.constant("COLOR_YUV2BGR", (double)(cv::COLOR_YUV2BGR));
    module.constant("COLOR_YUV2RGB", (double)(cv::COLOR_YUV2RGB));
    module.constant("COLOR_YUV2RGB_NV12", (double)(cv::COLOR_YUV2RGB_NV12));
    module.constant("COLOR_YUV2BGR_NV12", (double)(cv::COLOR_YUV2BGR_NV12));
    module.constant("COLOR_YUV2RGB_NV21", (double)(cv::COLOR_YUV2RGB_NV21));
    module.constant("COLOR_YUV2BGR_NV21", (double)(cv::COLOR_YUV2BGR_NV21));
    module.constant("COLOR_YUV420sp2RGB", (double)(cv::COLOR_YUV420sp2RGB));
    module.constant("COLOR_YUV420sp2BGR", (double)(cv::COLOR_YUV420sp2BGR));
    module.constant("COLOR_YUV2RGBA_NV12", (double)(cv::COLOR_YUV2RGBA_NV12));
    module.constant("COLOR_YUV2BGRA_NV12", (double)(cv::COLOR_YUV2BGRA_NV12));
    module.constant("COLOR_YUV2RGBA_NV21", (double)(cv::COLOR_YUV2RGBA_NV21));
    module.constant("COLOR_YUV2BGRA_NV21", (double)(cv::COLOR_YUV2BGRA_NV21));
    module.constant("COLOR_YUV420sp2RGBA", (double)(cv::COLOR_YUV420sp2RGBA));
    module.constant("COLOR_YUV420sp2BGRA", (double)(cv::COLOR_YUV420sp2BGRA));
    module.constant("COLOR_YUV2RGB_YV12", (double)(cv::COLOR_YUV2RGB_YV12));
    module.constant("COLOR_YUV2BGR_YV12", (double)(cv::COLOR_YUV2BGR_YV12));
    module.constant("COLOR_YUV2RGB_IYUV", (double)(cv::COLOR_YUV2RGB_IYUV));
    module.constant("COLOR_YUV2BGR_IYUV", (double)(cv::COLOR_YUV2BGR_IYUV));
    module.constant("COLOR_YUV2RGB_I420", (double)(cv::COLOR_YUV2RGB_I420));
    module.constant("COLOR_YUV2BGR_I420", (double)(cv::COLOR_YUV2BGR_I420));
    module.constant("COLOR_YUV420p2RGB", (double)(cv::COLOR_YUV420p2RGB));
    module.constant("COLOR_YUV420p2BGR", (double)(cv::COLOR_YUV420p2BGR));
    module.constant("COLOR_YUV2RGBA_YV12", (double)(cv::COLOR_YUV2RGBA_YV12));
    module.constant("COLOR_YUV2BGRA_YV12", (double)(cv::COLOR_YUV2BGRA_YV12));
    module.constant("COLOR_YUV2RGBA_IYUV", (double)(cv::COLOR_YUV2RGBA_IYUV));
    module.constant("COLOR_YUV2BGRA_IYUV", (double)(cv::COLOR_YUV2BGRA_IYUV));
    module.constant("COLOR_YUV2RGBA_I420", (double)(cv::COLOR_YUV2RGBA_I420));
    module.constant("COLOR_YUV2BGRA_I420", (double)(cv::COLOR_YUV2BGRA_I420));
    module.constant("COLOR_YUV420p2RGBA", (double)(cv::COLOR_YUV420p2RGBA));
    module.constant("COLOR_YUV420p2BGRA", (double)(cv::COLOR_YUV420p2BGRA));
    module.constant("COLOR_YUV2GRAY_420", (double)(cv::COLOR_YUV2GRAY_420));
    module.constant("COLOR_YUV2GRAY_NV21", (double)(cv::COLOR_YUV2GRAY_NV21));
    module.constant("COLOR_YUV2GRAY_NV12", (double)(cv::COLOR_YUV2GRAY_NV12));
    module.constant("COLOR_YUV2GRAY_YV12", (double)(cv::COLOR_YUV2GRAY_YV12));
    module.constant("COLOR_YUV2GRAY_IYUV", (double)(cv::COLOR_YUV2GRAY_IYUV));
    module.constant("COLOR_YUV2GRAY_I420", (double)(cv::COLOR_YUV2GRAY_I420));
    module.constant("COLOR_YUV420sp2GRAY", (double)(cv::COLOR_YUV420sp2GRAY));
    module.constant("COLOR_YUV420p2GRAY", (double)(cv::COLOR_YUV420p2GRAY));
    module.constant("COLOR_YUV2RGB_UYVY", (double)(cv::COLOR_YUV2RGB_UYVY));
    module.constant("COLOR_YUV2BGR_UYVY", (double)(cv::COLOR_YUV2BGR_UYVY));
    module.constant("COLOR_YUV2RGB_Y422", (double)(cv::COLOR_YUV2RGB_Y422));
    module.constant("COLOR_YUV2BGR_Y422", (double)(cv::COLOR_YUV2BGR_Y422));
    module.constant("COLOR_YUV2RGB_UYNV", (double)(cv::COLOR_YUV2RGB_UYNV));
    module.constant("COLOR_YUV2BGR_UYNV", (double)(cv::COLOR_YUV2BGR_UYNV));
    module.constant("COLOR_YUV2RGBA_UYVY", (double)(cv::COLOR_YUV2RGBA_UYVY));
    module.constant("COLOR_YUV2BGRA_UYVY", (double)(cv::COLOR_YUV2BGRA_UYVY));
    module.constant("COLOR_YUV2RGBA_Y422", (double)(cv::COLOR_YUV2RGBA_Y422));
    module.constant("COLOR_YUV2BGRA_Y422", (double)(cv::COLOR_YUV2BGRA_Y422));
    module.constant("COLOR_YUV2RGBA_UYNV", (double)(cv::COLOR_YUV2RGBA_UYNV));
    module.constant("COLOR_YUV2BGRA_UYNV", (double)(cv::COLOR_YUV2BGRA_UYNV));
    module.constant("COLOR_YUV2RGB_YUY2", (double)(cv::COLOR_YUV2RGB_YUY2));
    module.constant("COLOR_YUV2BGR_YUY2", (double)(cv::COLOR_YUV2BGR_YUY2));
    module.constant("COLOR_YUV2RGB_YVYU", (double)(cv::COLOR_YUV2RGB_YVYU));
    module.constant("COLOR_YUV2BGR_YVYU", (double)(cv::COLOR_YUV2BGR_YVYU));
    module.constant("COLOR_YUV2RGB_YUYV", (double)(cv::COLOR_YUV2RGB_YUYV));
    module.constant("COLOR_YUV2BGR_YUYV", (double)(cv::COLOR_YUV2BGR_YUYV));
    module.constant("COLOR_YUV2RGB_YUNV", (double)(cv::COLOR_YUV2RGB_YUNV));
    module.constant("COLOR_YUV2BGR_YUNV", (double)(cv::COLOR_YUV2BGR_YUNV));
    module.constant("COLOR_YUV2RGBA_YUY2", (double)(cv::COLOR_YUV2RGBA_YUY2));
    module.constant("COLOR_YUV2BGRA_YUY2", (double)(cv::COLOR_YUV2BGRA_YUY2));
    module.constant("COLOR_YUV2RGBA_YVYU", (double)(cv::COLOR_YUV2RGBA_YVYU));
    module.constant("COLOR_YUV2BGRA_YVYU", (double)(cv::COLOR_YUV2BGRA_YVYU));
    module.constant("COLOR_YUV2RGBA_YUYV", (double)(cv::COLOR_YUV2RGBA_YUYV));
    module.constant("COLOR_YUV2BGRA_YUYV", (double)(cv::COLOR_YUV2BGRA_YUYV));
    module.constant("COLOR_YUV2RGBA_YUNV", (double)(cv::COLOR_YUV2RGBA_YUNV));
    module.constant("COLOR_YUV2BGRA_YUNV", (double)(cv::COLOR_YUV2BGRA_YUNV));
    module.constant("COLOR_YUV2GRAY_UYVY", (double)(cv::COLOR_YUV2GRAY_UYVY));
    module.constant("COLOR_YUV2GRAY_YUY2", (double)(cv::COLOR_YUV2GRAY_YUY2));
    module.constant("COLOR_YUV2GRAY_Y422", (double)(cv::COLOR_YUV2GRAY_Y422));
    module.constant("COLOR_YUV2GRAY_UYNV", (double)(cv::COLOR_YUV2GRAY_UYNV));
    module.constant("COLOR_YUV2GRAY_YVYU", (double)(cv::COLOR_YUV2GRAY_YVYU));
    module.constant("COLOR_YUV2GRAY_YUYV", (double)(cv::COLOR_YUV2GRAY_YUYV));
    module.constant("COLOR_YUV2GRAY_YUNV", (double)(cv::COLOR_YUV2GRAY_YUNV));
    module.constant("COLOR_RGBA2mRGBA", (double)(cv::COLOR_RGBA2mRGBA));
    module.constant("COLOR_mRGBA2RGBA", (double)(cv::COLOR_mRGBA2RGBA));
    module.constant("COLOR_RGB2YUV_I420", (double)(cv::COLOR_RGB2YUV_I420));
    module.constant("COLOR_BGR2YUV_I420", (double)(cv::COLOR_BGR2YUV_I420));
    module.constant("COLOR_RGB2YUV_IYUV", (double)(cv::COLOR_RGB2YUV_IYUV));
    module.constant("COLOR_BGR2YUV_IYUV", (double)(cv::COLOR_BGR2YUV_IYUV));
    module.constant("COLOR_RGBA2YUV_I420", (double)(cv::COLOR_RGBA2YUV_I420));
    module.constant("COLOR_BGRA2YUV_I420", (double)(cv::COLOR_BGRA2YUV_I420));
    module.constant("COLOR_RGBA2YUV_IYUV", (double)(cv::COLOR_RGBA2YUV_IYUV));
    module.constant("COLOR_BGRA2YUV_IYUV", (double)(cv::COLOR_BGRA2YUV_IYUV));
    module.constant("COLOR_RGB2YUV_YV12", (double)(cv::COLOR_RGB2YUV_YV12));
    module.constant("COLOR_BGR2YUV_YV12", (double)(cv::COLOR_BGR2YUV_YV12));
    module.constant("COLOR_RGBA2YUV_YV12", (double)(cv::COLOR_RGBA2YUV_YV12));
    module.constant("COLOR_BGRA2YUV_YV12", (double)(cv::COLOR_BGRA2YUV_YV12));
    module.constant("COLOR_BayerBG2BGR", (double)(cv::COLOR_BayerBG2BGR));
    module.constant("COLOR_BayerGB2BGR", (double)(cv::COLOR_BayerGB2BGR));
    module.constant("COLOR_BayerRG2BGR", (double)(cv::COLOR_BayerRG2BGR));
    module.constant("COLOR_BayerGR2BGR", (double)(cv::COLOR_BayerGR2BGR));
    module.constant("COLOR_BayerRGGB2BGR", (double)(cv::COLOR_BayerRGGB2BGR));
    module.constant("COLOR_BayerGRBG2BGR", (double)(cv::COLOR_BayerGRBG2BGR));
    module.constant("COLOR_BayerBGGR2BGR", (double)(cv::COLOR_BayerBGGR2BGR));
    module.constant("COLOR_BayerGBRG2BGR", (double)(cv::COLOR_BayerGBRG2BGR));
    module.constant("COLOR_BayerRGGB2RGB", (double)(cv::COLOR_BayerRGGB2RGB));
    module.constant("COLOR_BayerGRBG2RGB", (double)(cv::COLOR_BayerGRBG2RGB));
    module.constant("COLOR_BayerBGGR2RGB", (double)(cv::COLOR_BayerBGGR2RGB));
    module.constant("COLOR_BayerGBRG2RGB", (double)(cv::COLOR_BayerGBRG2RGB));
    module.constant("COLOR_BayerBG2RGB", (double)(cv::COLOR_BayerBG2RGB));
    module.constant("COLOR_BayerGB2RGB", (double)(cv::COLOR_BayerGB2RGB));
    module.constant("COLOR_BayerRG2RGB", (double)(cv::COLOR_BayerRG2RGB));
    module.constant("COLOR_BayerGR2RGB", (double)(cv::COLOR_BayerGR2RGB));
    module.constant("COLOR_BayerBG2GRAY", (double)(cv::COLOR_BayerBG2GRAY));
    module.constant("COLOR_BayerGB2GRAY", (double)(cv::COLOR_BayerGB2GRAY));
    module.constant("COLOR_BayerRG2GRAY", (double)(cv::COLOR_BayerRG2GRAY));
    module.constant("COLOR_BayerGR2GRAY", (double)(cv::COLOR_BayerGR2GRAY));
    module.constant("COLOR_BayerRGGB2GRAY", (double)(cv::COLOR_BayerRGGB2GRAY));
    module.constant("COLOR_BayerGRBG2GRAY", (double)(cv::COLOR_BayerGRBG2GRAY));
    module.constant("COLOR_BayerBGGR2GRAY", (double)(cv::COLOR_BayerBGGR2GRAY));
    module.constant("COLOR_BayerGBRG2GRAY", (double)(cv::COLOR_BayerGBRG2GRAY));
    module.constant("COLOR_BayerBG2BGR_VNG", (double)(cv::COLOR_BayerBG2BGR_VNG));
    module.constant("COLOR_BayerGB2BGR_VNG", (double)(cv::COLOR_BayerGB2BGR_VNG));
    module.constant("COLOR_BayerRG2BGR_VNG", (double)(cv::COLOR_BayerRG2BGR_VNG));
    module.constant("COLOR_BayerGR2BGR_VNG", (double)(cv::COLOR_BayerGR2BGR_VNG));
    module.constant("COLOR_BayerRGGB2BGR_VNG", (double)(cv::COLOR_BayerRGGB2BGR_VNG));
    module.constant("COLOR_BayerGRBG2BGR_VNG", (double)(cv::COLOR_BayerGRBG2BGR_VNG));
    module.constant("COLOR_BayerBGGR2BGR_VNG", (double)(cv::COLOR_BayerBGGR2BGR_VNG));
    module.constant("COLOR_BayerGBRG2BGR_VNG", (double)(cv::COLOR_BayerGBRG2BGR_VNG));
    module.constant("COLOR_BayerRGGB2RGB_VNG", (double)(cv::COLOR_BayerRGGB2RGB_VNG));
    module.constant("COLOR_BayerGRBG2RGB_VNG", (double)(cv::COLOR_BayerGRBG2RGB_VNG));
    module.constant("COLOR_BayerBGGR2RGB_VNG", (double)(cv::COLOR_BayerBGGR2RGB_VNG));
    module.constant("COLOR_BayerGBRG2RGB_VNG", (double)(cv::COLOR_BayerGBRG2RGB_VNG));
    module.constant("COLOR_BayerBG2RGB_VNG", (double)(cv::COLOR_BayerBG2RGB_VNG));
    module.constant("COLOR_BayerGB2RGB_VNG", (double)(cv::COLOR_BayerGB2RGB_VNG));
    module.constant("COLOR_BayerRG2RGB_VNG", (double)(cv::COLOR_BayerRG2RGB_VNG));
    module.constant("COLOR_BayerGR2RGB_VNG", (double)(cv::COLOR_BayerGR2RGB_VNG));
    module.constant("COLOR_BayerBG2BGR_EA", (double)(cv::COLOR_BayerBG2BGR_EA));
    module.constant("COLOR_BayerGB2BGR_EA", (double)(cv::COLOR_BayerGB2BGR_EA));
    module.constant("COLOR_BayerRG2BGR_EA", (double)(cv::COLOR_BayerRG2BGR_EA));
    module.constant("COLOR_BayerGR2BGR_EA", (double)(cv::COLOR_BayerGR2BGR_EA));
    module.constant("COLOR_BayerRGGB2BGR_EA", (double)(cv::COLOR_BayerRGGB2BGR_EA));
    module.constant("COLOR_BayerGRBG2BGR_EA", (double)(cv::COLOR_BayerGRBG2BGR_EA));
    module.constant("COLOR_BayerBGGR2BGR_EA", (double)(cv::COLOR_BayerBGGR2BGR_EA));
    module.constant("COLOR_BayerGBRG2BGR_EA", (double)(cv::COLOR_BayerGBRG2BGR_EA));
    module.constant("COLOR_BayerRGGB2RGB_EA", (double)(cv::COLOR_BayerRGGB2RGB_EA));
    module.constant("COLOR_BayerGRBG2RGB_EA", (double)(cv::COLOR_BayerGRBG2RGB_EA));
    module.constant("COLOR_BayerBGGR2RGB_EA", (double)(cv::COLOR_BayerBGGR2RGB_EA));
    module.constant("COLOR_BayerGBRG2RGB_EA", (double)(cv::COLOR_BayerGBRG2RGB_EA));
    module.constant("COLOR_BayerBG2RGB_EA", (double)(cv::COLOR_BayerBG2RGB_EA));
    module.constant("COLOR_BayerGB2RGB_EA", (double)(cv::COLOR_BayerGB2RGB_EA));
    module.constant("COLOR_BayerRG2RGB_EA", (double)(cv::COLOR_BayerRG2RGB_EA));
    module.constant("COLOR_BayerGR2RGB_EA", (double)(cv::COLOR_BayerGR2RGB_EA));
    module.constant("COLOR_BayerBG2BGRA", (double)(cv::COLOR_BayerBG2BGRA));
    module.constant("COLOR_BayerGB2BGRA", (double)(cv::COLOR_BayerGB2BGRA));
    module.constant("COLOR_BayerRG2BGRA", (double)(cv::COLOR_BayerRG2BGRA));
    module.constant("COLOR_BayerGR2BGRA", (double)(cv::COLOR_BayerGR2BGRA));
    module.constant("COLOR_BayerRGGB2BGRA", (double)(cv::COLOR_BayerRGGB2BGRA));
    module.constant("COLOR_BayerGRBG2BGRA", (double)(cv::COLOR_BayerGRBG2BGRA));
    module.constant("COLOR_BayerBGGR2BGRA", (double)(cv::COLOR_BayerBGGR2BGRA));
    module.constant("COLOR_BayerGBRG2BGRA", (double)(cv::COLOR_BayerGBRG2BGRA));
    module.constant("COLOR_BayerRGGB2RGBA", (double)(cv::COLOR_BayerRGGB2RGBA));
    module.constant("COLOR_BayerGRBG2RGBA", (double)(cv::COLOR_BayerGRBG2RGBA));
    module.constant("COLOR_BayerBGGR2RGBA", (double)(cv::COLOR_BayerBGGR2RGBA));
    module.constant("COLOR_BayerGBRG2RGBA", (double)(cv::COLOR_BayerGBRG2RGBA));
    module.constant("COLOR_BayerBG2RGBA", (double)(cv::COLOR_BayerBG2RGBA));
    module.constant("COLOR_BayerGB2RGBA", (double)(cv::COLOR_BayerGB2RGBA));
    module.constant("COLOR_BayerRG2RGBA", (double)(cv::COLOR_BayerRG2RGBA));
    module.constant("COLOR_BayerGR2RGBA", (double)(cv::COLOR_BayerGR2RGBA));
    module.constant("COLOR_RGB2YUV_UYVY", (double)(cv::COLOR_RGB2YUV_UYVY));
    module.constant("COLOR_BGR2YUV_UYVY", (double)(cv::COLOR_BGR2YUV_UYVY));
    module.constant("COLOR_RGB2YUV_Y422", (double)(cv::COLOR_RGB2YUV_Y422));
    module.constant("COLOR_BGR2YUV_Y422", (double)(cv::COLOR_BGR2YUV_Y422));
    module.constant("COLOR_RGB2YUV_UYNV", (double)(cv::COLOR_RGB2YUV_UYNV));
    module.constant("COLOR_BGR2YUV_UYNV", (double)(cv::COLOR_BGR2YUV_UYNV));
    module.constant("COLOR_RGBA2YUV_UYVY", (double)(cv::COLOR_RGBA2YUV_UYVY));
    module.constant("COLOR_BGRA2YUV_UYVY", (double)(cv::COLOR_BGRA2YUV_UYVY));
    module.constant("COLOR_RGBA2YUV_Y422", (double)(cv::COLOR_RGBA2YUV_Y422));
    module.constant("COLOR_BGRA2YUV_Y422", (double)(cv::COLOR_BGRA2YUV_Y422));
    module.constant("COLOR_RGBA2YUV_UYNV", (double)(cv::COLOR_RGBA2YUV_UYNV));
    module.constant("COLOR_BGRA2YUV_UYNV", (double)(cv::COLOR_BGRA2YUV_UYNV));
    module.constant("COLOR_RGB2YUV_YUY2", (double)(cv::COLOR_RGB2YUV_YUY2));
    module.constant("COLOR_BGR2YUV_YUY2", (double)(cv::COLOR_BGR2YUV_YUY2));
    module.constant("COLOR_RGB2YUV_YVYU", (double)(cv::COLOR_RGB2YUV_YVYU));
    module.constant("COLOR_BGR2YUV_YVYU", (double)(cv::COLOR_BGR2YUV_YVYU));
    module.constant("COLOR_RGB2YUV_YUYV", (double)(cv::COLOR_RGB2YUV_YUYV));
    module.constant("COLOR_BGR2YUV_YUYV", (double)(cv::COLOR_BGR2YUV_YUYV));
    module.constant("COLOR_RGB2YUV_YUNV", (double)(cv::COLOR_RGB2YUV_YUNV));
    module.constant("COLOR_BGR2YUV_YUNV", (double)(cv::COLOR_BGR2YUV_YUNV));
    module.constant("COLOR_RGBA2YUV_YUY2", (double)(cv::COLOR_RGBA2YUV_YUY2));
    module.constant("COLOR_BGRA2YUV_YUY2", (double)(cv::COLOR_BGRA2YUV_YUY2));
    module.constant("COLOR_RGBA2YUV_YVYU", (double)(cv::COLOR_RGBA2YUV_YVYU));
    module.constant("COLOR_BGRA2YUV_YVYU", (double)(cv::COLOR_BGRA2YUV_YVYU));
    module.constant("COLOR_RGBA2YUV_YUYV", (double)(cv::COLOR_RGBA2YUV_YUYV));
    module.constant("COLOR_BGRA2YUV_YUYV", (double)(cv::COLOR_BGRA2YUV_YUYV));
    module.constant("COLOR_RGBA2YUV_YUNV", (double)(cv::COLOR_RGBA2YUV_YUNV));
    module.constant("COLOR_BGRA2YUV_YUNV", (double)(cv::COLOR_BGRA2YUV_YUNV));
    module.constant("COLOR_COLORCVT_MAX", (double)(cv::COLOR_COLORCVT_MAX));
    module.constant("INTERSECT_NONE", (double)(cv::INTERSECT_NONE));
    module.constant("INTERSECT_PARTIAL", (double)(cv::INTERSECT_PARTIAL));
    module.constant("INTERSECT_FULL", (double)(cv::INTERSECT_FULL));
    module.constant("FILLED", (double)(cv::FILLED));
    module.constant("LINE_4", (double)(cv::LINE_4));
    module.constant("LINE_8", (double)(cv::LINE_8));
    module.constant("LINE_AA", (double)(cv::LINE_AA));
    module.constant("FONT_HERSHEY_SIMPLEX", (double)(cv::FONT_HERSHEY_SIMPLEX));
    module.constant("FONT_HERSHEY_PLAIN", (double)(cv::FONT_HERSHEY_PLAIN));
    module.constant("FONT_HERSHEY_DUPLEX", (double)(cv::FONT_HERSHEY_DUPLEX));
    module.constant("FONT_HERSHEY_COMPLEX", (double)(cv::FONT_HERSHEY_COMPLEX));
    module.constant("FONT_HERSHEY_TRIPLEX", (double)(cv::FONT_HERSHEY_TRIPLEX));
    module.constant("FONT_HERSHEY_COMPLEX_SMALL", (double)(cv::FONT_HERSHEY_COMPLEX_SMALL));
    module.constant("FONT_HERSHEY_SCRIPT_SIMPLEX", (double)(cv::FONT_HERSHEY_SCRIPT_SIMPLEX));
    module.constant("FONT_HERSHEY_SCRIPT_COMPLEX", (double)(cv::FONT_HERSHEY_SCRIPT_COMPLEX));
    module.constant("FONT_ITALIC", (double)(cv::FONT_ITALIC));
    module.constant("MARKER_CROSS", (double)(cv::MARKER_CROSS));
    module.constant("MARKER_TILTED_CROSS", (double)(cv::MARKER_TILTED_CROSS));
    module.constant("MARKER_STAR", (double)(cv::MARKER_STAR));
    module.constant("MARKER_DIAMOND", (double)(cv::MARKER_DIAMOND));
    module.constant("MARKER_SQUARE", (double)(cv::MARKER_SQUARE));
    module.constant("MARKER_TRIANGLE_UP", (double)(cv::MARKER_TRIANGLE_UP));
    module.constant("MARKER_TRIANGLE_DOWN", (double)(cv::MARKER_TRIANGLE_DOWN));
    module.constant("Subdiv2D_PTLOC_ERROR", (double)(cv::Subdiv2D::PTLOC_ERROR));
    module.constant("Subdiv2D_PTLOC_OUTSIDE_RECT", (double)(cv::Subdiv2D::PTLOC_OUTSIDE_RECT));
    module.constant("Subdiv2D_PTLOC_INSIDE", (double)(cv::Subdiv2D::PTLOC_INSIDE));
    module.constant("Subdiv2D_PTLOC_VERTEX", (double)(cv::Subdiv2D::PTLOC_VERTEX));
    module.constant("Subdiv2D_PTLOC_ON_EDGE", (double)(cv::Subdiv2D::PTLOC_ON_EDGE));
    module.constant("Subdiv2D_NEXT_AROUND_ORG", (double)(cv::Subdiv2D::NEXT_AROUND_ORG));
    module.constant("Subdiv2D_NEXT_AROUND_DST", (double)(cv::Subdiv2D::NEXT_AROUND_DST));
    module.constant("Subdiv2D_PREV_AROUND_ORG", (double)(cv::Subdiv2D::PREV_AROUND_ORG));
    module.constant("Subdiv2D_PREV_AROUND_DST", (double)(cv::Subdiv2D::PREV_AROUND_DST));
    module.constant("Subdiv2D_NEXT_AROUND_LEFT", (double)(cv::Subdiv2D::NEXT_AROUND_LEFT));
    module.constant("Subdiv2D_NEXT_AROUND_RIGHT", (double)(cv::Subdiv2D::NEXT_AROUND_RIGHT));
    module.constant("Subdiv2D_PREV_AROUND_LEFT", (double)(cv::Subdiv2D::PREV_AROUND_LEFT));
    module.constant("Subdiv2D_PREV_AROUND_RIGHT", (double)(cv::Subdiv2D::PREV_AROUND_RIGHT));
    module.constant("TM_SQDIFF", (double)(cv::TM_SQDIFF));
    module.constant("TM_SQDIFF_NORMED", (double)(cv::TM_SQDIFF_NORMED));
    module.constant("TM_CCORR", (double)(cv::TM_CCORR));
    module.constant("TM_CCORR_NORMED", (double)(cv::TM_CCORR_NORMED));
    module.constant("TM_CCOEFF", (double)(cv::TM_CCOEFF));
    module.constant("TM_CCOEFF_NORMED", (double)(cv::TM_CCOEFF_NORMED));
    module.constant("COLORMAP_AUTUMN", (double)(cv::COLORMAP_AUTUMN));
    module.constant("COLORMAP_BONE", (double)(cv::COLORMAP_BONE));
    module.constant("COLORMAP_JET", (double)(cv::COLORMAP_JET));
    module.constant("COLORMAP_WINTER", (double)(cv::COLORMAP_WINTER));
    module.constant("COLORMAP_RAINBOW", (double)(cv::COLORMAP_RAINBOW));
    module.constant("COLORMAP_OCEAN", (double)(cv::COLORMAP_OCEAN));
    module.constant("COLORMAP_SUMMER", (double)(cv::COLORMAP_SUMMER));
    module.constant("COLORMAP_SPRING", (double)(cv::COLORMAP_SPRING));
    module.constant("COLORMAP_COOL", (double)(cv::COLORMAP_COOL));
    module.constant("COLORMAP_HSV", (double)(cv::COLORMAP_HSV));
    module.constant("COLORMAP_PINK", (double)(cv::COLORMAP_PINK));
    module.constant("COLORMAP_HOT", (double)(cv::COLORMAP_HOT));
    module.constant("COLORMAP_PARULA", (double)(cv::COLORMAP_PARULA));
    module.constant("COLORMAP_MAGMA", (double)(cv::COLORMAP_MAGMA));
    module.constant("COLORMAP_INFERNO", (double)(cv::COLORMAP_INFERNO));
    module.constant("COLORMAP_PLASMA", (double)(cv::COLORMAP_PLASMA));
    module.constant("COLORMAP_VIRIDIS", (double)(cv::COLORMAP_VIRIDIS));
    module.constant("COLORMAP_CIVIDIS", (double)(cv::COLORMAP_CIVIDIS));
    module.constant("COLORMAP_TWILIGHT", (double)(cv::COLORMAP_TWILIGHT));
    module.constant("COLORMAP_TWILIGHT_SHIFTED", (double)(cv::COLORMAP_TWILIGHT_SHIFTED));
    module.constant("COLORMAP_TURBO", (double)(cv::COLORMAP_TURBO));
    module.constant("COLORMAP_DEEPGREEN", (double)(cv::COLORMAP_DEEPGREEN));
    module.constant("CASCADE_DO_CANNY_PRUNING", (double)(cv::CASCADE_DO_CANNY_PRUNING));
    module.constant("CASCADE_SCALE_IMAGE", (double)(cv::CASCADE_SCALE_IMAGE));
    module.constant("CASCADE_FIND_BIGGEST_OBJECT", (double)(cv::CASCADE_FIND_BIGGEST_OBJECT));
    module.constant("CASCADE_DO_ROUGH_SEARCH", (double)(cv::CASCADE_DO_ROUGH_SEARCH));
    module.constant("HOGDescriptor_L2Hys", (double)(cv::HOGDescriptor::L2Hys));
    module.constant("HOGDescriptor_DEFAULT_NLEVELS", (double)(cv::HOGDescriptor::DEFAULT_NLEVELS));
    module.constant("HOGDescriptor_DESCR_FORMAT_COL_BY_COL", (double)(cv::HOGDescriptor::DESCR_FORMAT_COL_BY_COL));
    module.constant("HOGDescriptor_DESCR_FORMAT_ROW_BY_ROW", (double)(cv::HOGDescriptor::DESCR_FORMAT_ROW_BY_ROW));
    module.constant("QRCodeEncoder_MODE_AUTO", (double)(cv::QRCodeEncoder::MODE_AUTO));
    module.constant("QRCodeEncoder_MODE_NUMERIC", (double)(cv::QRCodeEncoder::MODE_NUMERIC));
    module.constant("QRCodeEncoder_MODE_ALPHANUMERIC", (double)(cv::QRCodeEncoder::MODE_ALPHANUMERIC));
    module.constant("QRCodeEncoder_MODE_BYTE", (double)(cv::QRCodeEncoder::MODE_BYTE));
    module.constant("QRCodeEncoder_MODE_ECI", (double)(cv::QRCodeEncoder::MODE_ECI));
    module.constant("QRCodeEncoder_MODE_KANJI", (double)(cv::QRCodeEncoder::MODE_KANJI));
    module.constant("QRCodeEncoder_MODE_STRUCTURED_APPEND", (double)(cv::QRCodeEncoder::MODE_STRUCTURED_APPEND));
    module.constant("QRCodeEncoder_CORRECT_LEVEL_L", (double)(cv::QRCodeEncoder::CORRECT_LEVEL_L));
    module.constant("QRCodeEncoder_CORRECT_LEVEL_M", (double)(cv::QRCodeEncoder::CORRECT_LEVEL_M));
    module.constant("QRCodeEncoder_CORRECT_LEVEL_Q", (double)(cv::QRCodeEncoder::CORRECT_LEVEL_Q));
    module.constant("QRCodeEncoder_CORRECT_LEVEL_H", (double)(cv::QRCodeEncoder::CORRECT_LEVEL_H));
    module.constant("QRCodeEncoder_ECI_SHIFT_JIS", (double)(cv::QRCodeEncoder::ECI_SHIFT_JIS));
    module.constant("QRCodeEncoder_ECI_UTF8", (double)(cv::QRCodeEncoder::ECI_UTF8));
}
