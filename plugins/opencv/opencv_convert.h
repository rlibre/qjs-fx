/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The conversions between JS and OpenCV of the plugin opencv
// (doc/guide/opencv.md, doc/design/opencv.md), written by hand; the
// functions generated from OpenCV's headers (generated/opencv_functions.cpp,
// tools/opencv/generate.js) call them, as cv2's generated code calls
// cv2_convert.cpp.
//
// A generated function tries the variants of an OpenCV function in their
// order (a Call): each variant reads its arguments; a conversion that does
// not fit refuses the variant (its reason kept), and the next one is tried;
// when none fits, a TypeError gives the first reason and the signatures.
//
// Arrays: an NDArray becomes a cv::Mat over its memory, without copy, when
// its numbers are laid out as a Mat needs (the rows of a region are); else a
// contiguous copy is made for an input, and refused for an output (a
// channel). The Mats of the results are allocated by the NDArray allocator:
// their memory is a block of an NDArray, given to JS without copy.
#pragma once

#include "jsbind.h"
#include "ndarray.h"
#include "qjsfx_plugin.h"

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect.hpp>

#include <initializer_list>
#include <string>
#include <vector>

namespace cvjs {

/**
 * The allocator whose Mats are NDArrays' blocks (nd::Block in
 * UMatData::userdata); static.
 */
cv::MatAllocator *ndarrayAllocator();

// A call of a generated function, through the variants of its OpenCV
// function.
class Call {
public:
    /**
     * The call of 'function' (OpenCV's name) with the arguments 'args'.
     */
    Call(js::Args args, const char *function);

    /**
     * Lets go of the copies made for the inputs.
     */
    ~Call();
    Call(const Call &) = delete;
    Call &operator=(const Call &) = delete;

    /**
     * The context of the call.
     */
    JSContext         *context() const;

    /**
     * True when the call has 'least' to 'most' arguments; else the variant
     * is refused.
     */
    bool               hasArguments(int least, int most);

    /**
     * True when argument 'index' is given (present and not undefined).
     */
    bool               given(int index) const;

    // ### Inputs: false (the variant refused, its reason kept) when the
    // argument does not convert. 'name' names it in the reason. An integer
    // (an int, or a field of a Size, a Point, a Rect...) is whole and of an
    // int's range; a string holds no \0 (OpenCV would cut it there).

    bool               input(int index, const char *name, cv::Mat *out);
    bool               input(int index, const char *name, std::vector<cv::Mat> *out);
    bool               input(int index, const char *name, int *out);
    bool               input(int index, const char *name, double *out);
    bool               input(int index, const char *name, float *out);
    bool               input(int index, const char *name, bool *out);
    bool               input(int index, const char *name, size_t *out);
    bool               input(int index, const char *name, std::string *out);
    bool               input(int index, const char *name, cv::Size *out);
    bool               input(int index, const char *name, cv::Size2f *out);
    bool               input(int index, const char *name, cv::Point *out);
    bool               input(int index, const char *name, cv::Point2f *out);
    bool               input(int index, const char *name, cv::Point2d *out);
    bool               input(int index, const char *name, cv::Rect *out);
    bool               input(int index, const char *name, cv::Rect2f *out);
    bool               input(int index, const char *name, cv::Rect2d *out);
    bool               input(int index, const char *name, cv::Scalar *out);
    bool               input(int index, const char *name, cv::RotatedRect *out);
    bool               input(int index, const char *name, cv::TermCriteria *out);
    bool               input(int index, const char *name, std::vector<int> *out);
    bool               input(int index, const char *name, std::vector<float> *out);
    bool               input(int index, const char *name, std::vector<double> *out);
    bool               input(int index, const char *name, std::vector<cv::Point> *out);
    bool               input(int index, const char *name, std::vector<cv::Point2f> *out);
    bool               input(int index, const char *name, std::vector<cv::Rect> *out);
    bool               input(int index, const char *name, std::vector<std::string> *out);

    /**
     * An object of the JS class Wrapper (a class of the generated code,
     * 'className' in the reason), not disposed: *out points to it, JS keeps
     * owning it.
     */
    template<class Wrapper>
    bool               wrapper(int index, const char *name, const char *className, Wrapper **out) {
        *out = js::objectOf<Wrapper>(argument(index));
        bool isObject = *out != nullptr && !(*out)->object.empty();
        return isObject || refuse(index, name, className);
    }

