/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Written by tools/opencv/generate.js from OpenCV's headers: do not edit.

/**
 * OpenCV 4 (core, imgproc) with the API of its module for Python (cv2): the
 * same functions, arguments and constants. Images and matrices are NDArrays
 * of qjsfx/ndarray. See doc/guide/opencv.md.
 *
 * @module plugin/opencv
 */
declare module "plugin/opencv" {
    import { NDArray } from "qjsfx/ndarray";
    export { NDArray };

    /** A size, pixels. */
    interface Size { width: number; height: number; }
    /** A point. */
    interface Point { x: number; y: number; }
    /** A rectangle. */
    interface Rect { x: number; y: number; width: number; height: number; }
    /** A rotated rectangle: its center, its size, its angle in degrees. */
    interface RotatedRect { center: Point; size: Size; angle: number; }
    /** When an iterative algorithm stops. */
    interface TermCriteria { type: number; maxCount: number; epsilon: number; }
    /** A number, or up to 4 numbers (a color: red, green, blue, alpha in qjsfx's order). */
    type Scalar = number | number[];
    /** The moments of a shape (cv.moments). */
    type Moments = Record<"m00" | "m10" | "m01" | "m20" | "m11" | "m02" | "m30" | "m21" | "m12" | "m03" | "mu20" | "mu11" | "mu02" | "mu30" | "mu21" | "mu12" | "mu03" | "nu20" | "nu11" | "nu02" | "nu30" | "nu21" | "nu12" | "nu03", number>;

    const SORT_EVERY_ROW: number;
    const SORT_EVERY_COLUMN: number;
    const SORT_ASCENDING: number;
    const SORT_DESCENDING: number;
    const COVAR_SCRAMBLED: number;
    const COVAR_NORMAL: number;
    const COVAR_USE_AVG: number;
    const COVAR_SCALE: number;
    const COVAR_ROWS: number;
    const COVAR_COLS: number;
    const REDUCE_SUM: number;
    const REDUCE_AVG: number;
    const REDUCE_MAX: number;
    const REDUCE_MIN: number;
    const REDUCE_SUM2: number;
    const ROTATE_90_CLOCKWISE: number;
    const ROTATE_180: number;
    const ROTATE_90_COUNTERCLOCKWISE: number;
    const PCA_DATA_AS_ROW: number;
    const PCA_DATA_AS_COL: number;
    const PCA_USE_AVG: number;
    const SVD_MODIFY_A: number;
    const SVD_NO_UV: number;
    const SVD_FULL_UV: number;
    const RNG_UNIFORM: number;
    const RNG_NORMAL: number;
    const KMEANS_RANDOM_CENTERS: number;
    const KMEANS_PP_CENTERS: number;
    const KMEANS_USE_INITIAL_LABELS: number;
    const DECOMP_LU: number;
    const DECOMP_SVD: number;
    const DECOMP_EIG: number;
    const DECOMP_CHOLESKY: number;
    const DECOMP_QR: number;
    const DECOMP_NORMAL: number;
    const NORM_INF: number;
    const NORM_L1: number;
    const NORM_L2: number;
    const NORM_L2SQR: number;
    const NORM_HAMMING: number;
    const NORM_HAMMING2: number;
    const NORM_TYPE_MASK: number;
    const NORM_RELATIVE: number;
    const NORM_MINMAX: number;
    const CMP_EQ: number;
    const CMP_GT: number;
    const CMP_GE: number;
    const CMP_LT: number;
    const CMP_LE: number;
    const CMP_NE: number;
    const GEMM_1_T: number;
    const GEMM_2_T: number;
    const GEMM_3_T: number;
    const DFT_INVERSE: number;
    const DFT_SCALE: number;
    const DFT_ROWS: number;
    const DFT_COMPLEX_OUTPUT: number;
    const DFT_REAL_OUTPUT: number;
    const DFT_COMPLEX_INPUT: number;
    const DCT_INVERSE: number;
    const DCT_ROWS: number;
    const BORDER_CONSTANT: number;
    const BORDER_REPLICATE: number;
    const BORDER_REFLECT: number;
    const BORDER_WRAP: number;
    const BORDER_REFLECT_101: number;
    const BORDER_TRANSPARENT: number;
    const BORDER_REFLECT101: number;
    const BORDER_DEFAULT: number;
    const BORDER_ISOLATED: number;
    const FileStorage_READ: number;
    const FileStorage_WRITE: number;
    const FileStorage_APPEND: number;
    const FileStorage_MEMORY: number;
    const FileStorage_FORMAT_MASK: number;
    const FileStorage_FORMAT_AUTO: number;
    const FileStorage_FORMAT_XML: number;
    const FileStorage_FORMAT_YAML: number;
    const FileStorage_FORMAT_JSON: number;
    const FileStorage_BASE64: number;
    const FileStorage_WRITE_BASE64: number;
    const FileStorage_UNDEFINED: number;
    const FileStorage_VALUE_EXPECTED: number;
    const FileStorage_NAME_EXPECTED: number;
    const FileStorage_INSIDE_MAP: number;
    const FileNode_NONE: number;
    const FileNode_INT: number;
    const FileNode_REAL: number;
    const FileNode_FLOAT: number;
    const FileNode_STR: number;
    const FileNode_STRING: number;
    const FileNode_SEQ: number;
    const FileNode_MAP: number;
    const FileNode_TYPE_MASK: number;
    const FileNode_FLOW: number;
    const FileNode_UNIFORM: number;
    const FileNode_EMPTY: number;
    const FileNode_NAMED: number;
    const TermCriteria_COUNT: number;
    const TermCriteria_MAX_ITER: number;
    const TermCriteria_EPS: number;
    const ALGO_HINT_DEFAULT: number;
    const ALGO_HINT_ACCURATE: number;
    const ALGO_HINT_APPROX: number;
    const FILTER_SCHARR: number;
    const MORPH_ERODE: number;
    const MORPH_DILATE: number;
    const MORPH_OPEN: number;
    const MORPH_CLOSE: number;
    const MORPH_GRADIENT: number;
    const MORPH_TOPHAT: number;
    const MORPH_BLACKHAT: number;
    const MORPH_HITMISS: number;
    const MORPH_RECT: number;
    const MORPH_CROSS: number;
    const MORPH_ELLIPSE: number;
    const MORPH_DIAMOND: number;
    const INTER_NEAREST: number;
    const INTER_LINEAR: number;
    const INTER_CUBIC: number;
    const INTER_AREA: number;
    const INTER_LANCZOS4: number;
    const INTER_LINEAR_EXACT: number;
    const INTER_NEAREST_EXACT: number;
    const INTER_MAX: number;
    const WARP_FILL_OUTLIERS: number;
    const WARP_INVERSE_MAP: number;
    const WARP_RELATIVE_MAP: number;
    const WARP_POLAR_LINEAR: number;
    const WARP_POLAR_LOG: number;
    const INTER_BITS: number;
    const INTER_BITS2: number;
    const INTER_TAB_SIZE: number;
    const INTER_TAB_SIZE2: number;
    const DIST_USER: number;
    const DIST_L1: number;
    const DIST_L2: number;
    const DIST_C: number;
    const DIST_L12: number;
    const DIST_FAIR: number;
    const DIST_WELSCH: number;
    const DIST_HUBER: number;
    const DIST_MASK_3: number;
    const DIST_MASK_5: number;
    const DIST_MASK_PRECISE: number;
    const THRESH_BINARY: number;
    const THRESH_BINARY_INV: number;
    const THRESH_TRUNC: number;
    const THRESH_TOZERO: number;
    const THRESH_TOZERO_INV: number;
    const THRESH_MASK: number;
    const THRESH_OTSU: number;
    const THRESH_TRIANGLE: number;
    const THRESH_DRYRUN: number;
    const ADAPTIVE_THRESH_MEAN_C: number;
    const ADAPTIVE_THRESH_GAUSSIAN_C: number;
    const GC_BGD: number;
    const GC_FGD: number;
    const GC_PR_BGD: number;
    const GC_PR_FGD: number;
    const GC_INIT_WITH_RECT: number;
    const GC_INIT_WITH_MASK: number;
    const GC_EVAL: number;
    const GC_EVAL_FREEZE_MODEL: number;
    const DIST_LABEL_CCOMP: number;
    const DIST_LABEL_PIXEL: number;
    const FLOODFILL_FIXED_RANGE: number;
    const FLOODFILL_MASK_ONLY: number;
    const CC_STAT_LEFT: number;
    const CC_STAT_TOP: number;
    const CC_STAT_WIDTH: number;
    const CC_STAT_HEIGHT: number;
    const CC_STAT_AREA: number;
    const CC_STAT_MAX: number;
    const CCL_DEFAULT: number;
    const CCL_WU: number;
    const CCL_GRANA: number;
    const CCL_BOLELLI: number;
    const CCL_SAUF: number;
    const CCL_BBDT: number;
    const CCL_SPAGHETTI: number;
    const RETR_EXTERNAL: number;
    const RETR_LIST: number;
    const RETR_CCOMP: number;
    const RETR_TREE: number;
    const RETR_FLOODFILL: number;
    const CHAIN_APPROX_NONE: number;
    const CHAIN_APPROX_SIMPLE: number;
    const CHAIN_APPROX_TC89_L1: number;
    const CHAIN_APPROX_TC89_KCOS: number;
    const CONTOURS_MATCH_I1: number;
    const CONTOURS_MATCH_I2: number;
    const CONTOURS_MATCH_I3: number;
    const HOUGH_STANDARD: number;
    const HOUGH_PROBABILISTIC: number;
    const HOUGH_MULTI_SCALE: number;
    const HOUGH_GRADIENT: number;
    const HOUGH_GRADIENT_ALT: number;
    const LSD_REFINE_NONE: number;
    const LSD_REFINE_STD: number;
    const LSD_REFINE_ADV: number;
    const HISTCMP_CORREL: number;
    const HISTCMP_CHISQR: number;
    const HISTCMP_INTERSECT: number;
    const HISTCMP_BHATTACHARYYA: number;
    const HISTCMP_HELLINGER: number;
    const HISTCMP_CHISQR_ALT: number;
    const HISTCMP_KL_DIV: number;
    const COLOR_BGR2BGRA: number;
    const COLOR_RGB2RGBA: number;
    const COLOR_BGRA2BGR: number;
    const COLOR_RGBA2RGB: number;
    const COLOR_BGR2RGBA: number;
    const COLOR_RGB2BGRA: number;
    const COLOR_RGBA2BGR: number;
    const COLOR_BGRA2RGB: number;
    const COLOR_BGR2RGB: number;
    const COLOR_RGB2BGR: number;
    const COLOR_BGRA2RGBA: number;
    const COLOR_RGBA2BGRA: number;
    const COLOR_BGR2GRAY: number;
    const COLOR_RGB2GRAY: number;
    const COLOR_GRAY2BGR: number;
    const COLOR_GRAY2RGB: number;
    const COLOR_GRAY2BGRA: number;
    const COLOR_GRAY2RGBA: number;
    const COLOR_BGRA2GRAY: number;
    const COLOR_RGBA2GRAY: number;
    const COLOR_BGR2BGR565: number;
    const COLOR_RGB2BGR565: number;
    const COLOR_BGR5652BGR: number;
    const COLOR_BGR5652RGB: number;
    const COLOR_BGRA2BGR565: number;
    const COLOR_RGBA2BGR565: number;
    const COLOR_BGR5652BGRA: number;
    const COLOR_BGR5652RGBA: number;
    const COLOR_GRAY2BGR565: number;
    const COLOR_BGR5652GRAY: number;
    const COLOR_BGR2BGR555: number;
    const COLOR_RGB2BGR555: number;
    const COLOR_BGR5552BGR: number;
    const COLOR_BGR5552RGB: number;
    const COLOR_BGRA2BGR555: number;
    const COLOR_RGBA2BGR555: number;
    const COLOR_BGR5552BGRA: number;
    const COLOR_BGR5552RGBA: number;
    const COLOR_GRAY2BGR555: number;
    const COLOR_BGR5552GRAY: number;
    const COLOR_BGR2XYZ: number;
    const COLOR_RGB2XYZ: number;
    const COLOR_XYZ2BGR: number;
    const COLOR_XYZ2RGB: number;
    const COLOR_BGR2YCrCb: number;
    const COLOR_RGB2YCrCb: number;
    const COLOR_YCrCb2BGR: number;
    const COLOR_YCrCb2RGB: number;
    const COLOR_BGR2HSV: number;
    const COLOR_RGB2HSV: number;
    const COLOR_BGR2Lab: number;
    const COLOR_RGB2Lab: number;
    const COLOR_BGR2Luv: number;
    const COLOR_RGB2Luv: number;
    const COLOR_BGR2HLS: number;
    const COLOR_RGB2HLS: number;
    const COLOR_HSV2BGR: number;
    const COLOR_HSV2RGB: number;
    const COLOR_Lab2BGR: number;
    const COLOR_Lab2RGB: number;
    const COLOR_Luv2BGR: number;
    const COLOR_Luv2RGB: number;
    const COLOR_HLS2BGR: number;
    const COLOR_HLS2RGB: number;
    const COLOR_BGR2HSV_FULL: number;
    const COLOR_RGB2HSV_FULL: number;
    const COLOR_BGR2HLS_FULL: number;
    const COLOR_RGB2HLS_FULL: number;
    const COLOR_HSV2BGR_FULL: number;
    const COLOR_HSV2RGB_FULL: number;
    const COLOR_HLS2BGR_FULL: number;
    const COLOR_HLS2RGB_FULL: number;
    const COLOR_LBGR2Lab: number;
    const COLOR_LRGB2Lab: number;
    const COLOR_LBGR2Luv: number;
    const COLOR_LRGB2Luv: number;
    const COLOR_Lab2LBGR: number;
    const COLOR_Lab2LRGB: number;
    const COLOR_Luv2LBGR: number;
    const COLOR_Luv2LRGB: number;
    const COLOR_BGR2YUV: number;
    const COLOR_RGB2YUV: number;
    const COLOR_YUV2BGR: number;
    const COLOR_YUV2RGB: number;
    const COLOR_YUV2RGB_NV12: number;
    const COLOR_YUV2BGR_NV12: number;
    const COLOR_YUV2RGB_NV21: number;
    const COLOR_YUV2BGR_NV21: number;
    const COLOR_YUV420sp2RGB: number;
    const COLOR_YUV420sp2BGR: number;
    const COLOR_YUV2RGBA_NV12: number;
    const COLOR_YUV2BGRA_NV12: number;
    const COLOR_YUV2RGBA_NV21: number;
    const COLOR_YUV2BGRA_NV21: number;
    const COLOR_YUV420sp2RGBA: number;
    const COLOR_YUV420sp2BGRA: number;
    const COLOR_YUV2RGB_YV12: number;
    const COLOR_YUV2BGR_YV12: number;
    const COLOR_YUV2RGB_IYUV: number;
    const COLOR_YUV2BGR_IYUV: number;
    const COLOR_YUV2RGB_I420: number;
    const COLOR_YUV2BGR_I420: number;
    const COLOR_YUV420p2RGB: number;
    const COLOR_YUV420p2BGR: number;
    const COLOR_YUV2RGBA_YV12: number;
    const COLOR_YUV2BGRA_YV12: number;
    const COLOR_YUV2RGBA_IYUV: number;
    const COLOR_YUV2BGRA_IYUV: number;
    const COLOR_YUV2RGBA_I420: number;
    const COLOR_YUV2BGRA_I420: number;
    const COLOR_YUV420p2RGBA: number;
    const COLOR_YUV420p2BGRA: number;
    const COLOR_YUV2GRAY_420: number;
    const COLOR_YUV2GRAY_NV21: number;
    const COLOR_YUV2GRAY_NV12: number;
    const COLOR_YUV2GRAY_YV12: number;
    const COLOR_YUV2GRAY_IYUV: number;
    const COLOR_YUV2GRAY_I420: number;
    const COLOR_YUV420sp2GRAY: number;
    const COLOR_YUV420p2GRAY: number;
    const COLOR_YUV2RGB_UYVY: number;
    const COLOR_YUV2BGR_UYVY: number;
    const COLOR_YUV2RGB_Y422: number;
    const COLOR_YUV2BGR_Y422: number;
    const COLOR_YUV2RGB_UYNV: number;
    const COLOR_YUV2BGR_UYNV: number;
    const COLOR_YUV2RGBA_UYVY: number;
    const COLOR_YUV2BGRA_UYVY: number;
    const COLOR_YUV2RGBA_Y422: number;
    const COLOR_YUV2BGRA_Y422: number;
    const COLOR_YUV2RGBA_UYNV: number;
    const COLOR_YUV2BGRA_UYNV: number;
    const COLOR_YUV2RGB_YUY2: number;
    const COLOR_YUV2BGR_YUY2: number;
    const COLOR_YUV2RGB_YVYU: number;
    const COLOR_YUV2BGR_YVYU: number;
    const COLOR_YUV2RGB_YUYV: number;
    const COLOR_YUV2BGR_YUYV: number;
    const COLOR_YUV2RGB_YUNV: number;
    const COLOR_YUV2BGR_YUNV: number;
    const COLOR_YUV2RGBA_YUY2: number;
    const COLOR_YUV2BGRA_YUY2: number;
    const COLOR_YUV2RGBA_YVYU: number;
    const COLOR_YUV2BGRA_YVYU: number;
    const COLOR_YUV2RGBA_YUYV: number;
    const COLOR_YUV2BGRA_YUYV: number;
    const COLOR_YUV2RGBA_YUNV: number;
    const COLOR_YUV2BGRA_YUNV: number;
    const COLOR_YUV2GRAY_UYVY: number;
    const COLOR_YUV2GRAY_YUY2: number;
    const COLOR_YUV2GRAY_Y422: number;
    const COLOR_YUV2GRAY_UYNV: number;
    const COLOR_YUV2GRAY_YVYU: number;
    const COLOR_YUV2GRAY_YUYV: number;
    const COLOR_YUV2GRAY_YUNV: number;
    const COLOR_RGBA2mRGBA: number;
    const COLOR_mRGBA2RGBA: number;
    const COLOR_RGB2YUV_I420: number;
    const COLOR_BGR2YUV_I420: number;
    const COLOR_RGB2YUV_IYUV: number;
    const COLOR_BGR2YUV_IYUV: number;
    const COLOR_RGBA2YUV_I420: number;
    const COLOR_BGRA2YUV_I420: number;
    const COLOR_RGBA2YUV_IYUV: number;
    const COLOR_BGRA2YUV_IYUV: number;
    const COLOR_RGB2YUV_YV12: number;
    const COLOR_BGR2YUV_YV12: number;
    const COLOR_RGBA2YUV_YV12: number;
    const COLOR_BGRA2YUV_YV12: number;
    const COLOR_BayerBG2BGR: number;
    const COLOR_BayerGB2BGR: number;
    const COLOR_BayerRG2BGR: number;
    const COLOR_BayerGR2BGR: number;
    const COLOR_BayerRGGB2BGR: number;
    const COLOR_BayerGRBG2BGR: number;
    const COLOR_BayerBGGR2BGR: number;
    const COLOR_BayerGBRG2BGR: number;
    const COLOR_BayerRGGB2RGB: number;
    const COLOR_BayerGRBG2RGB: number;
    const COLOR_BayerBGGR2RGB: number;
    const COLOR_BayerGBRG2RGB: number;
    const COLOR_BayerBG2RGB: number;
    const COLOR_BayerGB2RGB: number;
    const COLOR_BayerRG2RGB: number;
    const COLOR_BayerGR2RGB: number;
    const COLOR_BayerBG2GRAY: number;
    const COLOR_BayerGB2GRAY: number;
    const COLOR_BayerRG2GRAY: number;
    const COLOR_BayerGR2GRAY: number;
    const COLOR_BayerRGGB2GRAY: number;
    const COLOR_BayerGRBG2GRAY: number;
    const COLOR_BayerBGGR2GRAY: number;
    const COLOR_BayerGBRG2GRAY: number;
    const COLOR_BayerBG2BGR_VNG: number;
    const COLOR_BayerGB2BGR_VNG: number;
    const COLOR_BayerRG2BGR_VNG: number;
    const COLOR_BayerGR2BGR_VNG: number;
    const COLOR_BayerRGGB2BGR_VNG: number;
    const COLOR_BayerGRBG2BGR_VNG: number;
    const COLOR_BayerBGGR2BGR_VNG: number;
    const COLOR_BayerGBRG2BGR_VNG: number;
    const COLOR_BayerRGGB2RGB_VNG: number;
    const COLOR_BayerGRBG2RGB_VNG: number;
    const COLOR_BayerBGGR2RGB_VNG: number;
    const COLOR_BayerGBRG2RGB_VNG: number;
    const COLOR_BayerBG2RGB_VNG: number;
    const COLOR_BayerGB2RGB_VNG: number;
    const COLOR_BayerRG2RGB_VNG: number;
    const COLOR_BayerGR2RGB_VNG: number;
    const COLOR_BayerBG2BGR_EA: number;
    const COLOR_BayerGB2BGR_EA: number;
    const COLOR_BayerRG2BGR_EA: number;
    const COLOR_BayerGR2BGR_EA: number;
    const COLOR_BayerRGGB2BGR_EA: number;
    const COLOR_BayerGRBG2BGR_EA: number;
    const COLOR_BayerBGGR2BGR_EA: number;
    const COLOR_BayerGBRG2BGR_EA: number;
    const COLOR_BayerRGGB2RGB_EA: number;
    const COLOR_BayerGRBG2RGB_EA: number;
    const COLOR_BayerBGGR2RGB_EA: number;
    const COLOR_BayerGBRG2RGB_EA: number;
    const COLOR_BayerBG2RGB_EA: number;
    const COLOR_BayerGB2RGB_EA: number;
    const COLOR_BayerRG2RGB_EA: number;
    const COLOR_BayerGR2RGB_EA: number;
    const COLOR_BayerBG2BGRA: number;
    const COLOR_BayerGB2BGRA: number;
    const COLOR_BayerRG2BGRA: number;
    const COLOR_BayerGR2BGRA: number;
    const COLOR_BayerRGGB2BGRA: number;
    const COLOR_BayerGRBG2BGRA: number;
    const COLOR_BayerBGGR2BGRA: number;
    const COLOR_BayerGBRG2BGRA: number;
    const COLOR_BayerRGGB2RGBA: number;
    const COLOR_BayerGRBG2RGBA: number;
    const COLOR_BayerBGGR2RGBA: number;
    const COLOR_BayerGBRG2RGBA: number;
    const COLOR_BayerBG2RGBA: number;
    const COLOR_BayerGB2RGBA: number;
    const COLOR_BayerRG2RGBA: number;
    const COLOR_BayerGR2RGBA: number;
    const COLOR_RGB2YUV_UYVY: number;
    const COLOR_BGR2YUV_UYVY: number;
    const COLOR_RGB2YUV_Y422: number;
    const COLOR_BGR2YUV_Y422: number;
    const COLOR_RGB2YUV_UYNV: number;
    const COLOR_BGR2YUV_UYNV: number;
    const COLOR_RGBA2YUV_UYVY: number;
    const COLOR_BGRA2YUV_UYVY: number;
    const COLOR_RGBA2YUV_Y422: number;
    const COLOR_BGRA2YUV_Y422: number;
    const COLOR_RGBA2YUV_UYNV: number;
    const COLOR_BGRA2YUV_UYNV: number;
    const COLOR_RGB2YUV_YUY2: number;
    const COLOR_BGR2YUV_YUY2: number;
    const COLOR_RGB2YUV_YVYU: number;
    const COLOR_BGR2YUV_YVYU: number;
    const COLOR_RGB2YUV_YUYV: number;
    const COLOR_BGR2YUV_YUYV: number;
    const COLOR_RGB2YUV_YUNV: number;
    const COLOR_BGR2YUV_YUNV: number;
    const COLOR_RGBA2YUV_YUY2: number;
    const COLOR_BGRA2YUV_YUY2: number;
    const COLOR_RGBA2YUV_YVYU: number;
    const COLOR_BGRA2YUV_YVYU: number;
    const COLOR_RGBA2YUV_YUYV: number;
    const COLOR_BGRA2YUV_YUYV: number;
    const COLOR_RGBA2YUV_YUNV: number;
    const COLOR_BGRA2YUV_YUNV: number;
    const COLOR_COLORCVT_MAX: number;
    const INTERSECT_NONE: number;
    const INTERSECT_PARTIAL: number;
    const INTERSECT_FULL: number;
    const FILLED: number;
    const LINE_4: number;
    const LINE_8: number;
    const LINE_AA: number;
    const FONT_HERSHEY_SIMPLEX: number;
    const FONT_HERSHEY_PLAIN: number;
    const FONT_HERSHEY_DUPLEX: number;
    const FONT_HERSHEY_COMPLEX: number;
    const FONT_HERSHEY_TRIPLEX: number;
    const FONT_HERSHEY_COMPLEX_SMALL: number;
    const FONT_HERSHEY_SCRIPT_SIMPLEX: number;
    const FONT_HERSHEY_SCRIPT_COMPLEX: number;
    const FONT_ITALIC: number;
    const MARKER_CROSS: number;
    const MARKER_TILTED_CROSS: number;
    const MARKER_STAR: number;
    const MARKER_DIAMOND: number;
    const MARKER_SQUARE: number;
    const MARKER_TRIANGLE_UP: number;
    const MARKER_TRIANGLE_DOWN: number;
    const Subdiv2D_PTLOC_ERROR: number;
    const Subdiv2D_PTLOC_OUTSIDE_RECT: number;
    const Subdiv2D_PTLOC_INSIDE: number;
    const Subdiv2D_PTLOC_VERTEX: number;
    const Subdiv2D_PTLOC_ON_EDGE: number;
    const Subdiv2D_NEXT_AROUND_ORG: number;
    const Subdiv2D_NEXT_AROUND_DST: number;
    const Subdiv2D_PREV_AROUND_ORG: number;
    const Subdiv2D_PREV_AROUND_DST: number;
    const Subdiv2D_NEXT_AROUND_LEFT: number;
    const Subdiv2D_NEXT_AROUND_RIGHT: number;
    const Subdiv2D_PREV_AROUND_LEFT: number;
    const Subdiv2D_PREV_AROUND_RIGHT: number;
    const TM_SQDIFF: number;
    const TM_SQDIFF_NORMED: number;
    const TM_CCORR: number;
    const TM_CCORR_NORMED: number;
    const TM_CCOEFF: number;
    const TM_CCOEFF_NORMED: number;
    const COLORMAP_AUTUMN: number;
    const COLORMAP_BONE: number;
    const COLORMAP_JET: number;
    const COLORMAP_WINTER: number;
    const COLORMAP_RAINBOW: number;
    const COLORMAP_OCEAN: number;
    const COLORMAP_SUMMER: number;
    const COLORMAP_SPRING: number;
    const COLORMAP_COOL: number;
    const COLORMAP_HSV: number;
    const COLORMAP_PINK: number;
    const COLORMAP_HOT: number;
    const COLORMAP_PARULA: number;
    const COLORMAP_MAGMA: number;
    const COLORMAP_INFERNO: number;
    const COLORMAP_PLASMA: number;
    const COLORMAP_VIRIDIS: number;
    const COLORMAP_CIVIDIS: number;
    const COLORMAP_TWILIGHT: number;
    const COLORMAP_TWILIGHT_SHIFTED: number;
    const COLORMAP_TURBO: number;
    const COLORMAP_DEEPGREEN: number;
    const CASCADE_DO_CANNY_PRUNING: number;
    const CASCADE_SCALE_IMAGE: number;
    const CASCADE_FIND_BIGGEST_OBJECT: number;
    const CASCADE_DO_ROUGH_SEARCH: number;
    const HOGDescriptor_L2Hys: number;
    const HOGDescriptor_DEFAULT_NLEVELS: number;
    const HOGDescriptor_DESCR_FORMAT_COL_BY_COL: number;
    const HOGDescriptor_DESCR_FORMAT_ROW_BY_ROW: number;
    const QRCodeEncoder_MODE_AUTO: number;
    const QRCodeEncoder_MODE_NUMERIC: number;
    const QRCodeEncoder_MODE_ALPHANUMERIC: number;
    const QRCodeEncoder_MODE_BYTE: number;
    const QRCodeEncoder_MODE_ECI: number;
    const QRCodeEncoder_MODE_KANJI: number;
    const QRCodeEncoder_MODE_STRUCTURED_APPEND: number;
    const QRCodeEncoder_CORRECT_LEVEL_L: number;
    const QRCodeEncoder_CORRECT_LEVEL_M: number;
    const QRCodeEncoder_CORRECT_LEVEL_Q: number;
    const QRCodeEncoder_CORRECT_LEVEL_H: number;
    const QRCodeEncoder_ECI_SHIFT_JIS: number;
    const QRCodeEncoder_ECI_UTF8: number;

