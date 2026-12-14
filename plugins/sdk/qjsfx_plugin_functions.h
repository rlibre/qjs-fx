/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The QuickJS functions of the table a plugin gets (QjsfxHost of
// qjsfx_plugin.h), listed once and read three times:
//   - qjsfx_plugin.h: a member of QjsfxHost each;
//   - the engine (common/runtime/plugins.cpp): the table filled with them;
//   - qjsfx_plugin_relay.cpp: each one defined in the plugin as a call
//     through the table.
//
// QJSFX_FUNCTION(result, name, parameters, arguments): a function as quickjs.h
// declares it, its parameters, then the same names as arguments.
// QJSFX_THROW(name): a JS_Throw*Error(ctx, format, ...) function (variadic:
// relayed by formatting the message first).
//
// Only real functions: the inline ones of quickjs.h are compiled into the
// plugin, and call some of these (__JS_FreeValue, JS_ToCStringLen2...).
// Adding or changing a line changes the table: raise QJSFX_PLUGIN_ABI.
// No include guard: included several times on purpose.

// ### Runtime, classes, atoms ##################################################

QJSFX_FUNCTION(JSRuntime *, JS_GetRuntime, (JSContext *ctx), (ctx))
QJSFX_FUNCTION(void *, js_malloc, (JSContext *ctx, size_t size), (ctx, size))
QJSFX_FUNCTION(void *, js_mallocz, (JSContext *ctx, size_t size), (ctx, size))
QJSFX_FUNCTION(void, js_free, (JSContext *ctx, void *ptr), (ctx, ptr))
QJSFX_FUNCTION(void, js_free_rt, (JSRuntime *rt, void *ptr), (rt, ptr))
QJSFX_FUNCTION(JSClassID, JS_NewClassID, (JSClassID *pclass_id), (pclass_id))
QJSFX_FUNCTION(int, JS_NewClass, (JSRuntime *rt, JSClassID class_id, const JSClassDef *class_def),
               (rt, class_id, class_def))
QJSFX_FUNCTION(int, JS_IsRegisteredClass, (JSRuntime *rt, JSClassID class_id), (rt, class_id))
QJSFX_FUNCTION(JSValue, JS_GetClassProto, (JSContext *ctx, JSClassID class_id), (ctx, class_id))
QJSFX_FUNCTION(void, JS_SetClassProto, (JSContext *ctx, JSClassID class_id, JSValue obj), (ctx, class_id, obj))
QJSFX_FUNCTION(void, JS_MarkValue, (JSRuntime *rt, JSValueConst val, JS_MarkFunc *mark_func), (rt, val, mark_func))
QJSFX_FUNCTION(JSAtom, JS_NewAtom, (JSContext *ctx, const char *str), (ctx, str))
QJSFX_FUNCTION(void, JS_FreeAtom, (JSContext *ctx, JSAtom v), (ctx, v))
QJSFX_FUNCTION(const char *, JS_AtomToCStringLen, (JSContext *ctx, size_t *plen, JSAtom atom), (ctx, plen, atom))

// ### Values ###################################################################

QJSFX_FUNCTION(void, __JS_FreeValue, (JSContext *ctx, JSValue v), (ctx, v))
QJSFX_FUNCTION(void, __JS_FreeValueRT, (JSRuntime *rt, JSValue v), (rt, v))
QJSFX_FUNCTION(int, JS_ToBool, (JSContext *ctx, JSValueConst val), (ctx, val))
QJSFX_FUNCTION(int, JS_ToInt32, (JSContext *ctx, int32_t *pres, JSValueConst val), (ctx, pres, val))
QJSFX_FUNCTION(int, JS_ToInt64, (JSContext *ctx, int64_t *pres, JSValueConst val), (ctx, pres, val))
QJSFX_FUNCTION(int, JS_ToFloat64, (JSContext *ctx, double *pres, JSValueConst val), (ctx, pres, val))
QJSFX_FUNCTION(JSValue, JS_NewStringLen, (JSContext *ctx, const char *str1, size_t len1), (ctx, str1, len1))
QJSFX_FUNCTION(const char *, JS_ToCStringLen2, (JSContext *ctx, size_t *plen, JSValueConst val1, JS_BOOL cesu8),
               (ctx, plen, val1, cesu8))
QJSFX_FUNCTION(void, JS_FreeCString, (JSContext *ctx, const char *ptr), (ctx, ptr))
QJSFX_FUNCTION(JS_BOOL, JS_IsFunction, (JSContext *ctx, JSValueConst val), (ctx, val))
QJSFX_FUNCTION(int, JS_IsArray, (JSContext *ctx, JSValueConst val), (ctx, val))
QJSFX_FUNCTION(JS_BOOL, JS_IsError, (JSContext *ctx, JSValueConst val), (ctx, val))

// ### Exceptions ###############################################################

QJSFX_FUNCTION(JSValue, JS_Throw, (JSContext *ctx, JSValue obj), (ctx, obj))
QJSFX_FUNCTION(JSValue, JS_GetException, (JSContext *ctx), (ctx))
QJSFX_FUNCTION(JSValue, JS_NewError, (JSContext *ctx), (ctx))
QJSFX_FUNCTION(JSValue, JS_ThrowOutOfMemory, (JSContext *ctx), (ctx))
QJSFX_THROW(JS_ThrowSyntaxError)
QJSFX_THROW(JS_ThrowTypeError)
QJSFX_THROW(JS_ThrowReferenceError)
QJSFX_THROW(JS_ThrowRangeError)
QJSFX_THROW(JS_ThrowInternalError)

// ### Objects and properties ###################################################

QJSFX_FUNCTION(JSValue, JS_NewObject, (JSContext *ctx), (ctx))
QJSFX_FUNCTION(JSValue, JS_NewObjectProtoClass, (JSContext *ctx, JSValueConst proto, JSClassID class_id),
               (ctx, proto, class_id))
QJSFX_FUNCTION(JSValue, JS_NewArray, (JSContext *ctx), (ctx))
QJSFX_FUNCTION(JSValue, JS_GetGlobalObject, (JSContext *ctx), (ctx))
QJSFX_FUNCTION(JSValue, JS_GetPropertyStr, (JSContext *ctx, JSValueConst this_obj, const char *prop),
               (ctx, this_obj, prop))
QJSFX_FUNCTION(JSValue, JS_GetPropertyUint32, (JSContext *ctx, JSValueConst this_obj, uint32_t idx),
               (ctx, this_obj, idx))
QJSFX_FUNCTION(int, JS_SetPropertyStr, (JSContext *ctx, JSValueConst this_obj, const char *prop, JSValue val),
               (ctx, this_obj, prop, val))
QJSFX_FUNCTION(int, JS_SetPropertyUint32, (JSContext *ctx, JSValueConst this_obj, uint32_t idx, JSValue val),
               (ctx, this_obj, idx, val))
QJSFX_FUNCTION(int, JS_DefinePropertyValueStr,
               (JSContext *ctx, JSValueConst this_obj, const char *prop, JSValue val, int flags),
               (ctx, this_obj, prop, val, flags))
QJSFX_FUNCTION(int, JS_DefinePropertyGetSet,
               (JSContext *ctx, JSValueConst this_obj, JSAtom prop, JSValue getter, JSValue setter, int flags),
               (ctx, this_obj, prop, getter, setter, flags))
QJSFX_FUNCTION(int, JS_GetOwnPropertyNames,
               (JSContext *ctx, JSPropertyEnum **ptab, uint32_t *plen, JSValueConst obj, int flags),
               (ctx, ptab, plen, obj, flags))
QJSFX_FUNCTION(void, JS_FreePropertyEnum, (JSContext *ctx, JSPropertyEnum *tab, uint32_t len), (ctx, tab, len))
QJSFX_FUNCTION(void, JS_SetOpaque, (JSValue obj, void *opaque), (obj, opaque))
QJSFX_FUNCTION(void *, JS_GetOpaque, (JSValueConst obj, JSClassID class_id), (obj, class_id))
QJSFX_FUNCTION(void *, JS_GetOpaque2, (JSContext *ctx, JSValueConst obj, JSClassID class_id), (ctx, obj, class_id))

// ### Functions and promises ###################################################

QJSFX_FUNCTION(JSValue, JS_Call,
               (JSContext *ctx, JSValueConst func_obj, JSValueConst this_obj, int argc, JSValueConst *argv),
               (ctx, func_obj, this_obj, argc, argv))
QJSFX_FUNCTION(JSValue, JS_CallConstructor, (JSContext *ctx, JSValueConst func_obj, int argc, JSValueConst *argv),
               (ctx, func_obj, argc, argv))
QJSFX_FUNCTION(JSValue, JS_NewCFunction2,
               (JSContext *ctx, JSCFunction *func, const char *name, int length, JSCFunctionEnum cproto, int magic),
               (ctx, func, name, length, cproto, magic))
QJSFX_FUNCTION(int, JS_SetConstructor, (JSContext *ctx, JSValueConst func_obj, JSValueConst proto),
               (ctx, func_obj, proto))
QJSFX_FUNCTION(int, JS_SetPropertyFunctionList, (JSContext *ctx, JSValueConst obj, const JSCFunctionListEntry *tab, int len),
               (ctx, obj, tab, len))
QJSFX_FUNCTION(JSValue, JS_NewPromiseCapability, (JSContext *ctx, JSValue *resolving_funcs), (ctx, resolving_funcs))

// ### Array buffers and typed arrays ###########################################

QJSFX_FUNCTION(JSValue, JS_NewArrayBuffer,
               (JSContext *ctx, uint8_t *buf, size_t len, JSFreeArrayBufferDataFunc *free_func, void *opaque,
                JS_BOOL is_shared),
               (ctx, buf, len, free_func, opaque, is_shared))
QJSFX_FUNCTION(JSValue, JS_NewArrayBufferCopy, (JSContext *ctx, const uint8_t *buf, size_t len), (ctx, buf, len))
QJSFX_FUNCTION(void, JS_DetachArrayBuffer, (JSContext *ctx, JSValueConst obj), (ctx, obj))
QJSFX_FUNCTION(uint8_t *, JS_GetArrayBuffer, (JSContext *ctx, size_t *psize, JSValueConst obj), (ctx, psize, obj))
QJSFX_FUNCTION(JSValue, JS_NewTypedArray, (JSContext *ctx, int argc, JSValueConst *argv, JSTypedArrayEnum array_type),
               (ctx, argc, argv, array_type))
QJSFX_FUNCTION(JSValue, JS_GetTypedArrayBuffer,
               (JSContext *ctx, JSValueConst obj, size_t *pbyte_offset, size_t *pbyte_length,
                size_t *pbytes_per_element),
               (ctx, obj, pbyte_offset, pbyte_length, pbytes_per_element))

// ### Modules ##################################################################

QJSFX_FUNCTION(JSModuleDef *, JS_NewCModule, (JSContext *ctx, const char *name_str, JSModuleInitFunc *func),
               (ctx, name_str, func))
QJSFX_FUNCTION(int, JS_AddModuleExport, (JSContext *ctx, JSModuleDef *m, const char *name_str), (ctx, m, name_str))
QJSFX_FUNCTION(int, JS_SetModuleExport, (JSContext *ctx, JSModuleDef *m, const char *export_name, JSValue val),
               (ctx, m, export_name, val))
