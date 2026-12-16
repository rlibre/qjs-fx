/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The conversions between JS and OpenCV (see opencv_convert.h).
#include "opencv_convert.h"

#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

namespace cvjs {

namespace {

// A type of NDArray and OpenCV's depth of the same numbers.
struct DepthOfDType {
    nd::DType          dtype;          // the NDArray's
    int                depth;          // OpenCV's (CV_8U...)
};

const DepthOfDType DEPTHS[] = {
    { nd::DType::Uint8, CV_8U },
    { nd::DType::Int8, CV_8S },
    { nd::DType::Uint16, CV_16U },
    { nd::DType::Int16, CV_16S },
    { nd::DType::Int32, CV_32S },
    { nd::DType::Float16, CV_16F },
    { nd::DType::Float32, CV_32F },
    { nd::DType::Float64, CV_64F },
};

// The names of the numbers of the cv::Moments, in their order of cv2's
// dictionary.
const char *const MOMENT_NAMES[] = {
    "m00", "m10", "m01", "m20", "m11", "m02", "m30", "m21", "m12", "m03",
    "mu20", "mu11", "mu02", "mu30", "mu21", "mu12", "mu03",
    "nu20", "nu11", "nu02", "nu30", "nu21", "nu12", "nu03",
};

/**
 * OpenCV's depth of 'dtype' into *depth. False for none.
 */
bool depthOf(nd::DType dtype, int *depth) {
    for (const DepthOfDType &pair : DEPTHS) {
        if (pair.dtype == dtype) {
            *depth = pair.depth;
            return true;
        }
    }

    return false;
}

/**
 * The NDArray type of OpenCV's 'depth' into *dtype. False for none (CV_16BF...).
 */
bool dtypeOf(int depth, nd::DType *dtype) {
    for (const DepthOfDType &pair : DEPTHS) {
        if (pair.depth == depth) {
            *dtype = pair.dtype;
            return true;
        }
    }

    return false;
}

/**
 * The number of the property 'name' of 'object' into *out. False when it is
 * not a number.
 */
bool numberProperty(JSContext *ctx, JSValueConst object, const char *name, double *out) {
    JSValue value = JS_GetPropertyStr(ctx, object, name);
    bool isNumber = JS_IsNumber(value);
    if (isNumber) {
        JS_ToFloat64(ctx, out, value);
    }

    JS_FreeValue(ctx, value);
    return isNumber;
}

/**
 * The numbers of the properties 'names' (count of them) of the object
 * 'value' into 'out'. False when it is not an object of these numbers.
 */
bool numbersOf(JSContext *ctx, JSValueConst value, const char *const *names, int count, double *out) {
    if (!JS_IsObject(value)) {
        return false;
    }

    for (int i = 0; i < count; i++) {
        if (!numberProperty(ctx, value, names[i], &out[i])) {
            return false;
        }
    }

    return true;
}

/**
 * The number 'number' as an int into *out. False when it is not whole
 * (a fraction, NaN) or out of an int's range (an infinity): a cast would
 * be undefined there.
 */
bool intOf(double number, int *out) {
    bool isWhole = number == floor(number);
    bool fits = number >= (double)INT_MIN && number <= (double)INT_MAX;
    if (!isWhole || !fits) {
        return false;
    }

    *out = (int)number;
    return true;
}

/**
 * The numbers 'numbers' (count of them) as ints into 'out'. False when one
 * is not (see intOf).
 */
bool intsOf(const double *numbers, int count, int *out) {
    for (int i = 0; i < count; i++) {
        if (!intOf(numbers[i], &out[i])) {
            return false;
        }
    }

    return true;
}

/**
 * The JS string 'value', whole, into *out. False when it is not a string,
 * or holds the character \0: OpenCV's functions of strings would cut it
 * there (they read it as a C string).
 */
bool textOf(JSContext *ctx, JSValueConst value, std::string *out) {
    if (!JS_IsString(value)) {
        return false;
    }

    size_t length = 0;
    const char *text = JS_ToCStringLen(ctx, &length, value);
    if (text == nullptr) {
        return false;
    }

    bool hasNul = memchr(text, '\0', length) != nullptr;
    if (!hasNul) {
        out->assign(text, length);
    }

    JS_FreeCString(ctx, text);
    return !hasNul;
}

/**
 * The numbers of the JS array 'value' into *out. False when it is not an
 * array of numbers.
 */
bool numberList(JSContext *ctx, JSValueConst value, std::vector<double> *out) {
    if (!JS_IsArray(ctx, value)) {
        return false;
    }

    JSValue lengthValue = JS_GetPropertyStr(ctx, value, "length");
    int64_t length = 0;
    JS_ToInt64(ctx, &length, lengthValue);
    JS_FreeValue(ctx, lengthValue);
    out->clear();

    for (int64_t i = 0; i < length; i++) {
        JSValue item = JS_GetPropertyUint32(ctx, value, (uint32_t)i);
        double number = 0;
        bool isNumber = JS_IsNumber(item);
        if (isNumber) {
            JS_ToFloat64(ctx, &number, item);
        }

        JS_FreeValue(ctx, item);
        if (!isNumber) {
            return false;
        }

        out->push_back(number);
    }

    return true;
}

/**
 * The items of the JS array 'value' (new references) into *out. False when
 * it is not an array.
 */
bool itemsOf(JSContext *ctx, JSValueConst value, std::vector<JSValue> *out) {
    if (!JS_IsArray(ctx, value)) {
        return false;
    }

    JSValue lengthValue = JS_GetPropertyStr(ctx, value, "length");
    int64_t length = 0;
    JS_ToInt64(ctx, &length, lengthValue);
    JS_FreeValue(ctx, lengthValue);

    for (int64_t i = 0; i < length; i++) {
        out->push_back(JS_GetPropertyUint32(ctx, value, (uint32_t)i));
    }

    return true;
}

/**
 * Frees the values of 'values'.
 */
void freeAll(JSContext *ctx, std::vector<JSValue> *values) {
    for (JSValue value : *values) {
        JS_FreeValue(ctx, value);
    }

    values->clear();
}

/**
 * A JS object of the numbers 'values' under the names 'names' (count).
 */
JSValue objectOf(JSContext *ctx, const char *const *names, const double *values, int count) {
    JSValue object = JS_NewObject(ctx);

    for (int i = 0; i < count; i++) {
        JS_SetPropertyStr(ctx, object, names[i], JS_NewFloat64(ctx, values[i]));
    }

    return object;
}

/**
 * A JS array of the numbers 'values' (count).
 */
JSValue arrayOfNumbers(JSContext *ctx, const double *values, size_t count) {
    JSValue array = JS_NewArray(ctx);

    for (size_t i = 0; i < count; i++) {
        JS_SetPropertyUint32(ctx, array, (uint32_t)i, JS_NewFloat64(ctx, values[i]));
    }

    return array;
}

// The names of the fields of the simple types.
const char *const POINT_NAMES[] = { "x", "y" };
const char *const SIZE_NAMES[] = { "width", "height" };
const char *const RECT_NAMES[] = { "x", "y", "width", "height" };
const char *const CRITERIA_NAMES[] = { "type", "maxCount", "epsilon" };

// The step a Mat lets its allocator choose: CV_AUTOSTEP of OpenCV's C header
// core_c.h (left out here), which its standard allocator compares with.
constexpr size_t AUTOMATIC_STEP = 0x7fffffff;

// The Mats whose memory is an NDArray's block: the standard allocator's
// counting of the bytes (core/src/matrix.cpp, StdMatAllocator), a block
// instead of fastMalloc.
class NDArrayAllocator : public cv::MatAllocator {
public:
    /**
     * A block for a Mat of 'dims' sizes of 'type' (its steps written into
     * 'step' when not given); the Mat's own memory 'data0' when given.
     */
    cv::UMatData *allocate(int dims, const int *sizes, int type, void *data0, size_t *step, cv::AccessFlag,
                           cv::UMatUsageFlags) const override {
        // the bytes, as the standard allocator counts them
        size_t total = CV_ELEM_SIZE(type);

        for (int i = dims - 1; i >= 0; i--) {
            if (step != nullptr) {
                bool hasStep = data0 != nullptr && step[i] != AUTOMATIC_STEP;
                if (hasStep) {
                    total = step[i];
                } else {
                    step[i] = total;
                }
            }

            total *= (size_t)sizes[i];
        }

        // the memory: the Mat's own, or a new block
        cv::UMatData *data = new cv::UMatData(this);
        if (data0 != nullptr) {
            data->data = data->origdata = (uchar *)data0;
            data->flags |= cv::UMatData::USER_ALLOCATED;
        } else {
            nd::Block *block = nd::newBlock(total);
            data->data = data->origdata = block->data;
            data->userdata = block;
        }

        data->size = total;
        return data;
    }