    /**
     * Computes the source location of an extrapolated pixel.
     *
     * cv2: borderInterpolate(p, len, borderType) -> retval
     */
    function borderInterpolate(p: number, len: number, borderType: number): number;

    /**
     * Forms a border around an image.
     *
     * cv2: copyMakeBorder(src, top, bottom, left, right, borderType[, dst[, value]]) -> dst
     */
    function copyMakeBorder(src: NDArray | number | number[], top: number, bottom: number, left: number, right: number, borderType: number, dst?: NDArray | null, value?: Scalar): NDArray;

    /**
     * Calculates the per-element sum of two arrays or an array and a scalar.
     *
     * cv2: add(src1, src2[, dst[, mask[, dtype]]]) -> dst
     */
    function add(src1: NDArray | number | number[], src2: NDArray | number | number[], dst?: NDArray | null, mask?: NDArray | number | number[], dtype?: number): NDArray;

    /**
     * Calculates the per-element difference between two arrays or array and a scalar.
     *
     * cv2: subtract(src1, src2[, dst[, mask[, dtype]]]) -> dst
     */
    function subtract(src1: NDArray | number | number[], src2: NDArray | number | number[], dst?: NDArray | null, mask?: NDArray | number | number[], dtype?: number): NDArray;

    /**
     * Calculates the per-element scaled product of two arrays.
     *
     * cv2: multiply(src1, src2[, dst[, scale[, dtype]]]) -> dst
     */
    function multiply(src1: NDArray | number | number[], src2: NDArray | number | number[], dst?: NDArray | null, scale?: number, dtype?: number): NDArray;

    /**
     * Performs per-element division of two arrays or a scalar by an array.
     *
     * cv2: divide(src1, src2[, dst[, scale[, dtype]]]) -> dst
     */
    function divide(src1: NDArray | number | number[], src2: NDArray | number | number[], dst?: NDArray | null, scale?: number, dtype?: number): NDArray;

    /**
     * Performs per-element division of two arrays or a scalar by an array.
     *
     * cv2: divide(scale, src2[, dst[, dtype]]) -> dst
     */
    function divide(scale: number, src2: NDArray | number | number[], dst?: NDArray | null, dtype?: number): NDArray;

