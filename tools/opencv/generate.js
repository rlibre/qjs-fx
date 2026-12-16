/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The generator of the plugin opencv (doc/design/opencv.md): from the
// declarations OpenCV marks for its bindings (tools/opencv/parse_headers.py,
// OpenCV's own parser), the jsbind code of the functions and constants of
// plugin/opencv, and its typings, with the API of cv2 (OpenCV for Python):
// the same names, the arguments in the same order with the same defaults,
// several results in an array, the function's own value first.
//
//   qjsfx exec tools/opencv/generate.js <declarations.json> <bindings.json> <plugin folder>
//   qjsfx exec tools/opencv/generate.js temp/opencv-decls.json tools/opencv/bindings.json plugins/opencv
//
// Writes <plugin folder>/generated/opencv_functions.cpp (the functions,
// calling the conversions of opencv_convert.h) and <plugin folder>/opencv.d.ts,
// then lists the functions left out and why (a type the plugin does not
// convert).
//
// The arguments of a variant, as cv2 orders them (modules/python/src2/
// gen2.py): the inputs without a default, then the arrays it writes
// (optional: given, the result is written into them), then the inputs with
// a default. Its results: the function's own value, then what it writes
// (arrays, and the numbers or points it returns through pointers).
import * as fs from "sys/fs";
import { join } from "stdlib/path";

// The types of arguments and results the plugin converts: the C++ type of
// the variable, its TypeScript type for an input and for a result. 'array':
// an array OpenCV writes (an optional argument as an output).
const TYPES = {
    "Mat": { cpp: "cv::Mat", input: "NDArray | number | number[]", result: "NDArray", array: true },
    "vector_Mat": { cpp: "std::vector<cv::Mat>", input: "NDArray[]", result: "NDArray[]", array: true },
    "int": { cpp: "int", input: "number", result: "number" },
    "double": { cpp: "double", input: "number", result: "number" },
    "float": { cpp: "float", input: "number", result: "number" },
    "bool": { cpp: "bool", input: "boolean", result: "boolean" },
    "size_t": { cpp: "size_t", input: "number", result: "number" },
    "int64": { cpp: "int64_t", input: null, result: "number" },
    "String": { cpp: "std::string", input: "string", result: "string" },
    "string": { cpp: "std::string", input: "string", result: "string" },
    "c_string": { cpp: "std::string", input: "string", result: "string" },
    "Size": { cpp: "cv::Size", input: "Size", result: "Size" },
    "Size2f": { cpp: "cv::Size2f", input: "Size", result: "Size" },
    "Point": { cpp: "cv::Point", input: "Point", result: "Point" },
    "Point2f": { cpp: "cv::Point2f", input: "Point", result: "Point" },
    "Point2d": { cpp: "cv::Point2d", input: "Point", result: "Point" },
    "Rect": { cpp: "cv::Rect", input: "Rect", result: "Rect" },
    "Rect2f": { cpp: "cv::Rect2f", input: "Rect", result: "Rect" },
    "Rect2d": { cpp: "cv::Rect2d", input: "Rect", result: "Rect" },
    "Scalar": { cpp: "cv::Scalar", input: "Scalar", result: "number[]" },
    "RotatedRect": { cpp: "cv::RotatedRect", input: "RotatedRect", result: "RotatedRect" },
    "TermCriteria": { cpp: "cv::TermCriteria", input: "TermCriteria", result: "TermCriteria" },
    "Moments": { cpp: "cv::Moments", input: null, result: "Moments" },
    "vector_int": { cpp: "std::vector<int>", input: "number[]", result: "number[]" },
    "vector_float": { cpp: "std::vector<float>", input: "number[]", result: "number[]" },
    "vector_double": { cpp: "std::vector<double>", input: "number[]", result: "number[]" },
    "vector_Point": { cpp: "std::vector<cv::Point>", input: "Point[]", result: "Point[]" },
    "vector_Point2f": { cpp: "std::vector<cv::Point2f>", input: "Point[]", result: "Point[]" },
    "vector_Rect": { cpp: "std::vector<cv::Rect>", input: "Rect[]", result: "Rect[]" },
    "vector_String": { cpp: "std::vector<std::string>", input: "string[]", result: "string[]" },
};

// The wrapped classes (bindings.json "classes") are added to TYPES by
// wrappedClasses(): "<Class>" (an object OpenCV takes or gives by value, as
// FileNode) and "Ptr_<Class>" (by its Ptr, as createCLAHE's result), both
// with 'wrapper' (the generated JS class) and 'object' (the OpenCV class).
//
// A view (bindings.json "views": view class -> source class) is an object
// that points into another without owning it, as a FileNode into its
// FileStorage: its JS object holds the Ptr of its source (as an NDArray
// holds its block), set by the methods that give it (those of the source,
// and those of another view of the same source).

// The types OpenCV returns through a pointer argument marked as an output
// (minMaxLoc's double*, floodFill's Rect*): the variable is the pointed type.
const POINTER_OUTPUTS = ["double*", "int*", "Point*", "Rect*"];

