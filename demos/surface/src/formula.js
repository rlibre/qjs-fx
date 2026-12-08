/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The formulas of Surface: a text made into functions of (x, y, t), without
// eval (qjsfx-run has no compiler). The text is cut into tokens, parsed into
// a tree by recursive descent (one function per level of priority), and the
// tree made into closures, one per node: compiled once, called for every
// point of a grid.
//
//   formulas   statement (";" statement)*
//   statement  sum ("=" sum)?            an equation: left - right
//   sum        product (("+" | "-") product)*
//   product    unary (("*" | "/") unary | a factor right after: "2x")*
//   unary      ("-" | "+") unary | power
//   power      primary ("^" unary)?      right to left: 2^3^2 = 2^9
//   primary    number | name | name "(" sum ("," sum)* ")" | "(" sum ")"
//
// MATLAB's ".*", "./" and ".^" are "*", "/" and "^". The names: x, y, t, pi,
// e, and the functions of FUNCTIONS. A mistake is a FormulaError naming its
// column (1 for the first character).

// The functions a formula may call: how many arguments, what they compute.
const FUNCTIONS = {
    sin: { count: 1, apply: Math.sin },
    cos: { count: 1, apply: Math.cos },
    tan: { count: 1, apply: Math.tan },
    asin: { count: 1, apply: Math.asin },
    acos: { count: 1, apply: Math.acos },
    atan: { count: 1, apply: Math.atan },
    sinh: { count: 1, apply: Math.sinh },
    cosh: { count: 1, apply: Math.cosh },
    tanh: { count: 1, apply: Math.tanh },
    sqrt: { count: 1, apply: Math.sqrt },
    exp: { count: 1, apply: Math.exp },
    log: { count: 1, apply: Math.log },
    log10: { count: 1, apply: Math.log10 },
    abs: { count: 1, apply: Math.abs },
    floor: { count: 1, apply: Math.floor },
    ceil: { count: 1, apply: Math.ceil },
    round: { count: 1, apply: Math.round },
    sign: { count: 1, apply: Math.sign },
    atan2: { count: 2, apply: Math.atan2 },
    min: { count: 2, apply: Math.min },
    max: { count: 2, apply: Math.max },
    pow: { count: 2, apply: Math.pow },
    mod: { count: 2, apply: (a, b) => a - b * Math.floor(a / b) },
    peaks: { count: 2, apply: peaks },
};

// The constants a formula may name.
const CONSTANTS = { pi: Math.PI, e: Math.E };

// The variables, and where each comes in the compiled functions (x, y, t).
const VARIABLES = ["x", "y", "t"];

/**
 * MATLAB's peaks(x, y): three bumps and two hollows, its favorite surface.
 */
function peaks(x, y) {
    const hill = 3 * (1 - x) ** 2 * Math.exp(-(x ** 2) - (y + 1) ** 2);
    const ripples = 10 * (x / 5 - x ** 3 - y ** 5) * Math.exp(-(x ** 2) - y ** 2);
    const side = Math.exp(-((x + 1) ** 2) - y ** 2) / 3;
    return hill - ripples - side;
}

// A mistake in a formula, at a column (1-based).
export class FormulaError extends Error {
    /**
     * The mistake 'message' at 'column'.
     */
    constructor(message, column) {
        super(message);
        this.column = column;
    }
}

// ### Tokens #######################################################################

/**
 * The tokens of 'text': { kind, value, column }, kind "number", "name",
 * "operator" (+ - * / ^ = ; , ( )) or "end".
 */
function tokenize(text) {
    const tokens = [];
    let at = 0;

    while (at < text.length) {
        const char = text[at];
        const column = at + 1;

        // spaces
        if (/\s/.test(char)) {
            at++;
            continue;
        }

        // a number: digits, a point, an exponent
        const number = /^(\d+\.?\d*|\.\d+)([eE][-+]?\d+)?/.exec(text.slice(at));
        if (number !== null) {
            tokens.push({ kind: "number", value: Number(number[0]), column });
            at += number[0].length;
            continue;
        }

        // a name
        const name = /^[A-Za-z_]\w*/.exec(text.slice(at));
        if (name !== null) {
            tokens.push({ kind: "name", value: name[0], column });
            at += name[0].length;
            continue;
        }

        // MATLAB's element-wise operators: the plain ones here
        const dotted = /^\.[*/^]/.exec(text.slice(at));
        if (dotted !== null) {
            tokens.push({ kind: "operator", value: dotted[0][1], column });
            at += 2;
            continue;
        }

        // an operator, else a character no formula has
        if ("+-*/^=;,()".includes(char)) {
            tokens.push({ kind: "operator", value: char, column });
            at++;
            continue;
        }

        throw new FormulaError(`« ${char} » inattendu`, column);
    }

    tokens.push({ kind: "end", value: "", column: text.length + 1 });
    return tokens;
}