    /**
     * An optional input: kept as it is (its default) when not given.
     */
    template<class T>
    bool               optional(int index, const char *name, T *out) {
        return !given(index) || input(index, name, out);
    }

    /**
     * The Mat a result goes into: the NDArray given as argument 'index'
     * (written in place when OpenCV keeps its size and type), else an empty
     * Mat of the NDArray allocator. False when the argument given cannot
     * receive a result.
     */
    bool               output(int index, const char *name, cv::Mat *out);

    /**
     * Runs the call of OpenCV 'action'; an exception of OpenCV becomes an
     * Error naming the function. False then.
     */
    template<class Action>
    bool               run(Action action) {
        try {
            action();
            return true;
        } catch (const cv::Exception &error) {
            failOpenCv(error.err.c_str(), error.code);
        } catch (const std::exception &error) {
            failOpenCv(error.what(), 0);
        }

        return false;
    }

    // ### Results: new JS values (JS_EXCEPTION after an error)

    /**
     * An array as an NDArray: the NDArray given as argument 'given' when the
     * result was written into it, else the Mat's memory when it is an
     * NDArray's block, else a copy. null for an empty Mat.
     */
    JSValue            value(const cv::Mat &mat, int given = -1);

    JSValue            value(const std::vector<cv::Mat> &mats);
    JSValue            value(int number);
    JSValue            value(double number);
    JSValue            value(float number);
    JSValue            value(bool flag);
    JSValue            value(int64_t number);
    JSValue            value(size_t number);
    JSValue            value(const std::string &text);
    JSValue            value(const cv::Size &size);
    JSValue            value(const cv::Size2f &size);
    JSValue            value(const cv::Point &point);
    JSValue            value(const cv::Point2f &point);
    JSValue            value(const cv::Point2d &point);
    JSValue            value(const cv::Rect &rect);
    JSValue            value(const cv::Rect2f &rect);
    JSValue            value(const cv::Rect2d &rect);
    JSValue            value(const cv::Scalar &scalar);
    JSValue            value(const cv::RotatedRect &rect);
    JSValue            value(const cv::TermCriteria &criteria);
    JSValue            value(const cv::Moments &moments);
    JSValue            value(const std::vector<int> &numbers);
    JSValue            value(const std::vector<float> &numbers);
    JSValue            value(const std::vector<double> &numbers);
    JSValue            value(const std::vector<cv::Point> &points);
    JSValue            value(const std::vector<cv::Point2f> &points);
    JSValue            value(const std::vector<cv::Rect> &rects);
    JSValue            value(const std::vector<std::string> &texts);

    /**
     * The result of the call from the values 'values' (each owned): none
     * gives undefined, one itself, several an array (the function's own
     * value first, as cv2's tuples). A js::Value, or undefined after an
     * error.
     */
    js::Value          results(std::initializer_list<JSValue> values);

    /**
     * No variant fits: a TypeError with the first reason and 'signatures'
     * (cv2's, one per line).
     */
    js::Value          refused(const char *signatures);

private:
    /**
     * Keeps the first reason a variant was refused: argument 'index' ('name')
     * must be 'expected'. False, for the callers.
     */
    bool               refuse(int index, const char *name, const char *expected);

    /**
     * An Error for an exception of OpenCV (its message and code).
     */
    void               failOpenCv(const char *message, int code);

    /**
     * The argument 'index' (undefined when it is not given).
     */
    JSValueConst       argument(int index) const;

    /**
     * The NDArray 'array' as a Mat into *out: over its memory when it fits,
     * else (an input) over a copy kept until the end of the call. False
     * when it does not fit an output, or has no type of OpenCV.
     */
    bool               matOfArray(const nd::View *array, bool forOutput, cv::Mat *out);

    JSContext         *_ctx;           // the context of the call
    int                _count;         // arguments
    JSValueConst      *_values;        // the arguments; borrowed
    const char        *_function;      // OpenCV's name of the function
    std::string        _reason;        // the first reason a variant was refused; "" for none
    std::vector<nd::Block *> _copies;  // the copies made for inputs, held until the end
};

// ### Guards (tools/opencv/bindings.json "guards") ###########################

/**
 * FileStorage(filename, flags): in memory only
 * (FileStorage_MEMORY, 'filename' is then the content), as no file name
 * reaches OpenCV: files go through sys/fs and its permissions. False after
 * an Error otherwise.
 */
bool fileStorageInMemory(Call *call, int flags);

} // namespace cvjs