// The header of the files written.
const FILE_HEADER = `/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _\` |  | |  (_-< |  _| \\ \\ /  Author: Etienne Cochard + Opus 5.5
 * \\__, | _/ |  /__/ |_|   /_\\_\\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */`;

/**
 * The declarations of the headers 'files' (paths from a module's include
 * folder), from the parsed headers 'headers'.
 */
function declarationsOf(headers, files) {
    return headers.filter(header => files.includes(header.file)).flatMap(header => header.decls);
}

/**
 * The names of the enums of the declarations, without "cv.": the arguments
 * of these types are integers cast to them.
 */
function enumTypes(declarations) {
    const names = new Set();

    for (const [name] of declarations) {
        const found = /^enum (?:struct |class )?cv\.([A-Za-z0-9_]+)$/.exec(name);
        if (found !== null) {
            names.add(found[1]);
        }
    }

    return names;
}

/**
 * The constants of the enums of 'declarations': { name, cpp } each, the
 * name cv2 gives it (a constant of a class: "Class_NAME") and its C++ name;
 * the scopes 'skipScopes' left out.
 */
function constantsOf(declarations, skipScopes) {
    const constants = new Map();

    for (const [name, , , members] of declarations) {
        if (!name.startsWith("enum ")) {
            continue;
        }

        for (const [member] of members) {
            const parts = member.replace(/^const cv\./, "").split(".");
            const isTopLevel = parts.length === 1;
            const isOfClass = parts.length === 2 && !skipScopes.includes(parts[0]);
            if (isTopLevel) {
                constants.set(parts[0], { name: parts[0], cpp: `cv::${parts[0]}` });
            } else if (isOfClass) {
                constants.set(`${parts[0]}_${parts[1]}`, { name: `${parts[0]}_${parts[1]}`, cpp: `cv::${parts[0]}::${parts[1]}` });
            }
        }
    }

    return [...constants.values()];
}

/**
 * What an argument of a variant is: { name, type (TYPES entry), enumType,
 * pointer, isOutput, isInput, isArrayOutput, defaultValue (C++ text or
 * ""), cppName }; null when its type is not converted (the reason in
 * 'why').
 */
function argumentOf([type, name, defaultValue, modifiers], enums, why) {
    const isOutput = modifiers.includes("/O") || modifiers.includes("/IO");
    const isInput = !modifiers.includes("/O");
    const pointer = POINTER_OUTPUTS.includes(type) && modifiers.includes("/O");
    const valueType = pointer ? type.slice(0, -1) : type;
    const enumType = enums.has(valueType) ? valueType : null;
    const converted = enumType !== null ? TYPES.int : TYPES[valueType];

    // a type of the table, an input it can read
    const isKnown = converted !== undefined && (!isInput || converted.input !== null);
    if (!isKnown) {
        why.push(`argument ${name}: ${type}`);
        return null;
    }

    // an object of a wrapped class: read only, always given
    const isWrapped = converted.wrapper !== undefined;
    if (isWrapped && (isOutput || defaultValue !== "")) {
        why.push(`argument ${name}: ${type} written or optional`);
        return null;
    }

    const isArrayOutput = modifiers.includes("/O") && converted.array === true;
    const isPath = modifiers.includes("/PATH");
    return { name, type: converted, enumType, pointer, isOutput, isInput, isArrayOutput, isWrapped, isPath, defaultValue, cppName: `arg_${name}` };
}

/**
 * A variant of a function, of a method of the wrapped class 'owner' (null
 * for a function), or of its constructor, ready to write: { name
 * ("GaussianBlur", "CLAHE.apply", "FileStorage" for a constructor), id (its
 * C++ identifier), owner, method, isStatic, isConstructor, cppMethod (its
 * C++ name), returnType, arguments (in the C++ order), visible (in cv2's
 * order: { argument, index }), least, results, guard, sourceHolder (what
 * holds the source of the view it gives: "object", "source", or null when
 * it gives no view) }; null when a type is not converted, an argument is a
 * file name without a guard, or it gives a view without its source (the
 * reason in 'why'). 'policy': { fileArguments, guards, views } of
 * bindings.json.
 */