// ### Parser #######################################################################

// The parser over the tokens of one text: each method reads one level of the
// grammar (see the top of the file) and returns its tree: { kind: "number",
// value } | { kind: "variable", name } | { kind: "unary", operand } |
// { kind: "binary", operator, left, right } | { kind: "call", name, args }.
class Parser {
    /**
     * The parser of 'tokens', at the first one.
     */
    constructor(tokens) {
        this.tokens = tokens;
        this.at = 0;
        this.uses = new Set();
    }

    /**
     * The token read now.
     */
    peek() {
        return this.tokens[this.at];
    }

    /**
     * True if the token now is the operator 'value'.
     */
    isOperator(value) {
        const token = this.peek();
        return token.kind === "operator" && token.value === value;
    }

    /**
     * Reads the operator 'value', else a mistake.
     */
    expect(value, what) {
        if (!this.isOperator(value)) {
            throw new FormulaError(`${what} attendu`, this.peek().column);
        }

        this.at++;
    }

    /**
     * statement: sum ("=" sum)?; an equation is left - right.
     */
    statement() {
        this.uses = new Set();
        const left = this.sum();
        if (!this.isOperator("=")) {
            return { tree: left, equation: false, uses: this.uses };
        }

        this.at++;
        const right = this.sum();
        const tree = { kind: "binary", operator: "-", left, right };
        return { tree, equation: true, uses: this.uses };
    }

    /**
     * sum: product (("+" | "-") product)*.
     */
    sum() {
        let tree = this.product();
        while (this.isOperator("+") || this.isOperator("-")) {
            const operator = this.peek().value;
            this.at++;
            tree = { kind: "binary", operator, left: tree, right: this.product() };
        }

        return tree;
    }

    /**
     * product: unary (("*" | "/") unary | a factor right after)*; a number,
     * a name or a "(" right after a factor multiplies it ("2x", "3(x+1)").
     */
    product() {
        let tree = this.unary();

        while (true) {
            // "*" or "/"
            if (this.isOperator("*") || this.isOperator("/")) {
                const operator = this.peek().value;
                this.at++;
                tree = { kind: "binary", operator, left: tree, right: this.unary() };
                continue;
            }

            // a factor right after: an implicit "*"
            const token = this.peek();
            const startsFactor = token.kind === "number" || token.kind === "name" || this.isOperator("(");
            if (!startsFactor) {
                return tree;
            }

            tree = { kind: "binary", operator: "*", left: tree, right: this.power() };
        }
    }

    /**
     * unary: ("-" | "+") unary | power.
     */
    unary() {
        if (this.isOperator("-")) {
            this.at++;
            return { kind: "unary", operand: this.unary() };
        }

        if (this.isOperator("+")) {
            this.at++;
            return this.unary();
        }

        return this.power();
    }

    /**
     * power: primary ("^" unary)?, right to left.
     */
    power() {
        const base = this.primary();
        if (!this.isOperator("^")) {
            return base;
        }

        this.at++;
        return { kind: "binary", operator: "^", left: base, right: this.unary() };
    }

    /**
     * primary: a number, a variable, a constant, a call, a group.
     */
    primary() {
        const token = this.peek();

        // a number
        if (token.kind === "number") {
            this.at++;
            return { kind: "number", value: token.value };
        }

        // a group
        if (this.isOperator("(")) {
            this.at++;
            const inside = this.sum();
            this.expect(")", "« ) »");
            return inside;
        }

        // a name: a call, a variable or a constant
        if (token.kind === "name") {
            this.at++;
            if (this.isOperator("(")) {
                return this.call(token);
            }

            return this.nameOf(token);
        }

        // anything else
        const what = token.kind === "end" ? "la fin" : `« ${token.value} »`;
        throw new FormulaError(`nombre ou nom attendu avant ${what}`, token.column);
    }

