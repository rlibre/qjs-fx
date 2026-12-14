#          _          __
#  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
# / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
# \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
#    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)

# The declarations OpenCV marks for its bindings (CV_EXPORTS_W, CV_WRAP...),
# read from its headers by OpenCV's own parser (modules/python/src2/
# hdr_parser.py, the one cv2 is generated with), written as JSON for the
# generator of the plugin opencv (tools/opencv/generate.js).
#
#   python -I tools/opencv/parse_headers.py <opencv source folder> <output.json> <module>...
#   python -I tools/opencv/parse_headers.py 3rdparty/opencv-src/opencv-4.14.0 temp/opencv-decls.json core imgproc
#
# The headers of each module are those cv2 reads: the public headers of its
# include folder, without those its CMake leaves out
# (modules/python/bindings/CMakeLists.txt). The JSON:
#   { "opencv": "<folder>", "modules": [...],
#     "headers": [ { "file": "<path from the module>", "module": "core",
#                    "decls": [ <hdr_parser's declarations, as it gives them> ] } ] }
# A declaration of hdr_parser is [name, return type, modifiers, arguments,
# original return type, documentation]; an argument [type, name, default,
# modifiers] (see hdr_parser.py).
import json
import os
import re
import sys

# The headers cv2's CMake leaves out, as regular expressions on their path
# with '/' separators (modules/python/bindings/CMakeLists.txt, "ocv_list_filterout").
LEFT_OUT = [
    r"\.h$",
    r"core/fast_math\.hpp$",
    r"/cuda/",
    r"/hal/",
    r"/opencl/",
    r"utils/trace\.hpp$",
    r"\.inl\.h",
    r"_inl\.h",
    r"\.details\.h",
    r"\.private\.h",
    r"/private\.h",
    r"/legacy/",
    r"/detail/",
]


def version_of(source):
    """OpenCV's version, (major, minor, patch), read from core/version.hpp."""
    path = os.path.join(source, "modules", "core", "include", "opencv2", "core", "version.hpp")
    with open(path, encoding="utf-8") as file:
        text = file.read()

    numbers = []
    for part in ("MAJOR", "MINOR", "REVISION"):
        found = re.search(r"#define\s+CV_VERSION_" + part + r"\s+(\d+)", text)
        numbers.append(int(found.group(1)))

    return tuple(numbers)


def preprocessor_definitions(source, modules):
    """The macros the parser evaluates the #if of the headers with: those
    cv2's CMake gives it (cmake/OpenCVBindingsPreprocessorDefinitions.cmake),
    for this build (no Eigen, no LAPACK)."""
    major, minor, patch = version_of(source)
    definitions = {
        "CV_VERSION_MAJOR": major,
        "CV_VERSION_MINOR": minor,
        "CV_VERSION_PATCH": patch,
        "OPENCV_ABI_COMPATIBILITY": major * 100,
        "EIGEN_WORLD_VERSION": 0,
        "EIGEN_MAJOR_VERSION": 0,
        "EIGEN_MINOR_VERSION": 0,
        "OPENCV_HAVE_FILESYSTEM_SUPPORT": 1,
        "OPENCV_BINDINGS_PARSER": 1,
        # details that change nothing of the bindings (as in cv2's CMake)
        "CV_ENABLE_UNROLLED": 0,
        "CV__EXCEPTION_PTR": 0,
        "CV_NEON": 0,
        "TBB_INTERFACE_VERSION": 0,
        "CV_SSE2": 0,
        "CV_VSX": 0,
        "OPENCV_SUPPORTS_FP_DENORMALS_HINT": 0,
        "CV_LOG_STRIP_LEVEL": 0,
        "CV_LOG_LEVEL_SILENT": 0,
        "CV_LOG_LEVEL_FATAL": 1,
        "CV_LOG_LEVEL_ERROR": 2,
        "CV_LOG_LEVEL_WARN": 3,
        "CV_LOG_LEVEL_INFO": 4,
        "CV_LOG_LEVEL_DEBUG": 5,
        "CV_LOG_LEVEL_VERBOSE": 6,
        "CERES_FOUND": 0,
    }

    for module in modules:
        definitions["HAVE_OPENCV_" + module.upper()] = 1

    return definitions


def module_headers(source, module):
    """The public headers of 'module' cv2 reads, sorted (paths from the
    module's include folder, '/' separators)."""
    include = os.path.join(source, "modules", module, "include")
    headers = []

    for folder, _, names in os.walk(include):
        for name in names:
            path = os.path.join(folder, name).replace("\\", "/")
            is_header = name.endswith(".hpp")
            is_left_out = any(re.search(pattern, path) for pattern in LEFT_OUT)
            if is_header and not is_left_out:
                headers.append(path)

    return sorted(headers)


def main(arguments):
    """Parses the headers of the modules, writes the JSON."""
    # the command line
    if len(arguments) < 3:
        print("usage: parse_headers.py <opencv source folder> <output.json> <module>...", file=sys.stderr)
        return 2

    source, output, modules = arguments[0], arguments[1], arguments[2:]

    # OpenCV's parser, from its sources
    sys.path.insert(0, os.path.join(source, "modules", "python", "src2"))
    import hdr_parser

    # each header of each module, its declarations
    parser = hdr_parser.CppHeaderParser(generate_umat_decls=False, generate_gpumat_decls=False,
                                        preprocessor_definitions=preprocessor_definitions(source, modules))
    headers = []

    for module in modules:
        include = os.path.join(source, "modules", module, "include").replace("\\", "/")
        for path in module_headers(source, module):
            decls = parser.parse(path)
            if decls:
                headers.append({"file": path[len(include) + 1:], "module": module, "decls": decls})

    # written, with what it covers
    result = {"opencv": os.path.basename(os.path.normpath(source)), "modules": modules, "headers": headers}
    with open(output, "w", encoding="utf-8") as file:
        json.dump(result, file, indent=1)

    count = sum(len(header["decls"]) for header in headers)
    print(f"{count} declarations from {len(headers)} headers -> {output}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