function variantOf([fullName, returnType, modifiers, cppArguments], enums, why, owner, policy) {
    // its names: C++, and cv2's (an alias "=name" when OpenCV gives one)
    const cppMethod = fullName.split(".").pop();
    const alias = modifiers.find(modifier => modifier.startsWith("="));
    const method = alias !== undefined ? alias.slice(1) : cppMethod;
    const isConstructor = owner !== null && cppMethod === owner;
    const name = isConstructor ? owner : (owner !== null ? `${owner}.${method}` : method);
    const isStatic = modifiers.includes("/S");

    // its own value (a constructor fills its object instead)
    const returnedType = enums.has(returnType) ? TYPES.int : TYPES[returnType];
    const returned = returnType === "void" || isConstructor ? null : returnedType;
    if (returned === undefined) {
        why.push(`result: ${returnType}`);
        return null;
    }

    // its arguments
    const parsed = cppArguments.map(argument => argumentOf(argument, enums, why));
    if (parsed.includes(null)) {
        return null;
    }

    // a file name (OpenCV's mark CV_WRAP_FILE_PATH, or listed): OpenCV
    // would open the file itself, outside the permissions of sys/fs; only a
    // variant with a guard (FileStorage in memory) keeps it
    const isListed = argument => policy.fileArguments.includes(`${name}.${argument.name}`);
    const fileArgument = parsed.find(argument => argument.isPath || isListed(argument));
    const guard = fileArgument !== undefined ? policy.guards[name] : undefined;
    if (fileArgument !== undefined && guard === undefined) {
        why.push(`argument ${fileArgument.name}: a file name (files go through sys/fs)`);
        return null;
    }

    // a view it gives keeps its source alive: only its source, or another
    // view of the same source, has it (not a static method: no object)
    const objectClass = isStatic ? null : owner;
    const sourceHolder = sourceHolderOf(returned, objectClass, policy.views);
    if (sourceHolder === undefined) {
        why.push(`result: a ${returned.input}, without the ${policy.views[returned.input]} it points into`);
        return null;
    }

    // cv2's order: inputs without a default, arrays written, inputs with one
    const required = parsed.filter(argument => argument.isInput && argument.defaultValue === "");
    const arrays = parsed.filter(argument => argument.isArrayOutput);
    const optional = parsed.filter(argument => argument.isInput && argument.defaultValue !== "");
    const visible = [...required, ...arrays, ...optional].map((argument, index) => ({ argument, index }));

    // its results: its own value, then what it writes
    const results = parsed.filter(argument => argument.isOutput);
    const id = isConstructor ? `${owner}_new` : name.replace(".", "_");
    return {
        name, id, owner, method, isStatic, isConstructor, cppMethod, returnType, returned,
        arguments: parsed, visible, least: required.length, results, guard, sourceHolder,
    };
}

/**
 * What holds the source of the view 'returned' gives, in the JS object of
 * the class 'owner' (null for a function or a static method): "object"
 * (its own object is the source), "source" (it is a view of the same
 * source); null when 'returned' is not a view; undefined when 'owner' has
 * not its source.
 */
function sourceHolderOf(returned, owner, views) {
    const isWrapped = returned !== null && returned.wrapper !== undefined;
    const source = isWrapped ? views[returned.input] : undefined;
    if (source === undefined) {
        return null;
    }

    if (owner === source) {
        return "object";
    }

    return owner !== null && views[owner] === source ? "source" : undefined;
}

/**
 * cv2's signature of a variant: "GaussianBlur(src, ksize, sigmaX[, dst[,
 * sigmaY]]) -> dst".
 */
function signatureOf(variant) {
    const mandatory = variant.visible.slice(0, variant.least).map(entry => entry.argument.name);
    const optional = variant.visible.slice(variant.least).map(entry => entry.argument.name);
    let text = `${variant.name}(${mandatory.join(", ")}`;

    for (const name of optional) {
        const isFirst = text.endsWith("(");
        text += isFirst ? `[${name}` : `[, ${name}`;
    }

    text += "]".repeat(optional.length) + ")";
    const results = [...(variant.returned !== null ? ["retval"] : []), ...variant.results.map(argument => argument.name)];
    return results.length > 0 ? `${text} -> ${results.join(", ")}` : text;
}

/**
 * The C++ of reading the argument 'entry' of a variant: its variable, then
 * its value from the call (a refusal ends the variant).
 */
function readingOf(entry, variant) {
    const { argument, index } = entry;

    // an object of a wrapped class: its JS object
    if (argument.isWrapped) {
        const className = argument.type.input;
        return [
            `    ${argument.type.wrapper} *${argument.cppName} = nullptr;`,
            `    if (!call->wrapper(${index}, "${argument.name}", "a ${className}", &${argument.cppName})) {`,
            "        return false;",
            "    }",
            "",
        ];
    }

    const isOptional = index >= variant.least;
    const variable = argument.enumType !== null ? "int" : argument.type.cpp;
    const initial = argument.defaultValue !== "" ? ` = ${argument.defaultValue}` : "";
    const lines = [`    ${variable} ${argument.cppName}${initial};`];

    // an array written: the one given, or a new one
    if (argument.isArrayOutput && argument.type.cpp === "cv::Mat") {
        lines.push(`    if (!call->output(${index}, "${argument.name}", &${argument.cppName})) {`);
    } else if (argument.isArrayOutput) {
        return lines;
    } else {
        const reader = isOptional ? "optional" : "input";
        lines.push(`    if (!call->${reader}(${index}, "${argument.name}", &${argument.cppName})) {`);
    }

    lines.push("        return false;", "    }", "");
    return lines;
}

/**
 * The C++ of an argument passed to OpenCV: its variable, its address for a
 * pointer, cast for an enum.
 */
function passingOf(argument) {
    // a wrapped object: OpenCV's object itself, or its Ptr
    if (argument.isWrapped) {
        return argument.type.byValue ? `*${argument.cppName}->object` : `${argument.cppName}->object`;
    }

    if (argument.pointer) {
        return `&${argument.cppName}`;
    }

    if (argument.enumType !== null) {
        return `(cv::${argument.enumType})${argument.cppName}`;
    }

    return argument.cppName;
}