    /**
     * Nothing to do: the memory is the CPU's.
     */
    bool allocate(cv::UMatData *data, cv::AccessFlag, cv::UMatUsageFlags) const override {
        return data != nullptr;
    }

    /**
     * Lets go of the block (an NDArray may still hold it).
     */
    void deallocate(cv::UMatData *data) const override {
        if (data == nullptr) {
            return;
        }

        if (data->userdata != nullptr) {
            nd::release((nd::Block *)data->userdata);
        }

        delete data;
    }
};

} // namespace

/**
 * Made once.
 */
cv::MatAllocator *ndarrayAllocator() {
    static NDArrayAllocator allocator;
    return &allocator;
}

// ### The call #################################################################

/**
 * Its arguments kept.
 */
Call::Call(js::Args args, const char *function)
    : _ctx(args.ctx), _count(args.count), _values(args.values), _function(function) {
}

/**
 * The copies let go.
 */
Call::~Call() {
    for (nd::Block *block : _copies) {
        nd::release(block);
    }
}

/**
 * The call's.
 */
JSContext *Call::context() const {
    return _ctx;
}

/**
 * The count of the arguments, the trailing undefined left out.
 */
bool Call::hasArguments(int least, int most) {
    int count = _count;
    while (count > 0 && JS_IsUndefined(_values[count - 1])) {
        count--;
    }

    bool fits = count >= least && count <= most;
    if (!fits && _reason.empty()) {
        char text[96];
        snprintf(text, sizeof(text), "%d to %d arguments, not %d", least, most, count);
        _reason = text;
    }

    return fits;
}

/**
 * Present and not undefined.
 */
bool Call::given(int index) const {
    return index < _count && !JS_IsUndefined(_values[index]);
}

/**
 * The argument, or undefined.
 */
JSValueConst Call::argument(int index) const {
    return index < _count ? _values[index] : JS_UNDEFINED;
}

/**
 * The first reason only.
 */
bool Call::refuse(int index, const char *name, const char *expected) {
    if (_reason.empty()) {
        char text[192];
        snprintf(text, sizeof(text), "argument %d (%s) must be %s", index + 1, name, expected);
        _reason = text;
    }

    return false;
}

/**
 * "cv.<function>: <OpenCV's message>".
 */
void Call::failOpenCv(const char *message, int code) {
    js::fail("cv.%s: %s (OpenCV error %d)", _function, message, code);
}

// ### Inputs ###################################################################

/**
 * 1. its type of numbers, OpenCV's depth;
 * 2. the layouts a Mat holds: 1 dimension (a column), 2 (one channel), 3
 *    with its last of channels side by side, more (n dimensions) with the
 *    numbers of the last side by side;
 * 3. otherwise a contiguous copy for an input, a refusal for an output.
 */
bool Call::matOfArray(const nd::View *array, bool forOutput, cv::Mat *out) {
    int depth = 0;
    if (!depthOf(array->dtype, &depth)) {
        return false;
    }

    // what the layout of the array is
    size_t numberSize = nd::dtypeSize(array->dtype);
    int ndim = array->ndim;
    int64_t channels = ndim == 3 ? array->shape[2] : 1;
    bool isImage = ndim == 3 && channels <= CV_CN_MAX;
    bool lastPacked = array->strides[ndim - 1] == (int64_t)numberSize;
    bool imagePacked = isImage && lastPacked && array->strides[1] == (int64_t)(numberSize * channels);
    bool rowsPacked = ndim == 2 && lastPacked;
    bool isColumn = ndim == 1;
    bool fitsMat = isColumn || rowsPacked || imagePacked || (ndim > 3 && lastPacked);

    // a contiguous copy, else nothing
    nd::View packed;
    const nd::View *source = array;
    if (!fitsMat) {
        if (forOutput) {
            return false;
        }

        nd::makeArray(&packed, array->dtype, array->ndim, array->shape);
        nd::copyNumbers(array, nd::firstNumber(&packed));
        _copies.push_back(packed.block);
        source = &packed;
        rowsPacked = ndim == 2;
        imagePacked = isImage;
    }

    // the Mat over its memory
    uint8_t *data = nd::firstNumber(source);
    if (isColumn) {
        *out = cv::Mat((int)source->shape[0], 1, CV_MAKETYPE(depth, 1), data, (size_t)source->strides[0]);
    } else if (rowsPacked) {
        *out = cv::Mat((int)source->shape[0], (int)source->shape[1], CV_MAKETYPE(depth, 1), data,
                       (size_t)source->strides[0]);
    } else if (imagePacked) {
        *out = cv::Mat((int)source->shape[0], (int)source->shape[1], CV_MAKETYPE(depth, (int)channels), data,
                       (size_t)source->strides[0]);
    } else {
        int sizes[nd::MAX_DIMENSIONS];
        size_t steps[nd::MAX_DIMENSIONS];
        for (int i = 0; i < ndim; i++) {
            sizes[i] = (int)source->shape[i];
            steps[i] = (size_t)source->strides[i];
        }

        *out = cv::Mat(ndim, sizes, CV_MAKETYPE(depth, 1), data, steps);
    }

    return true;
}

/**
 * An NDArray, or a number or a list of numbers (a column of float64, as
 * cv2 makes of a number or a tuple).
 */
bool Call::input(int index, const char *name, cv::Mat *out) {
    JSValueConst value = argument(index);
    const char *expected = "an NDArray (or numbers)";

    // an NDArray
    const nd::View *array = (const nd::View *)qjsfxGetHost()->ndarrayOf(value);
    if (array != nullptr) {
        return matOfArray(array, false, out) || refuse(index, name, expected);
    }

    // a number
    if (JS_IsNumber(value)) {
        double number = 0;
        JS_ToFloat64(_ctx, &number, value);
        *out = cv::Mat(cv::Scalar(number));
        return true;
    }

    // numbers
    std::vector<double> numbers;
    if (!numberList(_ctx, value, &numbers) || numbers.empty()) {
        return refuse(index, name, expected);
    }

    *out = cv::Mat(numbers, true);
    return true;
}

/**
 * A list of arrays.
 */
bool Call::input(int index, const char *name, std::vector<cv::Mat> *out) {
    std::vector<JSValue> items;
    if (!itemsOf(_ctx, argument(index), &items)) {
        return refuse(index, name, "a list of NDArrays");
    }

    bool ok = true;

    for (JSValue item : items) {
        const nd::View *array = (const nd::View *)qjsfxGetHost()->ndarrayOf(item);
        cv::Mat mat;
        ok = ok && array != nullptr && matOfArray(array, false, &mat);
        if (ok) {
            out->push_back(mat);
        }
    }

    freeAll(_ctx, &items);
    return ok || refuse(index, name, "a list of NDArrays");
}

/**
 * A number, whole, of an int's range.
 */
bool Call::input(int index, const char *name, int *out) {
    JSValueConst value = argument(index);
    double number = 0;
    bool isNumber = JS_IsNumber(value);
    if (isNumber) {
        JS_ToFloat64(_ctx, &number, value);
    }

    bool isInteger = isNumber && intOf(number, out);
    return isInteger || refuse(index, name, "an integer");
}

/**
 * A number.
 */
bool Call::input(int index, const char *name, double *out) {
    JSValueConst value = argument(index);
    if (!JS_IsNumber(value)) {
        return refuse(index, name, "a number");
    }

    JS_ToFloat64(_ctx, out, value);
    return true;
}

/**
 * A number, as a float.
 */
bool Call::input(int index, const char *name, float *out) {
    double number = 0;
    if (!input(index, name, &number)) {
        return false;
    }

    *out = (float)number;
    return true;
}

/**
 * A boolean (or a number, as C++ takes it).
 */
bool Call::input(int index, const char *name, bool *out) {
    JSValueConst value = argument(index);
    bool fits = JS_IsBool(value) || JS_IsNumber(value);
    if (!fits) {
        return refuse(index, name, "a boolean");
    }

    *out = JS_ToBool(_ctx, value) == 1;
    return true;
}

/**
 * A number, whole, not negative.
 */
bool Call::input(int index, const char *name, size_t *out) {
    int number = 0;
    bool fits = input(index, name, &number) && number >= 0;
    if (!fits) {
        return refuse(index, name, "an integer of at least 0");
    }

    *out = (size_t)number;
    return true;
}

/**
 * A string, without \0 (see textOf).
 */
bool Call::input(int index, const char *name, std::string *out) {
    return textOf(_ctx, argument(index), out) || refuse(index, name, "a string without \\0");
}

/**
 * { width, height }, integers.
 */
bool Call::input(int index, const char *name, cv::Size *out) {
    double numbers[2];
    int whole[2];
    bool fits = numbersOf(_ctx, argument(index), SIZE_NAMES, 2, numbers) && intsOf(numbers, 2, whole);
    if (!fits) {
        return refuse(index, name, "{ width, height } of integers");
    }

    *out = cv::Size(whole[0], whole[1]);
    return true;
}

/**
 * { width, height }.
 */
bool Call::input(int index, const char *name, cv::Size2f *out) {
    double numbers[2];
    if (!numbersOf(_ctx, argument(index), SIZE_NAMES, 2, numbers)) {
        return refuse(index, name, "{ width, height }");
    }

    *out = cv::Size2f((float)numbers[0], (float)numbers[1]);
    return true;
}

/**
 * { x, y }, integers.
 */
bool Call::input(int index, const char *name, cv::Point *out) {
    double numbers[2];
    int whole[2];
    bool fits = numbersOf(_ctx, argument(index), POINT_NAMES, 2, numbers) && intsOf(numbers, 2, whole);
    if (!fits) {
        return refuse(index, name, "{ x, y } of integers");
    }

    *out = cv::Point(whole[0], whole[1]);
    return true;
}

/**
 * { x, y }.
 */
bool Call::input(int index, const char *name, cv::Point2f *out) {
    double numbers[2];
    if (!numbersOf(_ctx, argument(index), POINT_NAMES, 2, numbers)) {
        return refuse(index, name, "{ x, y }");
    }

    *out = cv::Point2f((float)numbers[0], (float)numbers[1]);
    return true;
}

/**
 * { x, y }.
 */
bool Call::input(int index, const char *name, cv::Point2d *out) {
    double numbers[2];
    if (!numbersOf(_ctx, argument(index), POINT_NAMES, 2, numbers)) {
        return refuse(index, name, "{ x, y }");
    }

    *out = cv::Point2d(numbers[0], numbers[1]);
    return true;
}

/**
 * { x, y, width, height }, integers.
 */
bool Call::input(int index, const char *name, cv::Rect *out) {
    double numbers[4];
    int whole[4];
    bool fits = numbersOf(_ctx, argument(index), RECT_NAMES, 4, numbers) && intsOf(numbers, 4, whole);
    if (!fits) {
        return refuse(index, name, "{ x, y, width, height } of integers");
    }

    *out = cv::Rect(whole[0], whole[1], whole[2], whole[3]);
    return true;
}

/**
 * { x, y, width, height }.
 */
bool Call::input(int index, const char *name, cv::Rect2f *out) {
    double numbers[4];
    if (!numbersOf(_ctx, argument(index), RECT_NAMES, 4, numbers)) {
        return refuse(index, name, "{ x, y, width, height }");
    }

    *out = cv::Rect2f((float)numbers[0], (float)numbers[1], (float)numbers[2], (float)numbers[3]);
    return true;
}

/**
 * { x, y, width, height }.
 */
bool Call::input(int index, const char *name, cv::Rect2d *out) {
    double numbers[4];
    if (!numbersOf(_ctx, argument(index), RECT_NAMES, 4, numbers)) {
        return refuse(index, name, "{ x, y, width, height }");
    }

    *out = cv::Rect2d(numbers[0], numbers[1], numbers[2], numbers[3]);
    return true;
}

/**
 * A number, or a list of up to 4 numbers.
 */
bool Call::input(int index, const char *name, cv::Scalar *out) {
    JSValueConst value = argument(index);
    if (JS_IsNumber(value)) {
        double number = 0;
        JS_ToFloat64(_ctx, &number, value);
        *out = cv::Scalar(number);
        return true;
    }

    std::vector<double> numbers;
    bool fits = numberList(_ctx, value, &numbers) && !numbers.empty() && numbers.size() <= 4;
    if (!fits) {
        return refuse(index, name, "a number or a list of 1 to 4 numbers");
    }

    *out = cv::Scalar(0, 0, 0, 0);
    for (size_t i = 0; i < numbers.size(); i++) {
        (*out)[(int)i] = numbers[i];
    }

    return true;
}

/**
 * { center: { x, y }, size: { width, height }, angle }.
 */
bool Call::input(int index, const char *name, cv::RotatedRect *out) {
    JSValueConst value = argument(index);
    const char *expected = "{ center, size, angle }";
    if (!JS_IsObject(value)) {
        return refuse(index, name, expected);
    }

    JSValue center = JS_GetPropertyStr(_ctx, value, "center");
    JSValue size = JS_GetPropertyStr(_ctx, value, "size");
    double point[2];
    double sides[2];
    double angle = 0;
    bool fits = numbersOf(_ctx, center, POINT_NAMES, 2, point) && numbersOf(_ctx, size, SIZE_NAMES, 2, sides)
                && numberProperty(_ctx, value, "angle", &angle);
    JS_FreeValue(_ctx, center);
    JS_FreeValue(_ctx, size);
    if (!fits) {
        return refuse(index, name, expected);
    }

    *out = cv::RotatedRect(cv::Point2f((float)point[0], (float)point[1]),
                           cv::Size2f((float)sides[0], (float)sides[1]), (float)angle);
    return true;
}

/**
 * { type, maxCount, epsilon }, type and maxCount integers.
 */
bool Call::input(int index, const char *name, cv::TermCriteria *out) {
    double numbers[3];
    int whole[2];
    bool fits = numbersOf(_ctx, argument(index), CRITERIA_NAMES, 3, numbers) && intsOf(numbers, 2, whole);
    if (!fits) {
        return refuse(index, name, "{ type, maxCount, epsilon }, type and maxCount integers");
    }

    *out = cv::TermCriteria(whole[0], whole[1], numbers[2]);
    return true;
}

/**
 * A list of integers.
 */
bool Call::input(int index, const char *name, std::vector<int> *out) {
    std::vector<double> numbers;
    bool fits = numberList(_ctx, argument(index), &numbers);
    out->resize(numbers.size());
    fits = fits && intsOf(numbers.data(), (int)numbers.size(), out->data());
    return fits || refuse(index, name, "a list of integers");
}

/**
 * A list of numbers.
 */
bool Call::input(int index, const char *name, std::vector<float> *out) {
    std::vector<double> numbers;
    if (!numberList(_ctx, argument(index), &numbers)) {
        return refuse(index, name, "a list of numbers");
    }

    out->assign(numbers.begin(), numbers.end());
    return true;
}

/**
 * A list of numbers.
 */
bool Call::input(int index, const char *name, std::vector<double> *out) {
    if (!numberList(_ctx, argument(index), out)) {
        return refuse(index, name, "a list of numbers");
    }

    return true;
}

/**
 * A list of { x, y }.
 */
bool Call::input(int index, const char *name, std::vector<cv::Point> *out) {
    std::vector<JSValue> items;
    bool fits = itemsOf(_ctx, argument(index), &items);

    for (JSValue item : items) {
        double numbers[2];
        int whole[2];
        fits = fits && numbersOf(_ctx, item, POINT_NAMES, 2, numbers) && intsOf(numbers, 2, whole);
        if (fits) {
            out->push_back(cv::Point(whole[0], whole[1]));
        }
    }

    freeAll(_ctx, &items);
    return fits || refuse(index, name, "a list of { x, y } of integers");
}

/**
 * A list of { x, y }.
 */
bool Call::input(int index, const char *name, std::vector<cv::Point2f> *out) {
    std::vector<JSValue> items;
    bool fits = itemsOf(_ctx, argument(index), &items);

    for (JSValue item : items) {
        double numbers[2];
        fits = fits && numbersOf(_ctx, item, POINT_NAMES, 2, numbers);
        if (fits) {
            out->push_back(cv::Point2f((float)numbers[0], (float)numbers[1]));
        }
    }

    freeAll(_ctx, &items);
    return fits || refuse(index, name, "a list of { x, y }");
}

/**
 * A list of { x, y, width, height }.
 */
bool Call::input(int index, const char *name, std::vector<cv::Rect> *out) {
    std::vector<JSValue> items;
    bool fits = itemsOf(_ctx, argument(index), &items);

    for (JSValue item : items) {
        double numbers[4];
        int whole[4];
        fits = fits && numbersOf(_ctx, item, RECT_NAMES, 4, numbers) && intsOf(numbers, 4, whole);
        if (fits) {
            out->push_back(cv::Rect(whole[0], whole[1], whole[2], whole[3]));
        }
    }

    freeAll(_ctx, &items);
    return fits || refuse(index, name, "a list of { x, y, width, height } of integers");
}

/**
 * A list of strings.
 */
bool Call::input(int index, const char *name, std::vector<std::string> *out) {
    std::vector<JSValue> items;
    bool fits = itemsOf(_ctx, argument(index), &items);

    for (JSValue item : items) {
        std::string text;
        fits = fits && textOf(_ctx, item, &text);
        if (fits) {
            out->push_back(text);
        }
    }

    freeAll(_ctx, &items);
    return fits || refuse(index, name, "a list of strings without \\0");
}

/**
 * The NDArray given, as a Mat over its memory (the allocator of NDArrays
 * if OpenCV makes it again), or an empty Mat of that allocator; null and
 * undefined are not given.
 */
bool Call::output(int index, const char *name, cv::Mat *out) {
    out->allocator = ndarrayAllocator();
    JSValueConst value = argument(index);
    bool isGiven = given(index) && !JS_IsNull(value);
    if (!isGiven) {
        return true;
    }

    // an NDArray whose numbers a Mat holds as they are
    const nd::View *array = (const nd::View *)qjsfxGetHost()->ndarrayOf(value);
    bool fits = array != nullptr && matOfArray(array, true, out);
    if (!fits) {
        return refuse(index, name, "an NDArray whose numbers are side by side, to receive a result (not a channel)");
    }

    out->allocator = ndarrayAllocator();
    return true;
}

// ### Results ##################################################################

/**
 * 1. the NDArray given, when the result was written into its memory;
 * 2. its shape: the Mat's sizes, then its channels when more than one;
 * 3. the Mat's block when it is an NDArray's, else a copy.
 */
JSValue Call::value(const cv::Mat &mat, int given) {
    if (mat.empty()) {
        return JS_NULL;
    }

    // the NDArray given, written in place
    if (given >= 0 && given < _count) {
        const nd::View *array = (const nd::View *)qjsfxGetHost()->ndarrayOf(_values[given]);
        bool inPlace = array != nullptr && nd::firstNumber(array) == mat.data;
        if (inPlace) {
            return JS_DupValue(_ctx, _values[given]);
        }
    }

    // its type and shape
    nd::DType dtype = nd::DType::Uint8;
    if (!dtypeOf(mat.depth(), &dtype)) {
        js::fail<js::TypeError>("cv.%s: a result of a depth an NDArray has not (%d)", _function, mat.depth());
        return JS_EXCEPTION;
    }

    nd::View view = {};
    view.dtype = dtype;
    view.ndim = mat.dims;

    for (int i = 0; i < mat.dims; i++) {
        view.shape[i] = mat.size[i];
        view.strides[i] = (int64_t)mat.step[i];
    }

    int channels = mat.channels();
    if (channels > 1) {
        view.shape[view.ndim] = channels;
        view.strides[view.ndim] = (int64_t)mat.elemSize1();
        view.ndim++;
    }

    // its memory: the block of an NDArray, else a copy
    bool isBlock = mat.u != nullptr && mat.u->currAllocator == ndarrayAllocator() && mat.u->userdata != nullptr;
    if (isBlock) {
        view.block = (nd::Block *)mat.u->userdata;
        view.offset = (size_t)(mat.data - view.block->data);
        nd::retain(view.block);
    } else {
        nd::View copy;
        nd::makeArray(&copy, dtype, view.ndim, view.shape);
        cv::Mat target(mat.dims, mat.size.p, mat.type(), nd::firstNumber(&copy));
        mat.copyTo(target);
        view = copy;
    }

    return qjsfxGetHost()->newNDArray(_ctx, &view);
}

/**
 * A list of NDArrays.
 */
JSValue Call::value(const std::vector<cv::Mat> &mats) {
    JSValue array = JS_NewArray(_ctx);

    for (size_t i = 0; i < mats.size(); i++) {
        JS_SetPropertyUint32(_ctx, array, (uint32_t)i, value(mats[i]));
    }

    return array;
}

JSValue Call::value(int number) {
    return JS_NewInt32(_ctx, number);
}

JSValue Call::value(double number) {
    return JS_NewFloat64(_ctx, number);
}

JSValue Call::value(float number) {
    return JS_NewFloat64(_ctx, number);
}

JSValue Call::value(bool flag) {
    return JS_NewBool(_ctx, flag);
}

JSValue Call::value(int64_t number) {
    return JS_NewInt64(_ctx, number);
}

JSValue Call::value(size_t number) {
    return JS_NewFloat64(_ctx, (double)number);
}

JSValue Call::value(const std::string &text) {
    return JS_NewStringLen(_ctx, text.data(), text.size());
}

JSValue Call::value(const cv::Size &size) {
    double numbers[2] = { (double)size.width, (double)size.height };
    return objectOf(_ctx, SIZE_NAMES, numbers, 2);
}

JSValue Call::value(const cv::Size2f &size) {
    double numbers[2] = { size.width, size.height };
    return objectOf(_ctx, SIZE_NAMES, numbers, 2);
}

JSValue Call::value(const cv::Point &point) {
    double numbers[2] = { (double)point.x, (double)point.y };
    return objectOf(_ctx, POINT_NAMES, numbers, 2);
}

JSValue Call::value(const cv::Point2f &point) {
    double numbers[2] = { point.x, point.y };
    return objectOf(_ctx, POINT_NAMES, numbers, 2);
}

JSValue Call::value(const cv::Point2d &point) {
    double numbers[2] = { point.x, point.y };
    return objectOf(_ctx, POINT_NAMES, numbers, 2);
}

JSValue Call::value(const cv::Rect &rect) {
    double numbers[4] = { (double)rect.x, (double)rect.y, (double)rect.width, (double)rect.height };
    return objectOf(_ctx, RECT_NAMES, numbers, 4);
}

JSValue Call::value(const cv::Rect2f &rect) {
    double numbers[4] = { rect.x, rect.y, rect.width, rect.height };
    return objectOf(_ctx, RECT_NAMES, numbers, 4);
}

JSValue Call::value(const cv::Rect2d &rect) {
    double numbers[4] = { rect.x, rect.y, rect.width, rect.height };
    return objectOf(_ctx, RECT_NAMES, numbers, 4);
}

JSValue Call::value(const cv::Scalar &scalar) {
    return arrayOfNumbers(_ctx, scalar.val, 4);
}

JSValue Call::value(const cv::RotatedRect &rect) {
    JSValue object = JS_NewObject(_ctx);
    JS_SetPropertyStr(_ctx, object, "center", value(rect.center));
    JS_SetPropertyStr(_ctx, object, "size", value(rect.size));
    JS_SetPropertyStr(_ctx, object, "angle", JS_NewFloat64(_ctx, rect.angle));
    return object;
}

JSValue Call::value(const cv::TermCriteria &criteria) {
    double numbers[3] = { (double)criteria.type, (double)criteria.maxCount, criteria.epsilon };
    return objectOf(_ctx, CRITERIA_NAMES, numbers, 3);
}

JSValue Call::value(const cv::Moments &moments) {
    double numbers[24] = {
        moments.m00, moments.m10, moments.m01, moments.m20, moments.m11, moments.m02,
        moments.m30, moments.m21, moments.m12, moments.m03,
        moments.mu20, moments.mu11, moments.mu02, moments.mu30, moments.mu21, moments.mu12, moments.mu03,
        moments.nu20, moments.nu11, moments.nu02, moments.nu30, moments.nu21, moments.nu12, moments.nu03,
    };
    return objectOf(_ctx, MOMENT_NAMES, numbers, 24);
}

JSValue Call::value(const std::vector<int> &numbers) {
    std::vector<double> doubles(numbers.begin(), numbers.end());
    return arrayOfNumbers(_ctx, doubles.data(), doubles.size());
}

JSValue Call::value(const std::vector<float> &numbers) {
    std::vector<double> doubles(numbers.begin(), numbers.end());
    return arrayOfNumbers(_ctx, doubles.data(), doubles.size());
}

JSValue Call::value(const std::vector<double> &numbers) {
    return arrayOfNumbers(_ctx, numbers.data(), numbers.size());
}

JSValue Call::value(const std::vector<cv::Point> &points) {
    JSValue array = JS_NewArray(_ctx);

    for (size_t i = 0; i < points.size(); i++) {
        JS_SetPropertyUint32(_ctx, array, (uint32_t)i, value(points[i]));
    }

    return array;
}

JSValue Call::value(const std::vector<cv::Point2f> &points) {
    JSValue array = JS_NewArray(_ctx);

    for (size_t i = 0; i < points.size(); i++) {
        JS_SetPropertyUint32(_ctx, array, (uint32_t)i, value(points[i]));
    }

    return array;
}

JSValue Call::value(const std::vector<cv::Rect> &rects) {
    JSValue array = JS_NewArray(_ctx);

    for (size_t i = 0; i < rects.size(); i++) {
        JS_SetPropertyUint32(_ctx, array, (uint32_t)i, value(rects[i]));
    }

    return array;
}

JSValue Call::value(const std::vector<std::string> &texts) {
    JSValue array = JS_NewArray(_ctx);

    for (size_t i = 0; i < texts.size(); i++) {
        JS_SetPropertyUint32(_ctx, array, (uint32_t)i, value(texts[i]));
    }

    return array;
}

/**
 * 1. a value that failed: every value freed, undefined;
 * 2. none, one, or several in an array.
 */
js::Value Call::results(std::initializer_list<JSValue> values) {
    // a value that failed
    bool failed = false;
    for (JSValue item : values) {
        failed = failed || JS_IsException(item);
    }

    if (failed) {
        for (JSValue item : values) {
            JS_FreeValue(_ctx, item);
        }

        js::detail::markPendingException();
        return js::Value();
    }

    // none, one, several
    if (values.size() == 0) {
        return js::Value();
    }

    if (values.size() == 1) {
        return js::Value(_ctx, *values.begin());
    }

    JSValue array = JS_NewArray(_ctx);
    uint32_t index = 0;

    for (JSValue item : values) {
        JS_SetPropertyUint32(_ctx, array, index, item);
        index++;
    }

    return js::Value(_ctx, array);
}

/**
 * "cv.<function>: <reason>; expected:\n  <signatures>".
 */
js::Value Call::refused(const char *signatures) {
    const char *reason = _reason.empty() ? "wrong arguments" : _reason.c_str();
    return js::fail<js::TypeError>("cv.%s: %s; expected:\n%s", _function, reason, signatures);
}


// ### Guards ###################################################################

/**
 * The flag FileStorage_MEMORY, else an Error.
 */
bool fileStorageInMemory(Call *, int flags) {
    bool isInMemory = (flags & cv::FileStorage::MEMORY) != 0;
    if (!isInMemory) {
        js::fail("cv.FileStorage: in memory only (FileStorage_MEMORY): files go through sys/fs");
    }

    return isInMemory;
}

} // namespace cvjs