    /**
     * Calculates the sum of a scaled array and another array.
     *
     * cv2: scaleAdd(src1, alpha, src2[, dst]) -> dst
     */
    function scaleAdd(src1: NDArray | number | number[], alpha: number, src2: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Calculates the weighted sum of two arrays.
     *
     * cv2: addWeighted(src1, alpha, src2, beta, gamma[, dst[, dtype]]) -> dst
     */
    function addWeighted(src1: NDArray | number | number[], alpha: number, src2: NDArray | number | number[], beta: number, gamma: number, dst?: NDArray | null, dtype?: number): NDArray;

    /**
     * Scales, calculates absolute values, and converts the result to 8-bit.
     *
     * cv2: convertScaleAbs(src[, dst[, alpha[, beta]]]) -> dst
     */
    function convertScaleAbs(src: NDArray | number | number[], dst?: NDArray | null, alpha?: number, beta?: number): NDArray;

    /**
     * Converts an array to half precision floating number.
     *
     * cv2: convertFp16(src[, dst]) -> dst
     */
    function convertFp16(src: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Performs a look-up table transform of an array.
     *
     * cv2: LUT(src, lut[, dst]) -> dst
     */
    function LUT(src: NDArray | number | number[], lut: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Calculates the sum of array elements.
     *
     * cv2: sumElems(src) -> retval
     */
    function sumElems(src: NDArray | number | number[]): number[];

    /**
     * Checks for the presence of at least one non-zero array element.
     *
     * cv2: hasNonZero(src) -> retval
     */
    function hasNonZero(src: NDArray | number | number[]): boolean;

    /**
     * Counts non-zero array elements.
     *
     * cv2: countNonZero(src) -> retval
     */
    function countNonZero(src: NDArray | number | number[]): number;

    /**
     * Returns the list of locations of non-zero pixels
     *
     * cv2: findNonZero(src[, idx]) -> idx
     */
    function findNonZero(src: NDArray | number | number[], idx?: NDArray | null): NDArray;

    /**
     * Calculates an average (mean) of array elements.
     *
     * cv2: mean(src[, mask]) -> retval
     */
    function mean(src: NDArray | number | number[], mask?: NDArray | number | number[]): number[];

    /**
     * Calculates a mean and standard deviation of array elements.
     *
     * cv2: meanStdDev(src[, mean[, stddev[, mask]]]) -> mean, stddev
     */
    function meanStdDev(src: NDArray | number | number[], mean?: NDArray | null, stddev?: NDArray | null, mask?: NDArray | number | number[]): [NDArray, NDArray];

    /**
     * Calculates the  absolute norm of an array.
     *
     * cv2: norm(src1[, normType[, mask]]) -> retval
     */
    function norm(src1: NDArray | number | number[], normType?: number, mask?: NDArray | number | number[]): number;

    /**
     * Calculates the  absolute norm of an array.
     *
     * cv2: norm(src1, src2[, normType[, mask]]) -> retval
     */
    function norm(src1: NDArray | number | number[], src2: NDArray | number | number[], normType?: number, mask?: NDArray | number | number[]): number;

    /**
     * Computes the Peak Signal-to-Noise Ratio (PSNR) image quality metric.
     *
     * cv2: PSNR(src1, src2[, R]) -> retval
     */
    function PSNR(src1: NDArray | number | number[], src2: NDArray | number | number[], R?: number): number;

    /**
     * naive nearest neighbor finder
     *
     * cv2: batchDistance(src1, src2, dtype[, dist[, nidx[, normType[, K[, mask[, update[, crosscheck]]]]]]]) -> dist, nidx
     */
    function batchDistance(src1: NDArray | number | number[], src2: NDArray | number | number[], dtype: number, dist?: NDArray | null, nidx?: NDArray | null, normType?: number, K?: number, mask?: NDArray | number | number[], update?: number, crosscheck?: boolean): [NDArray, NDArray];

    /**
     * Normalizes the norm or value range of an array.
     *
     * cv2: normalize(src, dst[, alpha[, beta[, norm_type[, dtype[, mask]]]]]) -> dst
     */
    function normalize(src: NDArray | number | number[], dst: NDArray | number | number[], alpha?: number, beta?: number, norm_type?: number, dtype?: number, mask?: NDArray | number | number[]): NDArray;

    /**
     * Finds the global minimum and maximum in an array.
     *
     * cv2: minMaxLoc(src[, mask]) -> minVal, maxVal, minLoc, maxLoc
     */
    function minMaxLoc(src: NDArray | number | number[], mask?: NDArray | number | number[]): [number, number, Point, Point];

    /**
     * *  Finds indices of min elements along provided axis
     *  *
     *  * 
     *  *      - If input or output array is not continuous, this function will create an internal copy.
     *  *      - NaN handling is left unspecified, see patchNaNs().
     *  *      - The returned index is always in bounds of input matrix.
     *  *
     *  *  src input single-channel array.
     *  *  dst output array of type CV_32SC1 with the same dimensionality as src,
     *  * except for axis being reduced - it should be set to 1.
     *  *  lastIndex whether to get the index of first or last occurrence of min.
     *  *  axis axis to reduce along.
     *  *  reduceArgMax, minMaxLoc, min, max, compare, reduce
     *
     * cv2: reduceArgMin(src, axis[, dst[, lastIndex]]) -> dst
     */
    function reduceArgMin(src: NDArray | number | number[], axis: number, dst?: NDArray | null, lastIndex?: boolean): NDArray;

    /**
     * *  Finds indices of max elements along provided axis
     *  *
     *  * 
     *  *      - If input or output array is not continuous, this function will create an internal copy.
     *  *      - NaN handling is left unspecified, see patchNaNs().
     *  *      - The returned index is always in bounds of input matrix.
     *  *
     *  *  src input single-channel array.
     *  *  dst output array of type CV_32SC1 with the same dimensionality as src,
     *  * except for axis being reduced - it should be set to 1.
     *  *  lastIndex whether to get the index of first or last occurrence of max.
     *  *  axis axis to reduce along.
     *  *  reduceArgMin, minMaxLoc, min, max, compare, reduce
     *
     * cv2: reduceArgMax(src, axis[, dst[, lastIndex]]) -> dst
     */
    function reduceArgMax(src: NDArray | number | number[], axis: number, dst?: NDArray | null, lastIndex?: boolean): NDArray;

    /**
     * Reduces a matrix to a vector.
     *
     * cv2: reduce(src, dim, rtype[, dst[, dtype]]) -> dst
     */
    function reduce(src: NDArray | number | number[], dim: number, rtype: number, dst?: NDArray | null, dtype?: number): NDArray;

    /**
     * mv input vector of matrices to be merged; all the matrices in mv must have the same
     * size and the same depth.
     *  dst output array of the same size and the same depth as mv[0]; The number of channels will
     * be the total number of channels in the matrix array.
     *
     * cv2: merge(mv[, dst]) -> dst
     */
    function merge(mv: NDArray[], dst?: NDArray | null): NDArray;

    /**
     * m input multi-channel array.
     *  mv output vector of arrays; the arrays themselves are reallocated, if needed.
     *
     * cv2: split(m[, mv]) -> mv
     */
    function split(m: NDArray | number | number[], mv?: NDArray[] | null): NDArray[];

    /**
     * src input array or vector of matrices; all of the matrices must have the same size and the
     * same depth.
     *  dst output array or vector of matrices; all the matrices **must be allocated**; their size and
     * depth must be the same as in src[0].
     *  fromTo array of index pairs specifying which channels are copied and where; fromTo[k\*2] is
     * a 0-based index of the input channel in src, fromTo[k\*2+1] is an index of the output channel in
     * dst; the continuous channel numbering is used: the first input image channels are indexed from 0 to
     * src[0].channels()-1, the second input image channels are indexed from src[0].channels() to
     * src[0].channels() + src[1].channels()-1, and so on, the same scheme is used for the output image
     * channels; as a special case, when fromTo[k\*2] is negative, the corresponding output channel is
     * filled with zero .
     *
     * cv2: mixChannels(src, dst, fromTo) -> dst
     */
    function mixChannels(src: NDArray[], dst: NDArray[], fromTo: number[]): NDArray[];

    /**
     * Extracts a single channel from src (coi is 0-based index)
     *  src input array
     *  dst output array
     *  coi index of channel to extract
     *  mixChannels, split
     *
     * cv2: extractChannel(src, coi[, dst]) -> dst
     */
    function extractChannel(src: NDArray | number | number[], coi: number, dst?: NDArray | null): NDArray;

    /**
     * Inserts a single channel to dst (coi is 0-based index)
     *  src input array
     *  dst output array
     *  coi index of channel for insertion
     *  mixChannels, merge
     *
     * cv2: insertChannel(src, dst, coi) -> dst
     */
    function insertChannel(src: NDArray | number | number[], dst: NDArray | number | number[], coi: number): NDArray;

    /**
     * Flips a 2D array around vertical, horizontal, or both axes.
     *
     * cv2: flip(src, flipCode[, dst]) -> dst
     */
    function flip(src: NDArray | number | number[], flipCode: number, dst?: NDArray | null): NDArray;

    /**
     * Flips a n-dimensional at given axis
     *  *   src input array
     *  *   dst output array that has the same shape of src
     *  *   axis axis that performs a flip on. 0 <= axis < src.dims.
     *
     * cv2: flipND(src, axis[, dst]) -> dst
     */
    function flipND(src: NDArray | number | number[], axis: number, dst?: NDArray | null): NDArray;

    /**
     * Broadcast the given Mat to the given shape.
     *  *  src input array
     *  *  shape target shape. Should be a list of CV_32S numbers. Note that negative values are not supported.
     *  *  dst output array that has the given shape
     *
     * cv2: broadcast(src, shape[, dst]) -> dst
     */
    function broadcast(src: NDArray | number | number[], shape: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Rotates a 2D array in multiples of 90 degrees.
     * The function cv::rotate rotates the array in one of three different ways:
     * *   Rotate by 90 degrees clockwise (rotateCode = ROTATE_90_CLOCKWISE).
     * *   Rotate by 180 degrees clockwise (rotateCode = ROTATE_180).
     * *   Rotate by 270 degrees clockwise (rotateCode = ROTATE_90_COUNTERCLOCKWISE).
     *  src input array.
     *  dst output array of the same type as src.  The size is the same with ROTATE_180,
     * and the rows and cols are switched for ROTATE_90_CLOCKWISE and ROTATE_90_COUNTERCLOCKWISE.
     *  rotateCode an enum to specify how to rotate the array; see the enum #RotateFlags
     *  transpose, repeat, completeSymm, flip, RotateFlags
     *
     * cv2: rotate(src, rotateCode[, dst]) -> dst
     */
    function rotate(src: NDArray | number | number[], rotateCode: number, dst?: NDArray | null): NDArray;

    /**
     * Fills the output array with repeated copies of the input array.
     *
     * cv2: repeat(src, ny, nx[, dst]) -> dst
     */
    function repeat(src: NDArray | number | number[], ny: number, nx: number, dst?: NDArray | null): NDArray;

    /**
     * {.cpp}
     *     std::vector<cv::Mat> matrices = { cv::Mat(4, 1, CV_8UC1, cv::Scalar(1)),
     *                                       cv::Mat(4, 1, CV_8UC1, cv::Scalar(2)),
     *                                       cv::Mat(4, 1, CV_8UC1, cv::Scalar(3)),};
     *
     * cv2: hconcat(src[, dst]) -> dst
     */
    function hconcat(src: NDArray[], dst?: NDArray | null): NDArray;

    /**
     * {.cpp}
     *     std::vector<cv::Mat> matrices = { cv::Mat(1, 4, CV_8UC1, cv::Scalar(1)),
     *                                       cv::Mat(1, 4, CV_8UC1, cv::Scalar(2)),
     *                                       cv::Mat(1, 4, CV_8UC1, cv::Scalar(3)),};
     *
     * cv2: vconcat(src[, dst]) -> dst
     */
    function vconcat(src: NDArray[], dst?: NDArray | null): NDArray;

    /**
     * computes bitwise conjunction of the two arrays (dst = src1 & src2)
     * Calculates the per-element bit-wise conjunction of two arrays or an
     * array and a scalar.
     *
     * cv2: bitwise_and(src1, src2[, dst[, mask]]) -> dst
     */
    function bitwise_and(src1: NDArray | number | number[], src2: NDArray | number | number[], dst?: NDArray | null, mask?: NDArray | number | number[]): NDArray;

    /**
     * Calculates the per-element bit-wise disjunction of two arrays or an
     * array and a scalar.
     *
     * cv2: bitwise_or(src1, src2[, dst[, mask]]) -> dst
     */
    function bitwise_or(src1: NDArray | number | number[], src2: NDArray | number | number[], dst?: NDArray | null, mask?: NDArray | number | number[]): NDArray;

    /**
     * Calculates the per-element bit-wise "exclusive or" operation on two
     * arrays or an array and a scalar.
     *
     * cv2: bitwise_xor(src1, src2[, dst[, mask]]) -> dst
     */
    function bitwise_xor(src1: NDArray | number | number[], src2: NDArray | number | number[], dst?: NDArray | null, mask?: NDArray | number | number[]): NDArray;

    /**
     * Inverts every bit of an array.
     *
     * cv2: bitwise_not(src[, dst[, mask]]) -> dst
     */
    function bitwise_not(src: NDArray | number | number[], dst?: NDArray | null, mask?: NDArray | number | number[]): NDArray;

    /**
     * Calculates the per-element absolute difference between two arrays or between an array and a scalar.
     *
     * cv2: absdiff(src1, src2[, dst]) -> dst
     */
    function absdiff(src1: NDArray | number | number[], src2: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * This is an overloaded member function, provided for convenience (python)
     * Copies the matrix to another one.
     * When the operation mask is specified, if the Mat::create call shown above reallocates the matrix, the newly allocated matrix is initialized with all zeros before copying the data.
     *  src source matrix.
     *  dst Destination matrix. If it does not have a proper size or type before the operation, it is
     * reallocated.
     *  mask Operation mask of the same size as \*this. Its non-zero elements indicate which matrix
     * elements need to be copied. The mask has to be of type CV_8U and can have 1 or multiple channels.
     *
     * cv2: copyTo(src, mask[, dst]) -> dst
     */
    function copyTo(src: NDArray | number | number[], mask: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Checks if array elements lie between the elements of two other arrays.
     *
     * cv2: inRange(src, lowerb, upperb[, dst]) -> dst
     */
    function inRange(src: NDArray | number | number[], lowerb: NDArray | number | number[], upperb: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Performs the per-element comparison of two arrays or an array and scalar value.
     *
     * cv2: compare(src1, src2, cmpop[, dst]) -> dst
     */
    function compare(src1: NDArray | number | number[], src2: NDArray | number | number[], cmpop: number, dst?: NDArray | null): NDArray;

    /**
     * Calculates per-element minimum of two arrays or an array and a scalar.
     *
     * cv2: min(src1, src2[, dst]) -> dst
     */
    function min(src1: NDArray | number | number[], src2: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Calculates per-element maximum of two arrays or an array and a scalar.
     *
     * cv2: max(src1, src2[, dst]) -> dst
     */
    function max(src1: NDArray | number | number[], src2: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Calculates a square root of array elements.
     *
     * cv2: sqrt(src[, dst]) -> dst
     */
    function sqrt(src: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Raises every array element to a power.
     *
     * cv2: pow(src, power[, dst]) -> dst
     */
    function pow(src: NDArray | number | number[], power: number, dst?: NDArray | null): NDArray;

    /**
     * Calculates the exponent of every array element.
     *
     * cv2: exp(src[, dst]) -> dst
     */
    function exp(src: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Calculates the natural logarithm of every array element.
     *
     * cv2: log(src[, dst]) -> dst
     */
    function log(src: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Calculates x and y coordinates of 2D vectors from their magnitude and angle.
     *
     * cv2: polarToCart(magnitude, angle[, x[, y[, angleInDegrees]]]) -> x, y
     */
    function polarToCart(magnitude: NDArray | number | number[], angle: NDArray | number | number[], x?: NDArray | null, y?: NDArray | null, angleInDegrees?: boolean): [NDArray, NDArray];

    /**
     * Calculates the magnitude and angle of 2D vectors.
     *
     * cv2: cartToPolar(x, y[, magnitude[, angle[, angleInDegrees]]]) -> magnitude, angle
     */
    function cartToPolar(x: NDArray | number | number[], y: NDArray | number | number[], magnitude?: NDArray | null, angle?: NDArray | null, angleInDegrees?: boolean): [NDArray, NDArray];

    /**
     * Calculates the rotation angle of 2D vectors.
     *
     * cv2: phase(x, y[, angle[, angleInDegrees]]) -> angle
     */
    function phase(x: NDArray | number | number[], y: NDArray | number | number[], angle?: NDArray | null, angleInDegrees?: boolean): NDArray;

    /**
     * Calculates the magnitude of 2D vectors.
     *
     * cv2: magnitude(x, y[, magnitude]) -> magnitude
     */
    function magnitude(x: NDArray | number | number[], y: NDArray | number | number[], magnitude?: NDArray | null): NDArray;

    /**
     * Checks every element of an input array for invalid values.
     *
     * cv2: checkRange(a[, quiet[, minVal[, maxVal]]]) -> retval, pos
     */
    function checkRange(a: NDArray | number | number[], quiet?: boolean, minVal?: number, maxVal?: number): [boolean, Point];

    /**
     * Replaces NaNs (Not-a-Number values) in a matrix with the specified value.
     *
     * cv2: patchNaNs(a[, val]) -> a
     */
    function patchNaNs(a: NDArray | number | number[], val?: number): NDArray;

    /**
     * Performs generalized matrix multiplication.
     *
     * cv2: gemm(src1, src2, alpha, src3, beta[, dst[, flags]]) -> dst
     */
    function gemm(src1: NDArray | number | number[], src2: NDArray | number | number[], alpha: number, src3: NDArray | number | number[], beta: number, dst?: NDArray | null, flags?: number): NDArray;

    /**
     * Calculates the product of a matrix and its transposition.
     *
     * cv2: mulTransposed(src, aTa[, dst[, delta[, scale[, dtype]]]]) -> dst
     */
    function mulTransposed(src: NDArray | number | number[], aTa: boolean, dst?: NDArray | null, delta?: NDArray | number | number[], scale?: number, dtype?: number): NDArray;

    /**
     * Transposes a matrix.
     *
     * cv2: transpose(src[, dst]) -> dst
     */
    function transpose(src: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Transpose for n-dimensional matrices.
     *  *
     *  *  Input should be continuous single-channel matrix.
     *  *  src input array.
     *  *  order a permutation of [0,1,..,N-1] where N is the number of axes of src.
     *  * The i'th axis of dst will correspond to the axis numbered order[i] of the input.
     *  *  dst output array of the same type as src.
     *
     * cv2: transposeND(src, order[, dst]) -> dst
     */
    function transposeND(src: NDArray | number | number[], order: number[], dst?: NDArray | null): NDArray;

    /**
     * Performs the matrix transformation of every array element.
     *
     * cv2: transform(src, m[, dst]) -> dst
     */
    function transform(src: NDArray | number | number[], m: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Performs the perspective matrix transformation of vectors.
     *
     * cv2: perspectiveTransform(src, m[, dst]) -> dst
     */
    function perspectiveTransform(src: NDArray | number | number[], m: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Copies the lower or the upper half of a square matrix to its another half.
     *
     * cv2: completeSymm(m[, lowerToUpper]) -> m
     */
    function completeSymm(m: NDArray | number | number[], lowerToUpper?: boolean): NDArray;

    /**
     * Initializes a scaled identity matrix.
     *
     * cv2: setIdentity(mtx[, s]) -> mtx
     */
    function setIdentity(mtx: NDArray | number | number[], s?: Scalar): NDArray;

    /**
     * Returns the determinant of a square floating-point matrix.
     *
     * cv2: determinant(mtx) -> retval
     */
    function determinant(mtx: NDArray | number | number[]): number;

    /**
     * Returns the trace of a matrix.
     *
     * cv2: trace(mtx) -> retval
     */
    function trace(mtx: NDArray | number | number[]): number[];

    /**
     * Finds the inverse or pseudo-inverse of a matrix.
     *
     * cv2: invert(src[, dst[, flags]]) -> retval, dst
     */
    function invert(src: NDArray | number | number[], dst?: NDArray | null, flags?: number): [number, NDArray];

    /**
     * Solves one or more linear systems or least-squares problems.
     *
     * cv2: solve(src1, src2[, dst[, flags]]) -> retval, dst
     */
    function solve(src1: NDArray | number | number[], src2: NDArray | number | number[], dst?: NDArray | null, flags?: number): [boolean, NDArray];

    /**
     * Sorts each row or each column of a matrix.
     *
     * cv2: sort(src, flags[, dst]) -> dst
     */
    function sort(src: NDArray | number | number[], flags: number, dst?: NDArray | null): NDArray;

    /**
     * Sorts each row or each column of a matrix.
     *
     * cv2: sortIdx(src, flags[, dst]) -> dst
     */
    function sortIdx(src: NDArray | number | number[], flags: number, dst?: NDArray | null): NDArray;

    /**
     * Finds the real roots of a cubic equation.
     *
     * cv2: solveCubic(coeffs[, roots]) -> retval, roots
     */
    function solveCubic(coeffs: NDArray | number | number[], roots?: NDArray | null): [number, NDArray];

    /**
     * Finds the real or complex roots of a polynomial equation.
     *
     * cv2: solvePoly(coeffs[, roots[, maxIters]]) -> retval, roots
     */
    function solvePoly(coeffs: NDArray | number | number[], roots?: NDArray | null, maxIters?: number): [number, NDArray];

    /**
     * Calculates eigenvalues and eigenvectors of a symmetric matrix.
     *
     * cv2: eigen(src[, eigenvalues[, eigenvectors]]) -> retval, eigenvalues, eigenvectors
     */
    function eigen(src: NDArray | number | number[], eigenvalues?: NDArray | null, eigenvectors?: NDArray | null): [boolean, NDArray, NDArray];

    /**
     * Calculates eigenvalues and eigenvectors of a non-symmetric matrix (real eigenvalues only).
     *
     * cv2: eigenNonSymmetric(src[, eigenvalues[, eigenvectors]]) -> eigenvalues, eigenvectors
     */
    function eigenNonSymmetric(src: NDArray | number | number[], eigenvalues?: NDArray | null, eigenvectors?: NDArray | null): [NDArray, NDArray];

    /**
     * use #COVAR_ROWS or #COVAR_COLS flag
     *  samples samples stored as rows/columns of a single matrix.
     *  covar output covariance matrix of the type ctype and square size.
     *  mean input or output (depending on the flags) array as the average value of the input vectors.
     *  flags operation flags as a combination of #CovarFlags
     *  ctype type of the matrixl; it equals 'CV_64F' by default.
     *
     * cv2: calcCovarMatrix(samples, mean, flags[, covar[, ctype]]) -> covar, mean
     */
    function calcCovarMatrix(samples: NDArray | number | number[], mean: NDArray | number | number[], flags: number, covar?: NDArray | null, ctype?: number): [NDArray, NDArray];

    /**
     * wrap PCA::operator()
     *
     * cv2: PCACompute(data, mean[, eigenvectors[, maxComponents]]) -> mean, eigenvectors
     */
    function PCACompute(data: NDArray | number | number[], mean: NDArray | number | number[], eigenvectors?: NDArray | null, maxComponents?: number): [NDArray, NDArray];

    /**
     * wrap PCA::operator()
     *
     * cv2: PCACompute(data, mean, retainedVariance[, eigenvectors]) -> mean, eigenvectors
     */
    function PCACompute(data: NDArray | number | number[], mean: NDArray | number | number[], retainedVariance: number, eigenvectors?: NDArray | null): [NDArray, NDArray];

    /**
     * wrap PCA::operator() and add eigenvalues output parameter
     *
     * cv2: PCACompute2(data, mean[, eigenvectors[, eigenvalues[, maxComponents]]]) -> mean, eigenvectors, eigenvalues
     */
    function PCACompute2(data: NDArray | number | number[], mean: NDArray | number | number[], eigenvectors?: NDArray | null, eigenvalues?: NDArray | null, maxComponents?: number): [NDArray, NDArray, NDArray];

    /**
     * wrap PCA::operator() and add eigenvalues output parameter
     *
     * cv2: PCACompute2(data, mean, retainedVariance[, eigenvectors[, eigenvalues]]) -> mean, eigenvectors, eigenvalues
     */
    function PCACompute2(data: NDArray | number | number[], mean: NDArray | number | number[], retainedVariance: number, eigenvectors?: NDArray | null, eigenvalues?: NDArray | null): [NDArray, NDArray, NDArray];

    /**
     * wrap PCA::project
     *
     * cv2: PCAProject(data, mean, eigenvectors[, result]) -> result
     */
    function PCAProject(data: NDArray | number | number[], mean: NDArray | number | number[], eigenvectors: NDArray | number | number[], result?: NDArray | null): NDArray;

    /**
     * wrap PCA::backProject
     *
     * cv2: PCABackProject(data, mean, eigenvectors[, result]) -> result
     */
    function PCABackProject(data: NDArray | number | number[], mean: NDArray | number | number[], eigenvectors: NDArray | number | number[], result?: NDArray | null): NDArray;

    /**
     * wrap SVD::compute
     *
     * cv2: SVDecomp(src[, w[, u[, vt[, flags]]]]) -> w, u, vt
     */
    function SVDecomp(src: NDArray | number | number[], w?: NDArray | null, u?: NDArray | null, vt?: NDArray | null, flags?: number): [NDArray, NDArray, NDArray];

    /**
     * wrap SVD::backSubst
     *
     * cv2: SVBackSubst(w, u, vt, rhs[, dst]) -> dst
     */
    function SVBackSubst(w: NDArray | number | number[], u: NDArray | number | number[], vt: NDArray | number | number[], rhs: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Calculates the Mahalanobis distance between two vectors.
     *
     * cv2: Mahalanobis(v1, v2, icovar) -> retval
     */
    function Mahalanobis(v1: NDArray | number | number[], v2: NDArray | number | number[], icovar: NDArray | number | number[]): number;

    /**
     * Performs a forward or inverse Discrete Fourier transform of a 1D or 2D floating-point array.
     *
     * cv2: dft(src[, dst[, flags[, nonzeroRows]]]) -> dst
     */
    function dft(src: NDArray | number | number[], dst?: NDArray | null, flags?: number, nonzeroRows?: number): NDArray;

    /**
     * Calculates the inverse Discrete Fourier Transform of a 1D or 2D array.
     *
     * cv2: idft(src[, dst[, flags[, nonzeroRows]]]) -> dst
     */
    function idft(src: NDArray | number | number[], dst?: NDArray | null, flags?: number, nonzeroRows?: number): NDArray;

    /**
     * Performs a forward or inverse discrete Cosine transform of 1D or 2D array.
     *
     * cv2: dct(src[, dst[, flags]]) -> dst
     */
    function dct(src: NDArray | number | number[], dst?: NDArray | null, flags?: number): NDArray;

    /**
     * Calculates the inverse Discrete Cosine Transform of a 1D or 2D array.
     *
     * cv2: idct(src[, dst[, flags]]) -> dst
     */
    function idct(src: NDArray | number | number[], dst?: NDArray | null, flags?: number): NDArray;

    /**
     * Performs the per-element multiplication of two Fourier spectrums.
     *
     * cv2: mulSpectrums(a, b, flags[, c[, conjB]]) -> c
     */
    function mulSpectrums(a: NDArray | number | number[], b: NDArray | number | number[], flags: number, c?: NDArray | null, conjB?: boolean): NDArray;

    /**
     * Returns the optimal DFT size for a given vector size.
     *
     * cv2: getOptimalDFTSize(vecsize) -> retval
     */
    function getOptimalDFTSize(vecsize: number): number;

    /**
     * Generates a single uniformly-distributed random number or an array of random numbers.
     *
     * cv2: randu(dst, low, high) -> dst
     */
    function randu(dst: NDArray | number | number[], low: NDArray | number | number[], high: NDArray | number | number[]): NDArray;

    /**
     * Fills the array with normally distributed random numbers.
     *
     * cv2: randn(dst, mean, stddev) -> dst
     */
    function randn(dst: NDArray | number | number[], mean: NDArray | number | number[], stddev: NDArray | number | number[]): NDArray;

    /**
     * Finds centers of clusters and groups input samples around the clusters.
     *
     * cv2: kmeans(data, K, bestLabels, criteria, attempts, flags[, centers]) -> retval, bestLabels, centers
     */
    function kmeans(data: NDArray | number | number[], K: number, bestLabels: NDArray | number | number[], criteria: TermCriteria, attempts: number, flags: number, centers?: NDArray | null): [number, NDArray, NDArray];

    /**
     * Creates a smart pointer to a LineSegmentDetector object and initializes it.
     *
     * cv2: createLineSegmentDetector([refine[, scale[, sigma_scale[, quant[, ang_th[, log_eps[, density_th[, n_bins]]]]]]]]) -> retval
     */
    function createLineSegmentDetector(refine?: number, scale?: number, sigma_scale?: number, quant?: number, ang_th?: number, log_eps?: number, density_th?: number, n_bins?: number): LineSegmentDetector;

    /**
     * Returns Gaussian filter coefficients.
     *
     * cv2: getGaussianKernel(ksize, sigma[, ktype]) -> retval
     */
    function getGaussianKernel(ksize: number, sigma: number, ktype?: number): NDArray;

    /**
     * Returns filter coefficients for computing spatial image derivatives.
     *
     * cv2: getDerivKernels(dx, dy, ksize[, kx[, ky[, normalize[, ktype]]]]) -> kx, ky
     */
    function getDerivKernels(dx: number, dy: number, ksize: number, kx?: NDArray | null, ky?: NDArray | null, normalize?: boolean, ktype?: number): [NDArray, NDArray];

    /**
     * Returns Gabor filter coefficients.
     *
     * cv2: getGaborKernel(ksize, sigma, theta, lambd, gamma[, psi[, ktype]]) -> retval
     */
    function getGaborKernel(ksize: Size, sigma: number, theta: number, lambd: number, gamma: number, psi?: number, ktype?: number): NDArray;

    /**
     * Returns a structuring element of the specified size and shape for morphological operations.
     *
     * cv2: getStructuringElement(shape, ksize[, anchor]) -> retval
     */
    function getStructuringElement(shape: number, ksize: Size, anchor?: Point): NDArray;

    /**
     * Blurs an image using the median filter.
     *
     * cv2: medianBlur(src, ksize[, dst]) -> dst
     */
    function medianBlur(src: NDArray | number | number[], ksize: number, dst?: NDArray | null): NDArray;

    /**
     * Blurs an image using a Gaussian filter.
     *
     * cv2: GaussianBlur(src, ksize, sigmaX[, dst[, sigmaY[, borderType[, hint]]]]) -> dst
     */
    function GaussianBlur(src: NDArray | number | number[], ksize: Size, sigmaX: number, dst?: NDArray | null, sigmaY?: number, borderType?: number, hint?: number): NDArray;

    /**
     * Applies the bilateral filter to an image.
     *
     * cv2: bilateralFilter(src, d, sigmaColor, sigmaSpace[, dst[, borderType]]) -> dst
     */
    function bilateralFilter(src: NDArray | number | number[], d: number, sigmaColor: number, sigmaSpace: number, dst?: NDArray | null, borderType?: number): NDArray;

    /**
     * Blurs an image using the box filter.
     *
     * cv2: boxFilter(src, ddepth, ksize[, dst[, anchor[, normalize[, borderType]]]]) -> dst
     */
    function boxFilter(src: NDArray | number | number[], ddepth: number, ksize: Size, dst?: NDArray | null, anchor?: Point, normalize?: boolean, borderType?: number): NDArray;

    /**
     * Calculates the normalized sum of squares of the pixel values overlapping the filter.
     *
     * cv2: sqrBoxFilter(src, ddepth, ksize[, dst[, anchor[, normalize[, borderType]]]]) -> dst
     */
    function sqrBoxFilter(src: NDArray | number | number[], ddepth: number, ksize: Size, dst?: NDArray | null, anchor?: Point, normalize?: boolean, borderType?: number): NDArray;

    /**
     * Blurs an image using the normalized box filter.
     *
     * cv2: blur(src, ksize[, dst[, anchor[, borderType]]]) -> dst
     */
    function blur(src: NDArray | number | number[], ksize: Size, dst?: NDArray | null, anchor?: Point, borderType?: number): NDArray;

    /**
     * Blurs an image using the stackBlur.
     *
     * cv2: stackBlur(src, ksize[, dst]) -> dst
     */
    function stackBlur(src: NDArray | number | number[], ksize: Size, dst?: NDArray | null): NDArray;

    /**
     * Convolves an image with the kernel.
     *
     * cv2: filter2D(src, ddepth, kernel[, dst[, anchor[, delta[, borderType]]]]) -> dst
     */
    function filter2D(src: NDArray | number | number[], ddepth: number, kernel: NDArray | number | number[], dst?: NDArray | null, anchor?: Point, delta?: number, borderType?: number): NDArray;

    /**
     * Applies a separable linear filter to an image.
     *
     * cv2: sepFilter2D(src, ddepth, kernelX, kernelY[, dst[, anchor[, delta[, borderType]]]]) -> dst
     */
    function sepFilter2D(src: NDArray | number | number[], ddepth: number, kernelX: NDArray | number | number[], kernelY: NDArray | number | number[], dst?: NDArray | null, anchor?: Point, delta?: number, borderType?: number): NDArray;

    /**
     * Calculates the first, second, third, or mixed image derivatives using an extended Sobel operator.
     *
     * cv2: Sobel(src, ddepth, dx, dy[, dst[, ksize[, scale[, delta[, borderType]]]]]) -> dst
     */
    function Sobel(src: NDArray | number | number[], ddepth: number, dx: number, dy: number, dst?: NDArray | null, ksize?: number, scale?: number, delta?: number, borderType?: number): NDArray;

    /**
     * Calculates the first order image derivative in both x and y using a Sobel operator
     *
     * cv2: spatialGradient(src[, dx[, dy[, ksize[, borderType]]]]) -> dx, dy
     */
    function spatialGradient(src: NDArray | number | number[], dx?: NDArray | null, dy?: NDArray | null, ksize?: number, borderType?: number): [NDArray, NDArray];

    /**
     * Calculates the first x- or y- image derivative using Scharr operator.
     *
     * cv2: Scharr(src, ddepth, dx, dy[, dst[, scale[, delta[, borderType]]]]) -> dst
     */
    function Scharr(src: NDArray | number | number[], ddepth: number, dx: number, dy: number, dst?: NDArray | null, scale?: number, delta?: number, borderType?: number): NDArray;

    /**
     * Calculates the Laplacian of an image.
     *
     * cv2: Laplacian(src, ddepth[, dst[, ksize[, scale[, delta[, borderType]]]]]) -> dst
     */
    function Laplacian(src: NDArray | number | number[], ddepth: number, dst?: NDArray | null, ksize?: number, scale?: number, delta?: number, borderType?: number): NDArray;

    /**
     * Finds edges in an image using the Canny algorithm  Canny86 .
     *
     * cv2: Canny(image, threshold1, threshold2[, edges[, apertureSize[, L2gradient]]]) -> edges
     */
    function Canny(image: NDArray | number | number[], threshold1: number, threshold2: number, edges?: NDArray | null, apertureSize?: number, L2gradient?: boolean): NDArray;

    /**
     * Finds edges in an image using the Canny algorithm  Canny86 .
     *
     * cv2: Canny(dx, dy, threshold1, threshold2[, edges[, L2gradient]]) -> edges
     */
    function Canny(dx: NDArray | number | number[], dy: NDArray | number | number[], threshold1: number, threshold2: number, edges?: NDArray | null, L2gradient?: boolean): NDArray;

    /**
     * Calculates the minimal eigenvalue of gradient matrices for corner detection.
     *
     * cv2: cornerMinEigenVal(src, blockSize[, dst[, ksize[, borderType]]]) -> dst
     */
    function cornerMinEigenVal(src: NDArray | number | number[], blockSize: number, dst?: NDArray | null, ksize?: number, borderType?: number): NDArray;

    /**
     * Harris corner detector.
     *
     * cv2: cornerHarris(src, blockSize, ksize, k[, dst[, borderType]]) -> dst
     */
    function cornerHarris(src: NDArray | number | number[], blockSize: number, ksize: number, k: number, dst?: NDArray | null, borderType?: number): NDArray;

    /**
     * Calculates eigenvalues and eigenvectors of image blocks for corner detection.
     *
     * cv2: cornerEigenValsAndVecs(src, blockSize, ksize[, dst[, borderType]]) -> dst
     */
    function cornerEigenValsAndVecs(src: NDArray | number | number[], blockSize: number, ksize: number, dst?: NDArray | null, borderType?: number): NDArray;

    /**
     * Calculates a feature map for corner detection.
     *
     * cv2: preCornerDetect(src, ksize[, dst[, borderType]]) -> dst
     */
    function preCornerDetect(src: NDArray | number | number[], ksize: number, dst?: NDArray | null, borderType?: number): NDArray;

    /**
     * Refines the corner locations.
     *
     * cv2: cornerSubPix(image, corners, winSize, zeroZone, criteria) -> corners
     */
    function cornerSubPix(image: NDArray | number | number[], corners: NDArray | number | number[], winSize: Size, zeroZone: Size, criteria: TermCriteria): NDArray;

    /**
     * Determines strong corners on an image.
     *
     * cv2: goodFeaturesToTrack(image, maxCorners, qualityLevel, minDistance[, corners[, mask[, blockSize[, useHarrisDetector[, k]]]]]) -> corners
     */
    function goodFeaturesToTrack(image: NDArray | number | number[], maxCorners: number, qualityLevel: number, minDistance: number, corners?: NDArray | null, mask?: NDArray | number | number[], blockSize?: number, useHarrisDetector?: boolean, k?: number): NDArray;

    /**
     * Determines strong corners on an image.
     *
     * cv2: goodFeaturesToTrack(image, maxCorners, qualityLevel, minDistance, mask, blockSize, gradientSize[, corners[, useHarrisDetector[, k]]]) -> corners
     */
    function goodFeaturesToTrack(image: NDArray | number | number[], maxCorners: number, qualityLevel: number, minDistance: number, mask: NDArray | number | number[], blockSize: number, gradientSize: number, corners?: NDArray | null, useHarrisDetector?: boolean, k?: number): NDArray;

    /**
     * Same as above, but returns also quality measure of the detected corners.
     *
     * cv2: goodFeaturesToTrackWithQuality(image, maxCorners, qualityLevel, minDistance, mask[, corners[, cornersQuality[, blockSize[, gradientSize[, useHarrisDetector[, k]]]]]]) -> corners, cornersQuality
     */
    function goodFeaturesToTrackWithQuality(image: NDArray | number | number[], maxCorners: number, qualityLevel: number, minDistance: number, mask: NDArray | number | number[], corners?: NDArray | null, cornersQuality?: NDArray | null, blockSize?: number, gradientSize?: number, useHarrisDetector?: boolean, k?: number): [NDArray, NDArray];

    /**
     * Finds lines in a binary image using the standard Hough transform.
     *
     * cv2: HoughLines(image, rho, theta, threshold[, lines[, srn[, stn[, min_theta[, max_theta[, use_edgeval]]]]]]) -> lines
     */
    function HoughLines(image: NDArray | number | number[], rho: number, theta: number, threshold: number, lines?: NDArray | null, srn?: number, stn?: number, min_theta?: number, max_theta?: number, use_edgeval?: boolean): NDArray;

    /**
     * Finds line segments in a binary image using the probabilistic Hough transform.
     *
     * cv2: HoughLinesP(image, rho, theta, threshold[, lines[, minLineLength[, maxLineGap]]]) -> lines
     */
    function HoughLinesP(image: NDArray | number | number[], rho: number, theta: number, threshold: number, lines?: NDArray | null, minLineLength?: number, maxLineGap?: number): NDArray;

    /**
     * Finds lines in a set of points using the standard Hough transform.
     *
     * cv2: HoughLinesPointSet(point, lines_max, threshold, min_rho, max_rho, rho_step, min_theta, max_theta, theta_step[, lines]) -> lines
     */
    function HoughLinesPointSet(point: NDArray | number | number[], lines_max: number, threshold: number, min_rho: number, max_rho: number, rho_step: number, min_theta: number, max_theta: number, theta_step: number, lines?: NDArray | null): NDArray;

    /**
     * Finds circles in a grayscale image using the Hough transform.
     *
     * cv2: HoughCircles(image, method, dp, minDist[, circles[, param1[, param2[, minRadius[, maxRadius]]]]]) -> circles
     */
    function HoughCircles(image: NDArray | number | number[], method: number, dp: number, minDist: number, circles?: NDArray | null, param1?: number, param2?: number, minRadius?: number, maxRadius?: number): NDArray;

    /**
     * Erodes an image by using a specific structuring element.
     *
     * cv2: erode(src, kernel[, dst[, anchor[, iterations[, borderType[, borderValue]]]]]) -> dst
     */
    function erode(src: NDArray | number | number[], kernel: NDArray | number | number[], dst?: NDArray | null, anchor?: Point, iterations?: number, borderType?: number, borderValue?: Scalar): NDArray;

    /**
     * Dilates an image by using a specific structuring element.
     *
     * cv2: dilate(src, kernel[, dst[, anchor[, iterations[, borderType[, borderValue]]]]]) -> dst
     */
    function dilate(src: NDArray | number | number[], kernel: NDArray | number | number[], dst?: NDArray | null, anchor?: Point, iterations?: number, borderType?: number, borderValue?: Scalar): NDArray;

    /**
     * Performs advanced morphological transformations.
     *
     * cv2: morphologyEx(src, op, kernel[, dst[, anchor[, iterations[, borderType[, borderValue]]]]]) -> dst
     */
    function morphologyEx(src: NDArray | number | number[], op: number, kernel: NDArray | number | number[], dst?: NDArray | null, anchor?: Point, iterations?: number, borderType?: number, borderValue?: Scalar): NDArray;

    /**
     * Resizes an image.
     *
     * cv2: resize(src, dsize[, dst[, fx[, fy[, interpolation]]]]) -> dst
     */
    function resize(src: NDArray | number | number[], dsize: Size, dst?: NDArray | null, fx?: number, fy?: number, interpolation?: number): NDArray;

    /**
     * Applies an affine transformation to an image.
     *
     * cv2: warpAffine(src, M, dsize[, dst[, flags[, borderMode[, borderValue]]]]) -> dst
     */
    function warpAffine(src: NDArray | number | number[], M: NDArray | number | number[], dsize: Size, dst?: NDArray | null, flags?: number, borderMode?: number, borderValue?: Scalar): NDArray;

    /**
     * Applies a perspective transformation to an image.
     *
     * cv2: warpPerspective(src, M, dsize[, dst[, flags[, borderMode[, borderValue]]]]) -> dst
     */
    function warpPerspective(src: NDArray | number | number[], M: NDArray | number | number[], dsize: Size, dst?: NDArray | null, flags?: number, borderMode?: number, borderValue?: Scalar): NDArray;

    /**
     * Applies a generic geometrical transformation to an image.
     *
     * cv2: remap(src, map1, map2, interpolation[, dst[, borderMode[, borderValue]]]) -> dst
     */
    function remap(src: NDArray | number | number[], map1: NDArray | number | number[], map2: NDArray | number | number[], interpolation: number, dst?: NDArray | null, borderMode?: number, borderValue?: Scalar): NDArray;

    /**
     * Converts image transformation maps from one representation to another.
     *
     * cv2: convertMaps(map1, map2, dstmap1type[, dstmap1[, dstmap2[, nninterpolation]]]) -> dstmap1, dstmap2
     */
    function convertMaps(map1: NDArray | number | number[], map2: NDArray | number | number[], dstmap1type: number, dstmap1?: NDArray | null, dstmap2?: NDArray | null, nninterpolation?: boolean): [NDArray, NDArray];

    /**
     * Calculates an affine matrix of 2D rotation.
     *
     * cv2: getRotationMatrix2D(center, angle, scale) -> retval
     */
    function getRotationMatrix2D(center: Point, angle: number, scale: number): NDArray;

    /**
     * Inverts an affine transformation.
     *
     * cv2: invertAffineTransform(M[, iM]) -> iM
     */
    function invertAffineTransform(M: NDArray | number | number[], iM?: NDArray | null): NDArray;

    /**
     * Calculates a perspective transform from four pairs of the corresponding points.
     *
     * cv2: getPerspectiveTransform(src, dst[, solveMethod]) -> retval
     */
    function getPerspectiveTransform(src: NDArray | number | number[], dst: NDArray | number | number[], solveMethod?: number): NDArray;

    /**
     * getAffineTransform
     *
     * cv2: getAffineTransform(src, dst) -> retval
     */
    function getAffineTransform(src: NDArray | number | number[], dst: NDArray | number | number[]): NDArray;

    /**
     * Retrieves a pixel rectangle from an image with sub-pixel accuracy.
     *
     * cv2: getRectSubPix(image, patchSize, center[, patch[, patchType]]) -> patch
     */
    function getRectSubPix(image: NDArray | number | number[], patchSize: Size, center: Point, patch?: NDArray | null, patchType?: number): NDArray;

    /**
     * Remaps an image to semilog-polar coordinates space.
     *
     * cv2: logPolar(src, center, M, flags[, dst]) -> dst
     */
    function logPolar(src: NDArray | number | number[], center: Point, M: number, flags: number, dst?: NDArray | null): NDArray;

    /**
     * Remaps an image to polar coordinates space.
     *
     * cv2: linearPolar(src, center, maxRadius, flags[, dst]) -> dst
     */
    function linearPolar(src: NDArray | number | number[], center: Point, maxRadius: number, flags: number, dst?: NDArray | null): NDArray;

    /**
     * \brief Remaps an image to polar or semilog-polar coordinates space
     *
     * cv2: warpPolar(src, dsize, center, maxRadius, flags[, dst]) -> dst
     */
    function warpPolar(src: NDArray | number | number[], dsize: Size, center: Point, maxRadius: number, flags: number, dst?: NDArray | null): NDArray;

    /**
     * Calculates the integral of an image.
     *
     * cv2: integral3(src[, sum[, sqsum[, tilted[, sdepth[, sqdepth]]]]]) -> sum, sqsum, tilted
     */
    function integral3(src: NDArray | number | number[], sum?: NDArray | null, sqsum?: NDArray | null, tilted?: NDArray | null, sdepth?: number, sqdepth?: number): [NDArray, NDArray, NDArray];

    /**
     * integral
     *
     * cv2: integral(src[, sum[, sdepth]]) -> sum
     */
    function integral(src: NDArray | number | number[], sum?: NDArray | null, sdepth?: number): NDArray;

    /**
     * integral2
     *
     * cv2: integral2(src[, sum[, sqsum[, sdepth[, sqdepth]]]]) -> sum, sqsum
     */
    function integral2(src: NDArray | number | number[], sum?: NDArray | null, sqsum?: NDArray | null, sdepth?: number, sqdepth?: number): [NDArray, NDArray];

    /**
     * Adds an image to the accumulator image.
     *
     * cv2: accumulate(src, dst[, mask]) -> dst
     */
    function accumulate(src: NDArray | number | number[], dst: NDArray | number | number[], mask?: NDArray | number | number[]): NDArray;

    /**
     * Adds the square of a source image to the accumulator image.
     *
     * cv2: accumulateSquare(src, dst[, mask]) -> dst
     */
    function accumulateSquare(src: NDArray | number | number[], dst: NDArray | number | number[], mask?: NDArray | number | number[]): NDArray;

    /**
     * Adds the per-element product of two input images to the accumulator image.
     *
     * cv2: accumulateProduct(src1, src2, dst[, mask]) -> dst
     */
    function accumulateProduct(src1: NDArray | number | number[], src2: NDArray | number | number[], dst: NDArray | number | number[], mask?: NDArray | number | number[]): NDArray;

    /**
     * Updates a running average.
     *
     * cv2: accumulateWeighted(src, dst, alpha[, mask]) -> dst
     */
    function accumulateWeighted(src: NDArray | number | number[], dst: NDArray | number | number[], alpha: number, mask?: NDArray | number | number[]): NDArray;

    /**
     * The function is used to detect translational shifts that occur between two images.
     *
     * cv2: phaseCorrelate(src1, src2[, window]) -> retval, response
     */
    function phaseCorrelate(src1: NDArray | number | number[], src2: NDArray | number | number[], window?: NDArray | number | number[]): [Point, number];

    /**
     * Detects translational shifts between two images.
     *
     * cv2: phaseCorrelateIterative(src1, src2[, L2size[, maxIters]]) -> retval
     */
    function phaseCorrelateIterative(src1: NDArray | number | number[], src2: NDArray | number | number[], L2size?: number, maxIters?: number): Point;

    /**
     * This function computes a Hanning window coefficients in two dimensions.
     *
     * cv2: createHanningWindow(winSize, type[, dst]) -> dst
     */
    function createHanningWindow(winSize: Size, type: number, dst?: NDArray | null): NDArray;

    /**
     * Performs the per-element division of the first Fourier spectrum by the second Fourier spectrum.
     *
     * cv2: divSpectrums(a, b, flags[, c[, conjB]]) -> c
     */
    function divSpectrums(a: NDArray | number | number[], b: NDArray | number | number[], flags: number, c?: NDArray | null, conjB?: boolean): NDArray;

    /**
     * Applies a fixed-level threshold to each array element.
     *
     * cv2: threshold(src, thresh, maxval, type[, dst]) -> retval, dst
     */
    function threshold(src: NDArray | number | number[], thresh: number, maxval: number, type: number, dst?: NDArray | null): [number, NDArray];

    /**
     * Same as #threshold, but with an optional mask
     *
     * cv2: thresholdWithMask(src, dst, mask, thresh, maxval, type) -> retval, dst
     */
    function thresholdWithMask(src: NDArray | number | number[], dst: NDArray | number | number[], mask: NDArray | number | number[], thresh: number, maxval: number, type: number): [number, NDArray];

    /**
     * Applies an adaptive threshold to an array.
     *
     * cv2: adaptiveThreshold(src, maxValue, adaptiveMethod, thresholdType, blockSize, C[, dst]) -> dst
     */
    function adaptiveThreshold(src: NDArray | number | number[], maxValue: number, adaptiveMethod: number, thresholdType: number, blockSize: number, C: number, dst?: NDArray | null): NDArray;

    /**
     * Blurs an image and downsamples it.
     *
     * cv2: pyrDown(src[, dst[, dstsize[, borderType]]]) -> dst
     */
    function pyrDown(src: NDArray | number | number[], dst?: NDArray | null, dstsize?: Size, borderType?: number): NDArray;

    /**
     * Upsamples an image and then blurs it.
     *
     * cv2: pyrUp(src[, dst[, dstsize[, borderType]]]) -> dst
     */
    function pyrUp(src: NDArray | number | number[], dst?: NDArray | null, dstsize?: Size, borderType?: number): NDArray;

    /**
     * calcHist
     *
     * cv2: calcHist(images, channels, mask, histSize, ranges[, hist[, accumulate]]) -> hist
     */
    function calcHist(images: NDArray[], channels: number[], mask: NDArray | number | number[], histSize: number[], ranges: number[], hist?: NDArray | null, accumulate?: boolean): NDArray;

    /**
     * calcBackProject
     *
     * cv2: calcBackProject(images, channels, hist, ranges, scale[, dst]) -> dst
     */
    function calcBackProject(images: NDArray[], channels: number[], hist: NDArray | number | number[], ranges: number[], scale: number, dst?: NDArray | null): NDArray;

    /**
     * Compares two histograms.
     *
     * cv2: compareHist(H1, H2, method) -> retval
     */
    function compareHist(H1: NDArray | number | number[], H2: NDArray | number | number[], method: number): number;

    /**
     * Equalizes the histogram of a grayscale image.
     *
     * cv2: equalizeHist(src[, dst]) -> dst
     */
    function equalizeHist(src: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Creates a smart pointer to a cv::CLAHE class and initializes it.
     *
     * cv2: createCLAHE([clipLimit[, tileGridSize]]) -> retval
     */
    function createCLAHE(clipLimit?: number, tileGridSize?: Size): CLAHE;

    /**
     * Performs a marker-based image segmentation using the watershed algorithm.
     *
     * cv2: watershed(image, markers) -> markers
     */
    function watershed(image: NDArray | number | number[], markers: NDArray | number | number[]): NDArray;

    /**
     * Performs initial step of meanshift segmentation of an image.
     *
     * cv2: pyrMeanShiftFiltering(src, sp, sr[, dst[, maxLevel[, termcrit]]]) -> dst
     */
    function pyrMeanShiftFiltering(src: NDArray | number | number[], sp: number, sr: number, dst?: NDArray | null, maxLevel?: number, termcrit?: TermCriteria): NDArray;

    /**
     * Runs the GrabCut algorithm.
     *
     * cv2: grabCut(img, mask, rect, bgdModel, fgdModel, iterCount[, mode]) -> mask, bgdModel, fgdModel
     */
    function grabCut(img: NDArray | number | number[], mask: NDArray | number | number[], rect: Rect, bgdModel: NDArray | number | number[], fgdModel: NDArray | number | number[], iterCount: number, mode?: number): [NDArray, NDArray, NDArray];

    /**
     * Calculates the distance to the closest zero pixel for each pixel of the source image.
     *
     * cv2: distanceTransformWithLabels(src, distanceType, maskSize[, dst[, labels[, labelType]]]) -> dst, labels
     */
    function distanceTransformWithLabels(src: NDArray | number | number[], distanceType: number, maskSize: number, dst?: NDArray | null, labels?: NDArray | null, labelType?: number): [NDArray, NDArray];

    /**
     * src 8-bit, single-channel (binary) source image.
     *  dst Output image with calculated distances. It is a 8-bit or 32-bit floating-point,
     * single-channel image of the same size as src .
     *  distanceType Type of distance, see #DistanceTypes
     *  maskSize Size of the distance transform mask, see #DistanceTransformMasks. In case of the
     * #DIST_L1 or #DIST_C distance type, the parameter is forced to 3 because a \f$3\times 3\f$ mask gives
     * the same result as \f$5\times 5\f$ or any larger aperture.
     *  dstType Type of output image. It can be CV_8U or CV_32F. Type CV_8U can be used only for
     * the first variant of the function and distanceType == #DIST_L1.
     *
     * cv2: distanceTransform(src, distanceType, maskSize[, dst[, dstType]]) -> dst
     */
    function distanceTransform(src: NDArray | number | number[], distanceType: number, maskSize: number, dst?: NDArray | null, dstType?: number): NDArray;

    /**
     * Fills a connected component with the given color.
     *
     * cv2: floodFill(image, mask, seedPoint, newVal[, loDiff[, upDiff[, flags]]]) -> retval, image, mask, rect
     */
    function floodFill(image: NDArray | number | number[], mask: NDArray | number | number[], seedPoint: Point, newVal: Scalar, loDiff?: Scalar, upDiff?: Scalar, flags?: number): [number, NDArray, NDArray, Rect];

    /**
     * blendLinear
     *
     * cv2: blendLinear(src1, src2, weights1, weights2[, dst]) -> dst
     */
    function blendLinear(src1: NDArray | number | number[], src2: NDArray | number | number[], weights1: NDArray | number | number[], weights2: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Converts an image from one color space to another.
     *
     * cv2: cvtColor(src, code[, dst[, dstCn[, hint]]]) -> dst
     */
    function cvtColor(src: NDArray | number | number[], code: number, dst?: NDArray | null, dstCn?: number, hint?: number): NDArray;

    /**
     * Converts an image from one color space to another where the source image is
     * stored in two planes.
     *
     * cv2: cvtColorTwoPlane(src1, src2, code[, dst[, hint]]) -> dst
     */
    function cvtColorTwoPlane(src1: NDArray | number | number[], src2: NDArray | number | number[], code: number, dst?: NDArray | null, hint?: number): NDArray;

    /**
     * main function for all demosaicing processes
     *
     * cv2: demosaicing(src, code[, dst[, dstCn]]) -> dst
     */
    function demosaicing(src: NDArray | number | number[], code: number, dst?: NDArray | null, dstCn?: number): NDArray;

    /**
     * Calculates all of the moments up to the third order of a polygon or rasterized shape.
     *
     * cv2: moments(array[, binaryImage]) -> retval
     */
    function moments(array: NDArray | number | number[], binaryImage?: boolean): Moments;

    /**
     * Compares a template against overlapped image regions.
     *
     * cv2: matchTemplate(image, templ, method[, result[, mask]]) -> result
     */
    function matchTemplate(image: NDArray | number | number[], templ: NDArray | number | number[], method: number, result?: NDArray | null, mask?: NDArray | number | number[]): NDArray;

    /**
     * computes the connected components labeled image of boolean image
     *
     * cv2: connectedComponentsWithAlgorithm(image, connectivity, ltype, ccltype[, labels]) -> retval, labels
     */
    function connectedComponentsWithAlgorithm(image: NDArray | number | number[], connectivity: number, ltype: number, ccltype: number, labels?: NDArray | null): [number, NDArray];

    /**
     * connectedComponents
     *
     * cv2: connectedComponents(image[, labels[, connectivity[, ltype]]]) -> retval, labels
     */
    function connectedComponents(image: NDArray | number | number[], labels?: NDArray | null, connectivity?: number, ltype?: number): [number, NDArray];

    /**
     * computes the connected components labeled image of boolean image and also produces a statistics output for each label
     *
     * cv2: connectedComponentsWithStatsWithAlgorithm(image, connectivity, ltype, ccltype[, labels[, stats[, centroids]]]) -> retval, labels, stats, centroids
     */
    function connectedComponentsWithStatsWithAlgorithm(image: NDArray | number | number[], connectivity: number, ltype: number, ccltype: number, labels?: NDArray | null, stats?: NDArray | null, centroids?: NDArray | null): [number, NDArray, NDArray, NDArray];

    /**
     * image the 8-bit single-channel image to be labeled
     *  labels destination labeled image
     *  stats statistics output for each label, including the background label.
     * Statistics are accessed via stats(label, COLUMN) where COLUMN is one of
     * #ConnectedComponentsTypes, selecting the statistic. The data type is CV_32S.
     *  centroids centroid output for each label, including the background label. Centroids are
     * accessed via centroids(label, 0) for x and centroids(label, 1) for y. The data type CV_64F.
     *  connectivity 8 or 4 for 8-way or 4-way connectivity respectively
     *  ltype output image label type. Currently CV_32S and CV_16U are supported.
     *
     * cv2: connectedComponentsWithStats(image[, labels[, stats[, centroids[, connectivity[, ltype]]]]]) -> retval, labels, stats, centroids
     */
    function connectedComponentsWithStats(image: NDArray | number | number[], labels?: NDArray | null, stats?: NDArray | null, centroids?: NDArray | null, connectivity?: number, ltype?: number): [number, NDArray, NDArray, NDArray];

    /**
     * Finds contours in a binary image.
     *
     * cv2: findContours(image, mode, method[, contours[, hierarchy[, offset]]]) -> contours, hierarchy
     */
    function findContours(image: NDArray | number | number[], mode: number, method: number, contours?: NDArray[] | null, hierarchy?: NDArray | null, offset?: Point): [NDArray[], NDArray];

    /**
     * findContoursLinkRuns
     *
     * cv2: findContoursLinkRuns(image[, contours[, hierarchy]]) -> contours, hierarchy
     */
    function findContoursLinkRuns(image: NDArray | number | number[], contours?: NDArray[] | null, hierarchy?: NDArray | null): [NDArray[], NDArray];

    /**
     * findContoursLinkRuns
     *
     * cv2: findContoursLinkRuns(image[, contours]) -> contours
     */
    function findContoursLinkRuns(image: NDArray | number | number[], contours?: NDArray[] | null): NDArray[];

    /**
     * Approximates a polygonal curve(s) with the specified precision.
     *
     * cv2: approxPolyDP(curve, epsilon, closed[, approxCurve]) -> approxCurve
     */
    function approxPolyDP(curve: NDArray | number | number[], epsilon: number, closed: boolean, approxCurve?: NDArray | null): NDArray;

    /**
     * Approximates a polygon with a convex hull with a specified accuracy and number of sides.
     *
     * cv2: approxPolyN(curve, nsides[, approxCurve[, epsilon_percentage[, ensure_convex]]]) -> approxCurve
     */
    function approxPolyN(curve: NDArray | number | number[], nsides: number, approxCurve?: NDArray | null, epsilon_percentage?: number, ensure_convex?: boolean): NDArray;

    /**
     * Calculates a contour perimeter or a curve length.
     *
     * cv2: arcLength(curve, closed) -> retval
     */
    function arcLength(curve: NDArray | number | number[], closed: boolean): number;

    /**
     * Calculates the up-right bounding rectangle of a point set or non-zero pixels of gray-scale image.
     *
     * cv2: boundingRect(array) -> retval
     */
    function boundingRect(array: NDArray | number | number[]): Rect;

    /**
     * Calculates a contour area.
     *
     * cv2: contourArea(contour[, oriented]) -> retval
     */
    function contourArea(contour: NDArray | number | number[], oriented?: boolean): number;

    /**
     * Finds a rotated rectangle of the minimum area enclosing the input 2D point set.
     *
     * cv2: minAreaRect(points) -> retval
     */
    function minAreaRect(points: NDArray | number | number[]): RotatedRect;

    /**
     * Finds the four vertices of a rotated rect. Useful to draw the rotated rectangle.
     *
     * cv2: boxPoints(box[, points]) -> points
     */
    function boxPoints(box: RotatedRect, points?: NDArray | null): NDArray;

    /**
     * Finds a circle of the minimum area enclosing a 2D point set.
     *
     * cv2: minEnclosingCircle(points) -> center, radius
     */
    function minEnclosingCircle(points: NDArray | number | number[]): [Point, number];

    /**
     * Finds a triangle of minimum area enclosing a 2D point set and returns its area.
     *
     * cv2: minEnclosingTriangle(points[, triangle]) -> retval, triangle
     */
    function minEnclosingTriangle(points: NDArray | number | number[], triangle?: NDArray | null): [number, NDArray];

    /**
     * Finds a convex polygon of minimum area enclosing a 2D point set and returns its area.
     *
     * cv2: minEnclosingConvexPolygon(points, k[, polygon]) -> retval, polygon
     */
    function minEnclosingConvexPolygon(points: NDArray | number | number[], k: number, polygon?: NDArray | null): [number, NDArray];

    /**
     * Compares two shapes.
     *
     * cv2: matchShapes(contour1, contour2, method, parameter) -> retval
     */
    function matchShapes(contour1: NDArray | number | number[], contour2: NDArray | number | number[], method: number, parameter: number): number;

    /**
     * Finds the convex hull of a point set.
     *
     * cv2: convexHull(points[, hull[, clockwise[, returnPoints]]]) -> hull
     */
    function convexHull(points: NDArray | number | number[], hull?: NDArray | null, clockwise?: boolean, returnPoints?: boolean): NDArray;

    /**
     * Finds the convexity defects of a contour.
     *
     * cv2: convexityDefects(contour, convexhull[, convexityDefects]) -> convexityDefects
     */
    function convexityDefects(contour: NDArray | number | number[], convexhull: NDArray | number | number[], convexityDefects?: NDArray | null): NDArray;

    /**
     * Tests a contour convexity.
     *
     * cv2: isContourConvex(contour) -> retval
     */
    function isContourConvex(contour: NDArray | number | number[]): boolean;

    /**
     * Finds intersection of two convex polygons
     *
     * cv2: intersectConvexConvex(p1, p2[, p12[, handleNested]]) -> retval, p12
     */
    function intersectConvexConvex(p1: NDArray | number | number[], p2: NDArray | number | number[], p12?: NDArray | null, handleNested?: boolean): [number, NDArray];

    /**
     * Fits an ellipse around a set of 2D points.
     *
     * cv2: fitEllipse(points) -> retval
     */
    function fitEllipse(points: NDArray | number | number[]): RotatedRect;

    /**
     * Fits an ellipse around a set of 2D points.
     *
     * cv2: fitEllipseAMS(points) -> retval
     */
    function fitEllipseAMS(points: NDArray | number | number[]): RotatedRect;

    /**
     * Fits an ellipse around a set of 2D points.
     *
     * cv2: fitEllipseDirect(points) -> retval
     */
    function fitEllipseDirect(points: NDArray | number | number[]): RotatedRect;

    /**
     * Compute for each 2d point the nearest 2d point located on a given ellipse.
     *
     * cv2: getClosestEllipsePoints(ellipse_params, points[, closest_pts]) -> closest_pts
     */
    function getClosestEllipsePoints(ellipse_params: RotatedRect, points: NDArray | number | number[], closest_pts?: NDArray | null): NDArray;

    /**
     * Fits a line to a 2D or 3D point set.
     *
     * cv2: fitLine(points, distType, param, reps, aeps[, line]) -> line
     */
    function fitLine(points: NDArray | number | number[], distType: number, param: number, reps: number, aeps: number, line?: NDArray | null): NDArray;

    /**
     * Performs a point-in-contour test.
     *
     * cv2: pointPolygonTest(contour, pt, measureDist) -> retval
     */
    function pointPolygonTest(contour: NDArray | number | number[], pt: Point, measureDist: boolean): number;

    /**
     * Finds out if there is any intersection between two rotated rectangles.
     *
     * cv2: rotatedRectangleIntersection(rect1, rect2[, intersectingRegion]) -> retval, intersectingRegion
     */
    function rotatedRectangleIntersection(rect1: RotatedRect, rect2: RotatedRect, intersectingRegion?: NDArray | null): [number, NDArray];

    /**
     * Creates a smart pointer to a cv::GeneralizedHoughBallard class and initializes it.
     *
     * cv2: createGeneralizedHoughBallard() -> retval
     */
    function createGeneralizedHoughBallard(): GeneralizedHoughBallard;

    /**
     * Creates a smart pointer to a cv::GeneralizedHoughGuil class and initializes it.
     *
     * cv2: createGeneralizedHoughGuil() -> retval
     */
    function createGeneralizedHoughGuil(): GeneralizedHoughGuil;

    /**
     * Applies a GNU Octave/MATLAB equivalent colormap on a given image.
     *
     * cv2: applyColorMap(src, colormap[, dst]) -> dst
     */
    function applyColorMap(src: NDArray | number | number[], colormap: number, dst?: NDArray | null): NDArray;

    /**
     * Applies a GNU Octave/MATLAB equivalent colormap on a given image.
     *
     * cv2: applyColorMap(src, userColor[, dst]) -> dst
     */
    function applyColorMap(src: NDArray | number | number[], userColor: NDArray | number | number[], dst?: NDArray | null): NDArray;

    /**
     * Draws a line segment connecting two points.
     *
     * cv2: line(img, pt1, pt2, color[, thickness[, lineType[, shift]]]) -> img
     */
    function line(img: NDArray | number | number[], pt1: Point, pt2: Point, color: Scalar, thickness?: number, lineType?: number, shift?: number): NDArray;

    /**
     * Draws an arrow segment pointing from the first point to the second one.
     *
     * cv2: arrowedLine(img, pt1, pt2, color[, thickness[, line_type[, shift[, tipLength]]]]) -> img
     */
    function arrowedLine(img: NDArray | number | number[], pt1: Point, pt2: Point, color: Scalar, thickness?: number, line_type?: number, shift?: number, tipLength?: number): NDArray;

    /**
     * Draws a simple, thick, or filled up-right rectangle.
     *
     * cv2: rectangle(img, pt1, pt2, color[, thickness[, lineType[, shift]]]) -> img
     */
    function rectangle(img: NDArray | number | number[], pt1: Point, pt2: Point, color: Scalar, thickness?: number, lineType?: number, shift?: number): NDArray;

    /**
     * Draws a simple, thick, or filled up-right rectangle.
     *
     * cv2: rectangle(img, rec, color[, thickness[, lineType[, shift]]]) -> img
     */
    function rectangle(img: NDArray | number | number[], rec: Rect, color: Scalar, thickness?: number, lineType?: number, shift?: number): NDArray;

    /**
     * Draws a circle.
     *
     * cv2: circle(img, center, radius, color[, thickness[, lineType[, shift]]]) -> img
     */
    function circle(img: NDArray | number | number[], center: Point, radius: number, color: Scalar, thickness?: number, lineType?: number, shift?: number): NDArray;

    /**
     * Draws a simple or thick elliptic arc or fills an ellipse sector.
     *
     * cv2: ellipse(img, center, axes, angle, startAngle, endAngle, color[, thickness[, lineType[, shift]]]) -> img
     */
    function ellipse(img: NDArray | number | number[], center: Point, axes: Size, angle: number, startAngle: number, endAngle: number, color: Scalar, thickness?: number, lineType?: number, shift?: number): NDArray;

    /**
     * Draws a simple or thick elliptic arc or fills an ellipse sector.
     *
     * cv2: ellipse(img, box, color[, thickness[, lineType]]) -> img
     */
    function ellipse(img: NDArray | number | number[], box: RotatedRect, color: Scalar, thickness?: number, lineType?: number): NDArray;

    /**
     * Draws a marker on a predefined position in an image.
     *
     * cv2: drawMarker(img, position, color[, markerType[, markerSize[, thickness[, line_type]]]]) -> img
     */
    function drawMarker(img: NDArray | number | number[], position: Point, color: Scalar, markerType?: number, markerSize?: number, thickness?: number, line_type?: number): NDArray;

    /**
     * Fills a convex polygon.
     *
     * cv2: fillConvexPoly(img, points, color[, lineType[, shift]]) -> img
     */
    function fillConvexPoly(img: NDArray | number | number[], points: NDArray | number | number[], color: Scalar, lineType?: number, shift?: number): NDArray;

    /**
     * Fills the area bounded by one or more polygons.
     *
     * cv2: fillPoly(img, pts, color[, lineType[, shift[, offset]]]) -> img
     */
    function fillPoly(img: NDArray | number | number[], pts: NDArray[], color: Scalar, lineType?: number, shift?: number, offset?: Point): NDArray;

    /**
     * Draws several polygonal curves.
     *
     * cv2: polylines(img, pts, isClosed, color[, thickness[, lineType[, shift]]]) -> img
     */
    function polylines(img: NDArray | number | number[], pts: NDArray[], isClosed: boolean, color: Scalar, thickness?: number, lineType?: number, shift?: number): NDArray;

    /**
     * Draws contours outlines or filled contours.
     *
     * cv2: drawContours(image, contours, contourIdx, color[, thickness[, lineType[, hierarchy[, maxLevel[, offset]]]]]) -> image
     */
    function drawContours(image: NDArray | number | number[], contours: NDArray[], contourIdx: number, color: Scalar, thickness?: number, lineType?: number, hierarchy?: NDArray | number | number[], maxLevel?: number, offset?: Point): NDArray;

    /**
     * imgRect Image rectangle.
     *  pt1 First line point.
     *  pt2 Second line point.
     *
     * cv2: clipLine(imgRect, pt1, pt2) -> retval, pt1, pt2
     */
    function clipLine(imgRect: Rect, pt1: Point, pt2: Point): [boolean, Point, Point];

    /**
     * Approximates an elliptic arc with a polyline.
     *
     * cv2: ellipse2Poly(center, axes, angle, arcStart, arcEnd, delta) -> pts
     */
    function ellipse2Poly(center: Point, axes: Size, angle: number, arcStart: number, arcEnd: number, delta: number): Point[];

    /**
     * Draws a text string.
     *
     * cv2: putText(img, text, org, fontFace, fontScale, color[, thickness[, lineType[, bottomLeftOrigin]]]) -> img
     */
    function putText(img: NDArray | number | number[], text: string, org: Point, fontFace: number, fontScale: number, color: Scalar, thickness?: number, lineType?: number, bottomLeftOrigin?: boolean): NDArray;

    /**
     * Calculates the width and height of a text string.
     *
     * cv2: getTextSize(text, fontFace, fontScale, thickness) -> retval, baseLine
     */
    function getTextSize(text: string, fontFace: number, fontScale: number, thickness: number): [Size, number];

    /**
     * Calculates the font-specific size to use to achieve a given height in pixels.
     *
     * cv2: getFontScaleFromHeight(fontFace, pixelHeight[, thickness]) -> retval
     */
    function getFontScaleFromHeight(fontFace: number, pixelHeight: number, thickness?: number): number;

    /**
     * groupRectangles
     *
     * cv2: groupRectangles(rectList, groupThreshold[, eps]) -> rectList, weights
     */
    function groupRectangles(rectList: Rect[], groupThreshold: number, eps?: number): [Rect[], number[]];

    /**
     * CLAHE
     */
    class CLAHE {
        private constructor();

        /**
         * Clears the algorithm state
         *
         * cv2: CLAHE.clear()
         */
        clear(): void;

        /**
         * Stores algorithm parameters in a file storage
         *
         * cv2: CLAHE.write(fs)
         */
        write(fs: FileStorage): void;

        /**
         * Stores algorithm parameters in a file storage
         *
         * cv2: CLAHE.write(fs, name)
         */
        write(fs: FileStorage, name: string): void;

        /**
         * Reads algorithm parameters from a file storage
         *
         * cv2: CLAHE.read(fn)
         */
        read(fn: FileNode): void;

        /**
         * Returns true if the Algorithm is empty (e.g. in the very beginning or after unsuccessful read
         *
         * cv2: CLAHE.empty() -> retval
         */
        empty(): boolean;

        /**
         * Returns the algorithm string identifier.
         * This string is used as top level xml/yml node tag when the object is saved to a file or string.
         *
         * cv2: CLAHE.getDefaultName() -> retval
         */
        getDefaultName(): string;

        /**
         * Equalizes the histogram of a grayscale image using Contrast Limited Adaptive Histogram Equalization.
         *
         * cv2: CLAHE.apply(src[, dst]) -> dst
         */
        apply(src: NDArray | number | number[], dst?: NDArray | null): NDArray;

        /**
         * Sets threshold for contrast limiting.
         *
         * cv2: CLAHE.setClipLimit(clipLimit)
         */
        setClipLimit(clipLimit: number): void;

        /**
         * getClipLimit
         *
         * cv2: CLAHE.getClipLimit() -> retval
         */
        getClipLimit(): number;

        /**
         * Sets size of grid for histogram equalization. Input image will be divided into
         *     equally sized rectangular tiles.
         *
         * cv2: CLAHE.setTilesGridSize(tileGridSize)
         */
        setTilesGridSize(tileGridSize: Size): void;

        /**
         * getTilesGridSize
         *
         * cv2: CLAHE.getTilesGridSize() -> retval
         */
        getTilesGridSize(): Size;

        /**
         * Sets bit shift parameter for histogram bins.
         *
         * cv2: CLAHE.setBitShift(bitShift)
         */
        setBitShift(bitShift: number): void;

        /**
         * Returns the bit shift parameter for histogram bins.
         *
         * cv2: CLAHE.getBitShift() -> retval
         */
        getBitShift(): number;

        /**
         * collectGarbage
         *
         * cv2: CLAHE.collectGarbage()
         */
        collectGarbage(): void;

        /**
         * Lets go of the object of OpenCV now (else when it is collected).
         */
        dispose(): void;
    }

    /**
     * LineSegmentDetector
     */
    class LineSegmentDetector {
        private constructor();

        /**
         * Clears the algorithm state
         *
         * cv2: LineSegmentDetector.clear()
         */
        clear(): void;

        /**
         * Stores algorithm parameters in a file storage
         *
         * cv2: LineSegmentDetector.write(fs)
         */
        write(fs: FileStorage): void;

        /**
         * Stores algorithm parameters in a file storage
         *
         * cv2: LineSegmentDetector.write(fs, name)
         */
        write(fs: FileStorage, name: string): void;

        /**
         * Reads algorithm parameters from a file storage
         *
         * cv2: LineSegmentDetector.read(fn)
         */
        read(fn: FileNode): void;

        /**
         * Returns true if the Algorithm is empty (e.g. in the very beginning or after unsuccessful read
         *
         * cv2: LineSegmentDetector.empty() -> retval
         */
        empty(): boolean;

        /**
         * Returns the algorithm string identifier.
         * This string is used as top level xml/yml node tag when the object is saved to a file or string.
         *
         * cv2: LineSegmentDetector.getDefaultName() -> retval
         */
        getDefaultName(): string;

        /**
         * Finds lines in the input image.
         *
         * cv2: LineSegmentDetector.detect(image[, lines[, width[, prec[, nfa]]]]) -> lines, width, prec, nfa
         */
        detect(image: NDArray | number | number[], lines?: NDArray | null, width?: NDArray | null, prec?: NDArray | null, nfa?: NDArray | null): [NDArray, NDArray, NDArray, NDArray];

        /**
         * Draws the line segments on a given image.
         *      image The image, where the lines will be drawn. Should be bigger or equal to the image,
         *     where the lines were found.
         *      lines A vector of the lines that needed to be drawn.
         *
         * cv2: LineSegmentDetector.drawSegments(image, lines) -> image
         */
        drawSegments(image: NDArray | number | number[], lines: NDArray | number | number[]): NDArray;

        /**
         * Draws two groups of lines in blue and red, counting the non overlapping (mismatching) pixels.
         *
         * cv2: LineSegmentDetector.compareSegments(size, lines1, lines2[, image]) -> retval, image
         */
        compareSegments(size: Size, lines1: NDArray | number | number[], lines2: NDArray | number | number[], image?: NDArray | number | number[]): [number, NDArray];

        /**
         * Lets go of the object of OpenCV now (else when it is collected).
         */
        dispose(): void;
    }

    /**
     * GeneralizedHoughBallard
     */
    class GeneralizedHoughBallard {
        private constructor();

        /**
         * Clears the algorithm state
         *
         * cv2: GeneralizedHoughBallard.clear()
         */
        clear(): void;

        /**
         * Stores algorithm parameters in a file storage
         *
         * cv2: GeneralizedHoughBallard.write(fs)
         */
        write(fs: FileStorage): void;

        /**
         * Stores algorithm parameters in a file storage
         *
         * cv2: GeneralizedHoughBallard.write(fs, name)
         */
        write(fs: FileStorage, name: string): void;

        /**
         * Reads algorithm parameters from a file storage
         *
         * cv2: GeneralizedHoughBallard.read(fn)
         */
        read(fn: FileNode): void;

        /**
         * Returns true if the Algorithm is empty (e.g. in the very beginning or after unsuccessful read
         *
         * cv2: GeneralizedHoughBallard.empty() -> retval
         */
        empty(): boolean;

        /**
         * Returns the algorithm string identifier.
         * This string is used as top level xml/yml node tag when the object is saved to a file or string.
         *
         * cv2: GeneralizedHoughBallard.getDefaultName() -> retval
         */
        getDefaultName(): string;

        /**
         * setTemplate
         *
         * cv2: GeneralizedHoughBallard.setTemplate(templ[, templCenter])
         */
        setTemplate(templ: NDArray | number | number[], templCenter?: Point): void;

        /**
         * setTemplate
         *
         * cv2: GeneralizedHoughBallard.setTemplate(edges, dx, dy[, templCenter])
         */
        setTemplate(edges: NDArray | number | number[], dx: NDArray | number | number[], dy: NDArray | number | number[], templCenter?: Point): void;

        /**
         * detect
         *
         * cv2: GeneralizedHoughBallard.detect(image[, positions[, votes]]) -> positions, votes
         */
        detect(image: NDArray | number | number[], positions?: NDArray | null, votes?: NDArray | null): [NDArray, NDArray];

        /**
         * detect
         *
         * cv2: GeneralizedHoughBallard.detect(edges, dx, dy[, positions[, votes]]) -> positions, votes
         */
        detect(edges: NDArray | number | number[], dx: NDArray | number | number[], dy: NDArray | number | number[], positions?: NDArray | null, votes?: NDArray | null): [NDArray, NDArray];

        /**
         * setCannyLowThresh
         *
         * cv2: GeneralizedHoughBallard.setCannyLowThresh(cannyLowThresh)
         */
        setCannyLowThresh(cannyLowThresh: number): void;

        /**
         * getCannyLowThresh
         *
         * cv2: GeneralizedHoughBallard.getCannyLowThresh() -> retval
         */
        getCannyLowThresh(): number;

        /**
         * setCannyHighThresh
         *
         * cv2: GeneralizedHoughBallard.setCannyHighThresh(cannyHighThresh)
         */
        setCannyHighThresh(cannyHighThresh: number): void;

        /**
         * getCannyHighThresh
         *
         * cv2: GeneralizedHoughBallard.getCannyHighThresh() -> retval
         */
        getCannyHighThresh(): number;

        /**
         * setMinDist
         *
         * cv2: GeneralizedHoughBallard.setMinDist(minDist)
         */
        setMinDist(minDist: number): void;

        /**
         * getMinDist
         *
         * cv2: GeneralizedHoughBallard.getMinDist() -> retval
         */
        getMinDist(): number;

        /**
         * setDp
         *
         * cv2: GeneralizedHoughBallard.setDp(dp)
         */
        setDp(dp: number): void;

        /**
         * getDp
         *
         * cv2: GeneralizedHoughBallard.getDp() -> retval
         */
        getDp(): number;

        /**
         * setMaxBufferSize
         *
         * cv2: GeneralizedHoughBallard.setMaxBufferSize(maxBufferSize)
         */
        setMaxBufferSize(maxBufferSize: number): void;

        /**
         * getMaxBufferSize
         *
         * cv2: GeneralizedHoughBallard.getMaxBufferSize() -> retval
         */
        getMaxBufferSize(): number;

        /**
         * setLevels
         *
         * cv2: GeneralizedHoughBallard.setLevels(levels)
         */
        setLevels(levels: number): void;

        /**
         * getLevels
         *
         * cv2: GeneralizedHoughBallard.getLevels() -> retval
         */
        getLevels(): number;

        /**
         * setVotesThreshold
         *
         * cv2: GeneralizedHoughBallard.setVotesThreshold(votesThreshold)
         */
        setVotesThreshold(votesThreshold: number): void;

        /**
         * getVotesThreshold
         *
         * cv2: GeneralizedHoughBallard.getVotesThreshold() -> retval
         */
        getVotesThreshold(): number;

        /**
         * Lets go of the object of OpenCV now (else when it is collected).
         */
        dispose(): void;
    }

    /**
     * GeneralizedHoughGuil
     */
    class GeneralizedHoughGuil {
        private constructor();

        /**
         * Clears the algorithm state
         *
         * cv2: GeneralizedHoughGuil.clear()
         */
        clear(): void;

        /**
         * Stores algorithm parameters in a file storage
         *
         * cv2: GeneralizedHoughGuil.write(fs)
         */
        write(fs: FileStorage): void;

        /**
         * Stores algorithm parameters in a file storage
         *
         * cv2: GeneralizedHoughGuil.write(fs, name)
         */
        write(fs: FileStorage, name: string): void;

        /**
         * Reads algorithm parameters from a file storage
         *
         * cv2: GeneralizedHoughGuil.read(fn)
         */
        read(fn: FileNode): void;

        /**
         * Returns true if the Algorithm is empty (e.g. in the very beginning or after unsuccessful read
         *
         * cv2: GeneralizedHoughGuil.empty() -> retval
         */
        empty(): boolean;

        /**
         * Returns the algorithm string identifier.
         * This string is used as top level xml/yml node tag when the object is saved to a file or string.
         *
         * cv2: GeneralizedHoughGuil.getDefaultName() -> retval
         */
        getDefaultName(): string;

        /**
         * setTemplate
         *
         * cv2: GeneralizedHoughGuil.setTemplate(templ[, templCenter])
         */
        setTemplate(templ: NDArray | number | number[], templCenter?: Point): void;

        /**
         * setTemplate
         *
         * cv2: GeneralizedHoughGuil.setTemplate(edges, dx, dy[, templCenter])
         */
        setTemplate(edges: NDArray | number | number[], dx: NDArray | number | number[], dy: NDArray | number | number[], templCenter?: Point): void;

        /**
         * detect
         *
         * cv2: GeneralizedHoughGuil.detect(image[, positions[, votes]]) -> positions, votes
         */
        detect(image: NDArray | number | number[], positions?: NDArray | null, votes?: NDArray | null): [NDArray, NDArray];

        /**
         * detect
         *
         * cv2: GeneralizedHoughGuil.detect(edges, dx, dy[, positions[, votes]]) -> positions, votes
         */
        detect(edges: NDArray | number | number[], dx: NDArray | number | number[], dy: NDArray | number | number[], positions?: NDArray | null, votes?: NDArray | null): [NDArray, NDArray];

        /**
         * setCannyLowThresh
         *
         * cv2: GeneralizedHoughGuil.setCannyLowThresh(cannyLowThresh)
         */
        setCannyLowThresh(cannyLowThresh: number): void;

        /**
         * getCannyLowThresh
         *
         * cv2: GeneralizedHoughGuil.getCannyLowThresh() -> retval
         */
        getCannyLowThresh(): number;

        /**
         * setCannyHighThresh
         *
         * cv2: GeneralizedHoughGuil.setCannyHighThresh(cannyHighThresh)
         */
        setCannyHighThresh(cannyHighThresh: number): void;

        /**
         * getCannyHighThresh
         *
         * cv2: GeneralizedHoughGuil.getCannyHighThresh() -> retval
         */
        getCannyHighThresh(): number;

        /**
         * setMinDist
         *
         * cv2: GeneralizedHoughGuil.setMinDist(minDist)
         */
        setMinDist(minDist: number): void;

        /**
         * getMinDist
         *
         * cv2: GeneralizedHoughGuil.getMinDist() -> retval
         */
        getMinDist(): number;

        /**
         * setDp
         *
         * cv2: GeneralizedHoughGuil.setDp(dp)
         */
        setDp(dp: number): void;

        /**
         * getDp
         *
         * cv2: GeneralizedHoughGuil.getDp() -> retval
         */
        getDp(): number;

        /**
         * setMaxBufferSize
         *
         * cv2: GeneralizedHoughGuil.setMaxBufferSize(maxBufferSize)
         */
        setMaxBufferSize(maxBufferSize: number): void;

        /**
         * getMaxBufferSize
         *
         * cv2: GeneralizedHoughGuil.getMaxBufferSize() -> retval
         */
        getMaxBufferSize(): number;

        /**
         * setXi
         *
         * cv2: GeneralizedHoughGuil.setXi(xi)
         */
        setXi(xi: number): void;

        /**
         * getXi
         *
         * cv2: GeneralizedHoughGuil.getXi() -> retval
         */
        getXi(): number;

        /**
         * setLevels
         *
         * cv2: GeneralizedHoughGuil.setLevels(levels)
         */
        setLevels(levels: number): void;

        /**
         * getLevels
         *
         * cv2: GeneralizedHoughGuil.getLevels() -> retval
         */
        getLevels(): number;

        /**
         * setAngleEpsilon
         *
         * cv2: GeneralizedHoughGuil.setAngleEpsilon(angleEpsilon)
         */
        setAngleEpsilon(angleEpsilon: number): void;

        /**
         * getAngleEpsilon
         *
         * cv2: GeneralizedHoughGuil.getAngleEpsilon() -> retval
         */
        getAngleEpsilon(): number;

        /**
         * setMinAngle
         *
         * cv2: GeneralizedHoughGuil.setMinAngle(minAngle)
         */
        setMinAngle(minAngle: number): void;

        /**
         * getMinAngle
         *
         * cv2: GeneralizedHoughGuil.getMinAngle() -> retval
         */
        getMinAngle(): number;

        /**
         * setMaxAngle
         *
         * cv2: GeneralizedHoughGuil.setMaxAngle(maxAngle)
         */
        setMaxAngle(maxAngle: number): void;

        /**
         * getMaxAngle
         *
         * cv2: GeneralizedHoughGuil.getMaxAngle() -> retval
         */
        getMaxAngle(): number;

        /**
         * setAngleStep
         *
         * cv2: GeneralizedHoughGuil.setAngleStep(angleStep)
         */
        setAngleStep(angleStep: number): void;

        /**
         * getAngleStep
         *
         * cv2: GeneralizedHoughGuil.getAngleStep() -> retval
         */
        getAngleStep(): number;

        /**
         * setAngleThresh
         *
         * cv2: GeneralizedHoughGuil.setAngleThresh(angleThresh)
         */
        setAngleThresh(angleThresh: number): void;

        /**
         * getAngleThresh
         *
         * cv2: GeneralizedHoughGuil.getAngleThresh() -> retval
         */
        getAngleThresh(): number;

        /**
         * setMinScale
         *
         * cv2: GeneralizedHoughGuil.setMinScale(minScale)
         */
        setMinScale(minScale: number): void;

        /**
         * getMinScale
         *
         * cv2: GeneralizedHoughGuil.getMinScale() -> retval
         */
        getMinScale(): number;

        /**
         * setMaxScale
         *
         * cv2: GeneralizedHoughGuil.setMaxScale(maxScale)
         */
        setMaxScale(maxScale: number): void;

        /**
         * getMaxScale
         *
         * cv2: GeneralizedHoughGuil.getMaxScale() -> retval
         */
        getMaxScale(): number;

        /**
         * setScaleStep
         *
         * cv2: GeneralizedHoughGuil.setScaleStep(scaleStep)
         */
        setScaleStep(scaleStep: number): void;

        /**
         * getScaleStep
         *
         * cv2: GeneralizedHoughGuil.getScaleStep() -> retval
         */
        getScaleStep(): number;

        /**
         * setScaleThresh
         *
         * cv2: GeneralizedHoughGuil.setScaleThresh(scaleThresh)
         */
        setScaleThresh(scaleThresh: number): void;

        /**
         * getScaleThresh
         *
         * cv2: GeneralizedHoughGuil.getScaleThresh() -> retval
         */
        getScaleThresh(): number;

        /**
         * setPosThresh
         *
         * cv2: GeneralizedHoughGuil.setPosThresh(posThresh)
         */
        setPosThresh(posThresh: number): void;

        /**
         * getPosThresh
         *
         * cv2: GeneralizedHoughGuil.getPosThresh() -> retval
         */
        getPosThresh(): number;

        /**
         * Lets go of the object of OpenCV now (else when it is collected).
         */
        dispose(): void;
    }

    /**
     * FileStorage
     */
    class FileStorage {
        /**
         * open()
         *
         * cv2: FileStorage()
         */
        constructor();

        /**
         * open()
         *
         * cv2: FileStorage(filename, flags[, encoding])
         */
        constructor(filename: string, flags: number, encoding?: string);

        /**
         * Checks whether the file is opened.
         *
         * cv2: FileStorage.isOpened() -> retval
         */
        isOpened(): boolean;

        /**
         * Closes the file and releases all the memory buffers.
         *
         * cv2: FileStorage.release()
         */
        release(): void;

        /**
         * Closes the file and releases all the memory buffers.
         *
         * cv2: FileStorage.releaseAndGetString() -> retval
         */
        releaseAndGetString(): string;

        /**
         * Returns the first element of the top-level mapping.
         *       The first element of the top-level mapping.
         *
         * cv2: FileStorage.getFirstTopLevelNode() -> retval
         */
        getFirstTopLevelNode(): FileNode;

        /**
         * Returns the top-level mapping
         *       streamidx Zero-based index of the stream. In most cases there is only one stream in the file.
         *      However, YAML supports multiple streams and so there can be several.
         *       The top-level mapping.
         *
         * cv2: FileStorage.root([streamidx]) -> retval
         */
        root(streamidx?: number): FileNode;

        /**
         * getNode
         *
         * cv2: FileStorage.getNode(nodename) -> retval
         */
        getNode(nodename: string): FileNode;

        /**
         * *  Simplified writing API to use with bindings.
         *      *  name Name of the written object. When writing to sequences (a.k.a. "arrays"), pass an empty string.
         *      *  val Value of the written object.
         *
         * cv2: FileStorage.write(name, val)
         */
        write(name: string, val: number): void;

        /**
         * *  Simplified writing API to use with bindings.
         *      *  name Name of the written object. When writing to sequences (a.k.a. "arrays"), pass an empty string.
         *      *  val Value of the written object.
         *
         * cv2: FileStorage.write(name, val)
         */
        write(name: string, val: number): void;

        /**
         * *  Simplified writing API to use with bindings.
         *      *  name Name of the written object. When writing to sequences (a.k.a. "arrays"), pass an empty string.
         *      *  val Value of the written object.
         *
         * cv2: FileStorage.write(name, val)
         */
        write(name: string, val: string): void;

        /**
         * *  Simplified writing API to use with bindings.
         *      *  name Name of the written object. When writing to sequences (a.k.a. "arrays"), pass an empty string.
         *      *  val Value of the written object.
         *
         * cv2: FileStorage.write(name, val)
         */
        write(name: string, val: NDArray | number | number[]): void;

        /**
         * *  Simplified writing API to use with bindings.
         *      *  name Name of the written object. When writing to sequences (a.k.a. "arrays"), pass an empty string.
         *      *  val Value of the written object.
         *
         * cv2: FileStorage.write(name, val)
         */
        write(name: string, val: string[]): void;

        /**
         * Writes a comment.
         *
         * cv2: FileStorage.writeComment(comment[, append])
         */
        writeComment(comment: string, append?: boolean): void;

        /**
         * Starts to write a nested structure (sequence or a mapping).
         *      name name of the structure. When writing to sequences (a.k.a. "arrays"), pass an empty string.
         *      flags type of the structure (FileNode::MAP or FileNode::SEQ (both with optional FileNode::FLOW)).
         *      typeName optional name of the type you store. The effect of setting this depends on the storage format.
         *     I.e. if the format has a specification for storing type information, this parameter is used.
         *
         * cv2: FileStorage.startWriteStruct(name, flags[, typeName])
         */
        startWriteStruct(name: string, flags: number, typeName?: string): void;

        /**
         * Finishes writing nested structure (should pair startWriteStruct())
         *
         * cv2: FileStorage.endWriteStruct()
         */
        endWriteStruct(): void;

        /**
         * Returns the current format.
         *      *  The current format, see FileStorage::Mode
         *
         * cv2: FileStorage.getFormat() -> retval
         */
        getFormat(): number;

        /**
         * Lets go of the object of OpenCV now (else when it is collected).
         */
        dispose(): void;
    }

    /**
     * FileNode
     */
    class FileNode {
        /**
         * The constructors.
         *
         * cv2: FileNode()
         */
        constructor();

        /**
         * nodename Name of an element in the mapping node.
         *
         * cv2: FileNode.getNode(nodename) -> retval
         */
        getNode(nodename: string): FileNode;

        /**
         * i Index of an element in the sequence node.
         *
         * cv2: FileNode.at(i) -> retval
         */
        at(i: number): FileNode;

        /**
         * Returns keys of a mapping node.
         *       Keys of a mapping node.
         *
         * cv2: FileNode.keys() -> retval
         */
        keys(): string[];

        /**
         * Returns type of the node.
         *       Type of the node. See FileNode::Type
         *
         * cv2: FileNode.type() -> retval
         */
        type(): number;

        /**
         * empty
         *
         * cv2: FileNode.empty() -> retval
         */
        empty(): boolean;

        /**
         * isNone
         *
         * cv2: FileNode.isNone() -> retval
         */
        isNone(): boolean;

        /**
         * isSeq
         *
         * cv2: FileNode.isSeq() -> retval
         */
        isSeq(): boolean;

        /**
         * isMap
         *
         * cv2: FileNode.isMap() -> retval
         */
        isMap(): boolean;

        /**
         * isInt
         *
         * cv2: FileNode.isInt() -> retval
         */
        isInt(): boolean;

        /**
         * isReal
         *
         * cv2: FileNode.isReal() -> retval
         */
        isReal(): boolean;

        /**
         * isString
         *
         * cv2: FileNode.isString() -> retval
         */
        isString(): boolean;

        /**
         * isNamed
         *
         * cv2: FileNode.isNamed() -> retval
         */
        isNamed(): boolean;

        /**
         * name
         *
         * cv2: FileNode.name() -> retval
         */
        name(): string;

        /**
         * size
         *
         * cv2: FileNode.size() -> retval
         */
        size(): number;

        /**
         * rawSize
         *
         * cv2: FileNode.rawSize() -> retval
         */
        rawSize(): number;

        /**
         * Internal method used when reading FileStorage.
         *      Sets the type (int, real or string) and value of the previously created node.
         *
         * cv2: FileNode.real() -> retval
         */
        real(): number;

        /**
         * string
         *
         * cv2: FileNode.string() -> retval
         */
        string(): string;

        /**
         * mat
         *
         * cv2: FileNode.mat() -> retval
         */
        mat(): NDArray;

        /**
         * Lets go of the object of OpenCV now (else when it is collected).
         */
        dispose(): void;
    }

    /**
     * CascadeClassifier
     */
    class CascadeClassifier {
        /**
         * constructor
         *
         * cv2: CascadeClassifier()
         */
        constructor();

        /**
         * Checks whether the classifier has been loaded.
         *
         * cv2: CascadeClassifier.empty() -> retval
         */
        empty(): boolean;

        /**
         * Reads a classifier from a FileStorage node.
         *
         * cv2: CascadeClassifier.read(node) -> retval
         */
        read(node: FileNode): boolean;

        /**
         * Detects objects of different sizes in the input image. The detected objects are returned as a list
         *     of rectangles.
         *
         * cv2: CascadeClassifier.detectMultiScale(image[, scaleFactor[, minNeighbors[, flags[, minSize[, maxSize]]]]]) -> objects
         */
        detectMultiScale(image: NDArray | number | number[], scaleFactor?: number, minNeighbors?: number, flags?: number, minSize?: Size, maxSize?: Size): Rect[];

        /**
         * image Matrix of the type CV_8U containing an image where objects are detected.
         *      objects Vector of rectangles where each rectangle contains the detected object, the
         *     rectangles may be partially outside the original image.
         *      numDetections Vector of detection numbers for the corresponding objects. An object's number
         *     of detections is the number of neighboring positively classified rectangles that were joined
         *     together to form the object.
         *      scaleFactor Parameter specifying how much the image size is reduced at each image scale.
         *      minNeighbors Parameter specifying how many neighbors each candidate rectangle should have
         *     to retain it.
         *      flags Parameter with the same meaning for an old cascade as in the function
         *     cvHaarDetectObjects. It is not used for a new cascade.
         *      minSize Minimum possible object size. Objects smaller than that are ignored.
         *      maxSize Maximum possible object size. Objects larger than that are ignored. If `maxSize == minSize` model is evaluated on single scale.
         *
         * cv2: CascadeClassifier.detectMultiScale2(image[, scaleFactor[, minNeighbors[, flags[, minSize[, maxSize]]]]]) -> objects, numDetections
         */
        detectMultiScale2(image: NDArray | number | number[], scaleFactor?: number, minNeighbors?: number, flags?: number, minSize?: Size, maxSize?: Size): [Rect[], number[]];

        /**
         * This function allows you to retrieve the final stage decision certainty of classification.
         *     For this, one needs to set `outputRejectLevels` on true and provide the `rejectLevels` and `levelWeights` parameter.
         *     For each resulting detection, `levelWeights` will then contain the certainty of classification at the final stage.
         *     This value can then be used to separate strong from weaker classifications.
         *
         * cv2: CascadeClassifier.detectMultiScale3(image[, scaleFactor[, minNeighbors[, flags[, minSize[, maxSize[, outputRejectLevels]]]]]]) -> objects, rejectLevels, levelWeights
         */
        detectMultiScale3(image: NDArray | number | number[], scaleFactor?: number, minNeighbors?: number, flags?: number, minSize?: Size, maxSize?: Size, outputRejectLevels?: boolean): [Rect[], number[], number[]];

        /**
         * isOldFormatCascade
         *
         * cv2: CascadeClassifier.isOldFormatCascade() -> retval
         */
        isOldFormatCascade(): boolean;

        /**
         * getOriginalWindowSize
         *
         * cv2: CascadeClassifier.getOriginalWindowSize() -> retval
         */
        getOriginalWindowSize(): Size;

        /**
         * getFeatureType
         *
         * cv2: CascadeClassifier.getFeatureType() -> retval
         */
        getFeatureType(): number;

        /**
         * Lets go of the object of OpenCV now (else when it is collected).
         */
        dispose(): void;
    }

}