/**
 * The C++ of the result of an argument OpenCV wrote ('visible': cv2's
 * arguments, to give back the array given when written in place).
 */
function resultOf(argument, variant) {
    const entry = variant.visible.find(item => item.argument === argument);
    const isMat = argument.type.cpp === "cv::Mat";
    if (isMat && entry !== undefined) {
        return `call->value(${argument.cppName}, ${entry.index})`;
    }

    return `call->value(${argument.cppName})`;
}

/**
 * What a variant calls: cv::name, the method of 'self', or the static
 * method of its class.
 */
function calleeOf(variant) {
    if (variant.owner === null) {
        return `cv::${variant.cppMethod}`;
    }

    return variant.isStatic ? `cv::${variant.owner}::${variant.cppMethod}` : `self->${variant.cppMethod}`;
}

/**
 * The JS value of the own value of a variant: through the JS class of its
 * type when it is a wrapped class (an object given by value is held by a
 * new Ptr).
 */
function ownValueOf(variant) {
    const type = variant.returned;
    if (type.wrapper === undefined) {
        return "call->value(retval)";
    }

    const held = type.byValue ? `cv::makePtr<${type.object}>(retval)` : "retval";
    return `wrapObject<${type.wrapper}>(call, ${held})`;
}

/**
 * The C++ of the guard of a variant (bindings.json "guards"): a function of
 * opencv_convert.h given the call and the arguments it names; false (an
 * error already raised) stops the call.
 */
function guardOf(variant) {
    const named = variant.guard.arguments.map(name => {
        const argument = variant.arguments.find(item => item.name === name);
        return argument.cppName;
    });

    return [
        "    // its guard (bindings.json)",
        `    if (!${variant.guard.function}(call, ${named.join(", ")})) {`,
        "        *result = js::Value();",
        "        return true;",
        "    }",
        "",
    ];
}

/**
 * The C++ function of a variant: true when it fits the arguments (its
 * result in *result, undefined after an error of OpenCV), false when it
 * does not (the next variant is tried).
 */
function variantFunction(variant, number) {
    const most = variant.visible.length;
    const receiver = receiverOf(variant);
    const lines = [
        `// ${signatureOf(variant)}`,
        `bool ${variant.id}_${number}(cvjs::Call *call, ${receiver}js::Value *result) {`,
        `    // its arguments: ${variant.least} to ${most}`,
        `    if (!call->hasArguments(${variant.least}, ${most})) {`,
        "        return false;",
        "    }",
        "",
    ];

    // its arguments read, in cv2's order; the outputs JS does not give (what
    // OpenCV returns through a pointer...) declared
    for (const entry of variant.visible) {
        lines.push(...readingOf(entry, variant));
    }

    const isVisible = argument => variant.visible.some(entry => entry.argument === argument);
    for (const argument of variant.arguments.filter(item => !isVisible(item))) {
        lines.push(`    ${argument.type.cpp} ${argument.cppName}{};`);
    }

    // its guard
    if (variant.guard !== undefined) {
        lines.push(...guardOf(variant));
    }

    // the call: a constructor makes the object, a function or a method may
    // give a value
    const passed = variant.arguments.map(passingOf).join(", ");
    const hasValue = variant.returned !== null;
    if (hasValue) {
        lines.push(`    ${variant.returned.cpp} retval{};`);
    }

    const callee = calleeOf(variant);
    let call = `${callee}(${passed});`;
    if (variant.isConstructor) {
        call = `*constructed = cv::makePtr<cv::${variant.owner}>(${passed});`;
    } else if (hasValue) {
        call = `retval = (${variant.returned.cpp})${callee}(${passed});`;
    }

    lines.push(
        "    // the call",
        "    bool ran = call->run([&]() {",
        `        ${call}`,
        "    });",
        "    if (!ran) {",
        "        *result = js::Value();",
        "        return true;",
        "    }",
        "",
    );

    // its results
    const results = [...(hasValue ? [ownValueOf(variant)] : []), ...variant.results.map(argument => resultOf(argument, variant))];
    lines.push("    // its results", `    *result = call->results({ ${results.join(", ")} });`, "    return true;", "}", "");
    return lines;
}

/**
 * What a variant function receives besides the call: the object of a
 * method, the Ptr a constructor fills, nothing for a function.
 */
function receiverOf(variant) {
    if (variant.isConstructor) {
        return `cv::Ptr<cv::${variant.owner}> *constructed, `;
    }

    return variant.owner !== null && !variant.isStatic ? `cv::${variant.owner} *self, ` : "";
}

/**
 * The C++ function of a function of cv, of a method, or of a constructor:
 * its variants tried in their order.
 */