    /**
     * A call of the function 'token' names: its arguments, their count.
     */
    call(token) {
        const known = FUNCTIONS[token.value];
        if (known === undefined) {
            throw new FormulaError(`fonction « ${token.value} » inconnue`, token.column);
        }

        // "(" sum ("," sum)* ")"
        this.at++;
        const args = [this.sum()];
        while (this.isOperator(",")) {
            this.at++;
            args.push(this.sum());
        }

        this.expect(")", "« ) »");
        if (args.length !== known.count) {
            const plural = known.count > 1 ? "s" : "";
            throw new FormulaError(`${token.value} prend ${known.count} argument${plural}`, token.column);
        }

        return { kind: "call", name: token.value, args };
    }

    /**
     * A variable or a constant named by 'token'.
     */
    nameOf(token) {
        if (VARIABLES.includes(token.value)) {
            this.uses.add(token.value);
            return { kind: "variable", name: token.value };
        }

        if (token.value in CONSTANTS) {
            return { kind: "number", value: CONSTANTS[token.value] };
        }

        throw new FormulaError(`« ${token.value} » inconnu (variables : x, y, t)`, token.column);
    }
}

// ### Compiling ####################################################################

/**
 * The function (x, y, t) => number of a tree: a closure per node.
 */
function compileTree(tree) {
    switch (tree.kind) {
        case "number": {
            const value = tree.value;
            return () => value;
        }
        case "variable": {
            return variableOf(tree.name);
        }
        case "unary": {
            const operand = compileTree(tree.operand);
            return (x, y, t) => -operand(x, y, t);
        }
        case "binary": {
            return binaryOf(tree.operator, compileTree(tree.left), compileTree(tree.right));
        }
        default: {
            return callOf(FUNCTIONS[tree.name].apply, tree.args.map(compileTree));
        }
    }
}

/**
 * The function that gives the variable 'name'.
 */
function variableOf(name) {
    if (name === "x") {
        return x => x;
    }

    if (name === "y") {
        return (x, y) => y;
    }

    return (x, y, t) => t;
}

/**
 * The function of a binary operator over two compiled operands.
 */
function binaryOf(operator, left, right) {
    switch (operator) {
        case "+": {
            return (x, y, t) => left(x, y, t) + right(x, y, t);
        }
        case "-": {
            return (x, y, t) => left(x, y, t) - right(x, y, t);
        }
        case "*": {
            return (x, y, t) => left(x, y, t) * right(x, y, t);
        }
        case "/": {
            return (x, y, t) => left(x, y, t) / right(x, y, t);
        }
        default: {
            return (x, y, t) => left(x, y, t) ** right(x, y, t);
        }
    }
}

/**
 * The function of a call over its compiled arguments (one or two).
 */
function callOf(apply, args) {
    const [first, second] = args;
    if (args.length === 1) {
        return (x, y, t) => apply(first(x, y, t));
    }

    return (x, y, t) => apply(first(x, y, t), second(x, y, t));
}

/**
 * The formulas of 'text': an array of { evaluate(x, y, t), equation (an
 * equation: the curve where evaluate is 0), uses (the set of the variables
 * it names), text (its own part of 'text') }, one per statement. Throws a
 * FormulaError.
 */
export function compileFormulas(text) {
    const parser = new Parser(tokenize(text));
    const formulas = [];

    while (true) {
        // a statement, and its part of the text (to its end, or the ";")
        const start = parser.peek().column - 1;
        const statement = parser.statement();
        const own = text.slice(start, parser.peek().column - 1).trim();
        formulas.push({ evaluate: compileTree(statement.tree), equation: statement.equation, uses: statement.uses,
                        text: own });

        // ";" then another, or the end
        if (parser.isOperator(";")) {
            parser.at++;
            continue;
        }

        if (parser.peek().kind !== "end") {
            const token = parser.peek();
            throw new FormulaError(`« ${token.value} » inattendu`, token.column);
        }

        return formulas;
    }
}