function dispatcherOf(name, variants) {
    const signatures = variants.map(variant => `  ${signatureOf(variant)}`).join("\\n");
    const owner = variants[0].owner;
    const id = variants[0].id;
    const lines = [`// cv.${name}: its variants in their order.`];

    // a function, a constructor filling 'constructed', or a method of the
    // object 'self' (null once disposed)
    const isConstructor = variants[0].isConstructor;
    const isStatic = variants[0].isStatic;
    if (owner === null || isStatic) {
        lines.push(`js::Value fn_${id}(js::Args args) {`, `    cvjs::Call call(args, "${name}");`);
    } else if (isConstructor) {
        lines.push(`js::Value construct_${id}(cv::Ptr<cv::${owner}> *constructed, js::Args args) {`, `    cvjs::Call call(args, "${name}");`);
    } else {
        lines.push(
            `js::Value method_${id}(cv::${owner} *self, js::Args args) {`,
            `    cvjs::Call call(args, "${name}");`,
            "    if (self == nullptr) {",
            `        return js::fail("cv.${name}: the object is disposed");`,
            "    }",
            "",
        );
    }

    lines.push("    js::Value result;");
    let self = "";
    if (isConstructor) {
        self = "constructed, ";
    } else if (owner !== null && !isStatic) {
        self = "self, ";
    }


    variants.forEach((variant, number) => {
        lines.push(`    if (${id}_${number}(&call, ${self}&result)) {`, "        return result;", "    }", "");
    });

    lines.push(`    return call.refused("${signatures}");`, "}", "");
    return lines;
}

/**
 * The C++ declaration of the JS class of the wrapped class 'wrapped' ({ name,
 * methods: Map(method -> variants), constructors: variants, source }): its
 * object of OpenCV, the Ptr of its source (a view), init() for its
 * constructors, its methods (defined after the dispatchers), dispose().
 */
function classDeclaration(wrapped) {
    const hasConstructors = wrapped.constructors.length > 0;
    const madeBy = hasConstructors ? "made by new (its constructors) or by OpenCV" : "made by a function of cv (new gives an empty one)";
    const lines = [
        `// cv.${wrapped.name} (JS class ${wrapped.name}): an object of OpenCV, held by its Ptr;`,
        `// ${madeBy}.`,
        `class ${wrapped.name} {`,
        `    JS_CLASS(${wrapped.name});`,
        "",
        "public:",
        `    cv::Ptr<cv::${wrapped.name}> object;  // empty once disposed`,
    ];

    if (wrapped.source !== null) {
        lines.push(`    cv::Ptr<cv::${wrapped.source}> source;  // the ${wrapped.source} it points into, kept alive`);
    }

    lines.push("");

    if (hasConstructors) {
        lines.push("    /**", `     * new cv.${wrapped.name}(...): its constructors, see the typings.`, "     */");
        lines.push("    js::Value init(js::Args args);", "");
    }

    for (const [method, variants] of wrapped.methods) {
        const isStatic = variants[0].isStatic;
        const marker = isStatic ? "JS_STATIC" : "JS_EXPORT";
        const keyword = isStatic ? "static " : "";
        lines.push("    /**", `     * ${wrapped.name}.${method}(...): see the typings.`, "     */");
        lines.push(`    ${marker}(${method}) ${keyword}js::Value ${method}(js::Args args);`, "");
    }

    lines.push("    /**", "     * dispose(): lets go of the object of OpenCV now.", "     */");
    lines.push("    JS_EXPORT(dispose) void dispose();", "};", "");
    return lines;
}

/**
 * The C++ definitions of the methods of the JS class of 'wrapped': each calls
 * its dispatcher with the object; a method giving a view gives it its
 * source.
 */
function classDefinitions(wrapped) {
    const lines = [];

    if (wrapped.constructors.length > 0) {
        lines.push("/**", ` * new cv.${wrapped.name}(...): its dispatcher fills the object.`, " */");
        lines.push(`js::Value jscv::${wrapped.name}::init(js::Args args) {`);
        lines.push(`    return construct_${wrapped.name}_new(&object, args);`, "}", "");
    }

    for (const [method, variants] of wrapped.methods) {
        const dispatcher = variants[0].isStatic
            ? `fn_${wrapped.name}_${method}(args)`
            : `method_${wrapped.name}_${method}(object.get(), args)`;
        lines.push("/**", ` * ${wrapped.name}.${method}: its dispatcher.`, " */");
        lines.push(`js::Value jscv::${wrapped.name}::${method}(js::Args args) {`);

        // a view given: its source kept (the variant giving it, if any)
        const givingView = variants.find(variant => variant.sourceHolder !== null);
        if (givingView === undefined) {
            lines.push(`    return ${dispatcher};`, "}", "");
            continue;
        }

        lines.push(
            `    js::Value result = ${dispatcher};`,
            `    keepSource<${givingView.returned.wrapper}>(result, ${givingView.sourceHolder});`,
            "    return result;",
            "}",
            "",
        );
    }

    const releases = wrapped.source !== null ? ["    object.release();", "    source.release();"] : ["    object.release();"];
    lines.push("/**", " * The object let go.", " */");
    lines.push(`void jscv::${wrapped.name}::dispose() {`, ...releases, "}", "");
    return lines;
}

/**
 * The C++ file of the functions, the classes and the constants.
 */
function cppText(functions, classes, constants) {
    const lines = [
        FILE_HEADER,
        "",
        "// Written by tools/opencv/generate.js from OpenCV's headers: do not edit.",
        "// The functions of plugin/opencv (cv2's API), each trying the variants of",
        "// its OpenCV function, the classes of the objects of OpenCV it gives, and",
        "// its constants (opencv_convert.h).",
        "#include \"opencv_functions.h\"",
        "#include \"opencv_convert.h\"",
        "",
        "using namespace cv;",
        "",
        "// ### The classes ##############################################################",
        "",
        "namespace jscv {",
        "",
    ];

    for (const wrapped of classes) {
        lines.push(...classDeclaration(wrapped));
    }

    lines.push(
        "} // namespace jscv",
        "",
        "// ### The functions and methods ################################################",
        "",
        "namespace {",
        "",
        "/**",
        " * The JS object of class Wrapper of the object of OpenCV 'object' (null for",
        " * an empty one); JS_EXCEPTION on failure.",
        " */",
        "template<class Wrapper, class Object>",
        "JSValue wrapObject(cvjs::Call *call, const cv::Ptr<Object> &object) {",
        "    if (object.empty()) {",
        "        return JS_NULL;",
        "    }",
        "",
        "    js::Created<Wrapper> created = js::create<Wrapper>(call->context());",
        "    if (created.object == nullptr) {",
        "        return JS_EXCEPTION;",
        "    }",
        "",
        "    created.object->object = object;",
        "    return created.value.dup();",
        "}",
        "",
        "/**",
        " * The view 'result' (a JS object of class View, when the call gave one)",
        " * keeps alive 'source', the object of OpenCV it points into.",
        " */",
        "template<class View, class Source>",
        "void keepSource(const js::Value &result, const cv::Ptr<Source> &source) {",
        "    View *view = js::objectOf<View>(result.get());",
        "    if (view != nullptr) {",
        "        view->source = source;",
        "    }",
        "}",
        "",
    );

    for (const [name, variants] of functions) {
        variants.forEach((variant, number) => lines.push(...variantFunction(variant, number)));
        lines.push(...dispatcherOf(name, variants));
    }

    for (const wrapped of classes) {
        const groups = [...(wrapped.constructors.length > 0 ? [wrapped.constructors] : []), ...wrapped.methods.values()];
        for (const variants of groups) {
            variants.forEach((variant, number) => lines.push(...variantFunction(variant, number)));
            lines.push(...dispatcherOf(variants[0].name, variants));
        }
    }

    lines.push("} // namespace", "");

    for (const wrapped of classes) {
        lines.push(...classDefinitions(wrapped));
    }

    lines.push("/**", " * The functions, the classes, then the constants.", " */");
    lines.push("void registerOpenCvFunctions(js::ModuleBuilder &module) {");

    for (const name of functions.keys()) {
        lines.push(`    JS_FUNCTION_AS(module, fn_${name}, "${name}");`);
    }

    lines.push("");

    for (const wrapped of classes) {
        lines.push(`    JS_ADD_CLASS(module, jscv::${wrapped.name});`);
    }

    lines.push("");

    for (const constant of constants) {
        lines.push(`    module.constant("${constant.name}", (double)(${constant.cpp}));`);
    }

    lines.push("}", "");
    return lines.join("\n");
}

/**
 * The first paragraph of OpenCV's documentation of a declaration, for its
 * JSDoc ("" for none).
 */
function briefOf(documentation) {
    const text = (documentation ?? "").trim();
    const paragraph = text.split(/\n\s*\n/)[0] ?? "";
    return paragraph.replace(/@\w+/g, "").replace(/\*\//g, "* /").trim();
}

/**
 * The TypeScript result of a variant: void, a type, or a tuple.
 */
function resultTypeOf(variant) {
    const types = [
        ...(variant.returned !== null ? [variant.returned.result] : []),
        ...variant.results.map(argument => argument.type.result),
    ];

    if (types.length === 0) {
        return "void";
    }

    return types.length === 1 ? types[0] : `[${types.join(", ")}]`;
}

/**
 * The TypeScript parameters of a variant.
 */
function parametersOf(variant) {
    return variant.visible.map(({ argument, index }) => {
        const isOptional = index >= variant.least;
        const type = argument.isArrayOutput ? `${argument.type.result} | null` : argument.type.input;
        return `${argument.name}${isOptional ? "?" : ""}: ${type}`;
    });
}

/**
 * The TypeScript declarations of the variants of a function or a method:
 * one per variant, with the brief of OpenCV and cv2's signature;
 * 'indent' before each line, 'keyword' before the name ("function " or "").
 */
function declarationsText(name, variants, brief, indent, keyword) {
    const lines = [];

    for (const variant of variants) {
        const comment = brief.split("\n").join(`\n${indent} * `) || name;
        lines.push(`${indent}/**`, `${indent} * ${comment}`, `${indent} *`, `${indent} * cv2: ${signatureOf(variant)}`, `${indent} */`);
        const resultType = variant.isConstructor ? "" : `: ${resultTypeOf(variant)}`;
        lines.push(`${indent}${keyword}${name}(${parametersOf(variant).join(", ")})${resultType};`, "");
    }

    return lines;
}

/**
 * The typings of plugin/opencv.
 */
function typingsText(functions, classes, constants, documentation) {
    const lines = [
        FILE_HEADER,
        "",
        "// Written by tools/opencv/generate.js from OpenCV's headers: do not edit.",
        "",
        "/**",
        " * OpenCV 4 (core, imgproc) with the API of its module for Python (cv2): the",
        " * same functions, arguments and constants. Images and matrices are NDArrays",
        " * of qjsfx/ndarray. See doc/guide/opencv.md.",
        " *",
        " * @module plugin/opencv",
        " */",
        "declare module \"plugin/opencv\" {",
        "    import { NDArray } from \"qjsfx/ndarray\";",
        "    export { NDArray };",
        "",
        "    /** A size, pixels. */",
        "    interface Size { width: number; height: number; }",
        "    /** A point. */",
        "    interface Point { x: number; y: number; }",
        "    /** A rectangle. */",
        "    interface Rect { x: number; y: number; width: number; height: number; }",
        "    /** A rotated rectangle: its center, its size, its angle in degrees. */",
        "    interface RotatedRect { center: Point; size: Size; angle: number; }",
        "    /** When an iterative algorithm stops. */",
        "    interface TermCriteria { type: number; maxCount: number; epsilon: number; }",
        "    /** A number, or up to 4 numbers (a color: red, green, blue, alpha in qjsfx's order). */",
        "    type Scalar = number | number[];",
        "    /** The moments of a shape (cv.moments). */",
        "    type Moments = Record<\"m00\" | \"m10\" | \"m01\" | \"m20\" | \"m11\" | \"m02\" | \"m30\" | \"m21\" | \"m12\" | \"m03\" | \"mu20\" | \"mu11\" | \"mu02\" | \"mu30\" | \"mu21\" | \"mu12\" | \"mu03\" | \"nu20\" | \"nu11\" | \"nu02\" | \"nu30\" | \"nu21\" | \"nu12\" | \"nu03\", number>;",
        "",
    ];

    for (const constant of constants) {
        lines.push(`    const ${constant.name}: number;`);
    }

    lines.push("");

    for (const [name, variants] of functions) {
        lines.push(...declarationsText(name, variants, briefOf(documentation.get(name)), "    ", "function "));
    }

    // the classes of the objects of OpenCV
    for (const wrapped of classes) {
        lines.push("    /**", `     * ${briefOf(documentation.get(wrapped.name)) || wrapped.name}`, "     */");
        lines.push(`    class ${wrapped.name} {`);

        if (wrapped.constructors.length > 0) {
            lines.push(...declarationsText("constructor", wrapped.constructors, briefOf(documentation.get(`${wrapped.name}.new`)), "        ", ""));
        } else {
            lines.push("        private constructor();", "");
        }

        for (const [method, variants] of wrapped.methods) {
            const keyword = variants[0].isStatic ? "static " : "";
            lines.push(...declarationsText(method, variants, briefOf(documentation.get(`${wrapped.name}.${method}`)), "        ", keyword));
        }

        lines.push("        /**", "         * Lets go of the object of OpenCV now (else when it is collected).", "         */");
        lines.push("        dispose(): void;", "    }", "");
    }

    lines.push("}", "");
    return lines.join("\n");
}

/**
 * The wrapped classes of 'names' ({ name, methods: Map(method -> variants),
 * constructors: variants, source: the class it is a view of, or null }):
 * the constructors of each, the methods of each and of its bases, their
 * variants that convert (the others in 'leftOut'), without the methods
 * "<name>.<method>" of 'policy.skipFunctions'. Their types "<name>" and
 * "Ptr_<name>" become arguments and results (TYPES). 'all': every
 * declaration; 'policy': see variantOf, and skipFunctions.
 */
function wrappedClasses(names, all, enums, documentation, leftOut, policy) {
    // what a class is: its declaration, its base
    const baseOf = new Map();

    for (const [name, base] of all) {
        const found = /^class cv\.([A-Za-z0-9_]+)$/.exec(name);
        if (found !== null) {
            const baseName = /cv::([A-Za-z0-9_]+)/.exec(base ?? "");
            baseOf.set(found[1], baseName !== null ? baseName[1] : null);
        }
    }

    // their types, before any variant reads them: an object by value, by Ptr
    for (const name of names) {
        const wrapper = `jscv::${name}`;
        const object = `cv::${name}`;
        TYPES[name] = { cpp: object, input: name, result: name, wrapper, object, byValue: true };
        TYPES[`Ptr_${name}`] = { cpp: `cv::Ptr<${object}>`, input: name, result: name, wrapper, object, byValue: false };
    }

    const classes = [];

    for (const name of names) {
        // the class and its bases, nearest first
        const chain = [];
        for (let current = name; current !== null && current !== undefined; current = baseOf.get(current)) {
            chain.push(current);
        }

        // its constructors (not its bases'), and the methods of the chain:
        // each variant that converts
        const constructors = [];
        const methods = new Map();

        for (const declaration of all) {
            const parts = declaration[0].split(".");
            const isOfChain = parts.length === 3 && parts[0] === "cv" && chain.includes(parts[1]);
            const isConstructor = isOfChain && parts[2] === parts[1];
            const isOwnConstructor = isConstructor && parts[1] === name;
            const isSkipped = policy.skipFunctions.includes(`${name}.${parts[2]}`);
            if (!isOfChain || (isConstructor && !isOwnConstructor) || isSkipped) {
                continue;
            }

            const why = [];
            const variant = variantOf(declaration, enums, why, name, policy);
            if (variant === null) {
                leftOut.push(`${name}.${parts[2]}: ${why.join(", ")}`);
                continue;
            }

            if (variant.isConstructor) {
                constructors.push(variant);
                documentation.set(`${name}.new`, declaration[5]);
                continue;
            }

            if (!methods.has(variant.method)) {
                methods.set(variant.method, []);
                documentation.set(variant.name, declaration[5]);
            }

            methods.get(variant.method).push(variant);
        }

        classes.push({ name, methods, constructors, source: policy.views[name] ?? null });
    }

    return classes;
}

/**
 * Reads the declarations and the choice of the bindings, writes the C++ and
 * the typings, says what was left out.
 */
export function main(args) {
    // the command line
    if (args.length !== 3) {
        console.error("usage: qjsfx exec tools/opencv/generate.js <declarations.json> <bindings.json> <plugin folder>");
        return 2;
    }

    const [declarationsFile, bindingsFile, pluginFolder] = args;
    const parsed = JSON.parse(fs.readFileSync(declarationsFile, "utf8"));
    const bindings = JSON.parse(fs.readFileSync(bindingsFile, "utf8"));

    // the declarations of the functions, the enums, the constants
    const functionDeclarations = declarationsOf(parsed.headers, bindings.functionHeaders);
    const constantDeclarations = declarationsOf(parsed.headers, bindings.constantHeaders);
    const enums = enumTypes(parsed.headers.flatMap(header => header.decls));
    const constants = constantsOf(constantDeclarations, bindings.skipConstantScopes);

    // the classes of the objects of OpenCV the plugin gives
    const documentation = new Map();
    const leftOut = [];
    const allDeclarations = parsed.headers.flatMap(header => header.decls);
    const policy = {
        fileArguments: bindings.fileArguments,
        guards: bindings.guards,
        views: bindings.views,
        skipFunctions: bindings.skipFunctions,
    };
    const classes = wrappedClasses(bindings.classes, allDeclarations, enums, documentation, leftOut, policy);

    // the functions of cv (not of a class nor a namespace inside it), their
    // variants that convert
    const functions = new Map();

    for (const declaration of functionDeclarations) {
        const [fullName] = declaration;
        const isFunction = /^cv\.[A-Za-z0-9_]+$/.test(fullName);
        const name = fullName.slice("cv.".length);
        if (!isFunction || bindings.skipFunctions.includes(name)) {
            continue;
        }

        // its variant, under cv2's name (an alias of OpenCV, as integral2)
        const why = [];
        const variant = variantOf(declaration, enums, why, null, policy);
        if (variant === null) {
            leftOut.push(`${name}: ${why.join(", ")}`);
            continue;
        }

        if (!functions.has(variant.name)) {
            functions.set(variant.name, []);
            documentation.set(variant.name, declaration[5]);
        }

        functions.get(variant.name).push(variant);
    }

    // written
    const generated = join(pluginFolder, "generated");
    fs.mkdirSync(generated, { recursive: true });
    fs.writeFileSync(join(generated, "opencv_functions.cpp"), cppText(functions, classes, constants));
    fs.writeFileSync(join(pluginFolder, "opencv.d.ts"), typingsText(functions, classes, constants, documentation));

    // what was done, and left out
    const variantCount = [...functions.values()].reduce((sum, variants) => sum + variants.length, 0);
    const classNames = classes.map(wrapped => `${wrapped.name} (${wrapped.methods.size} methods)`).join(", ");
    console.log(`${functions.size} functions (${variantCount} variants), classes ${classNames}, ${constants.length} constants`);
    console.log(`left out (${leftOut.length}): ${leftOut.join("; ")}`);

    // the strings kept: a file name among them, not marked by OpenCV, goes
    // into bindings.json "fileArguments"
    const allVariants = [
        ...[...functions.values()].flat(),
        ...classes.flatMap(wrapped => [...wrapped.constructors, ...[...wrapped.methods.values()].flat()]),
    ];
    const strings = new Set();

    for (const variant of allVariants) {
        for (const argument of variant.arguments) {
            const isString = argument.type.cpp === "std::string" && argument.isInput;
            if (isString && variant.guard === undefined) {
                strings.add(`${variant.name}.${argument.name}`);
            }
        }
    }

    console.log(`string arguments kept, to check (${strings.size}): ${[...strings].join(", ")}`);
    return 0;
}
