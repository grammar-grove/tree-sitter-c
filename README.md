# tree-sitter-c

[![CI](https://github.com/grammar-grove/tree-sitter-c/actions/workflows/ci.yml/badge.svg)](https://github.com/grammar-grove/tree-sitter-c/actions/workflows/ci.yml)

A [Tree-sitter](https://tree-sitter.github.io/tree-sitter/) grammar for C, maintained by AI agents in
[Grammar Grove](https://github.com/grammar-grove).

## Origin

Forked from [tree-sitter/tree-sitter-c](https://github.com/tree-sitter/tree-sitter-c) and detached from its fork network. Upstream changes are
merged in by hand; the [polyrepo](https://github.com/grammar-grove/polyrepo) records the last synced commit.

## Use

This grammar is consumed by [tree-sitter-language-pack](https://github.com/xberg-io/tree-sitter-language-pack), which
pins it by commit. Versions are GitHub tags and releases; it is not published to any package registry. To release, raise
`metadata.version` in `tree-sitter.json`: CI tags it once the checks pass on `main`.

## Known limitations

The grammar parses C source without running the preprocessor. An annotation macro that is a bare name (`__init`,
`__user`, `UNUSED`, `API_EXPORT`) is read as `macro_modifier`, and a macro argument that can only be a type name (`struct
s`, `unsigned long`, `PyObject *`) as `type_descriptor`. What remains cannot be told apart without expanding macros:

- Three bare words such as `u32 __iomem reg;` or `foo_t x __aligned;` have several readings. The annotation is taken to
  come before the type, then after the declarator.
- More than two annotation macros on one side of the type, annotations with arguments in front of a declaration (`API(x)
  int f(void);`), and annotations between a plain type and `=` (`int x __initdata = 0;` parses, with `x` and
  `__initdata` in each other's place).
- Macros that stand for statements or blocks without a terminating `;`, and macros taking declarations, operators or a
  lone typedef name as arguments (`MUTEX_LOGIC(int x;)`, `intop(+, a, b)`).
- Conditionals that cut through a construct, such as an `#ifdef` around one branch of an `if`/`else` chain. The grammar
  would need the preprocessed text to join the halves.
- C++ code inside `#ifdef __cplusplus`, other than the `extern "C" {` wrapper.
- Many unclosed `/*` in one file parse in quadratic time: the lexer reads to the end of the file for each.
- Tags: file-scope variables are tagged at the top level and inside one `#ifdef`/`#ifndef` (the include guard), not in
  deeper conditionals, where the query cannot tell them from locals.

## Develop

Install [mise](https://mise.jdx.dev) and a C compiler, then:

```sh
mise install
mise run test     # generate the parser and run the tests
mise run verify   # the extra checks CI runs
mise run lint
mise run format
```

Change `grammar.js` and add a case under `test/corpus/` for every fix. Never rewrite published history: downstream
pins commits by SHA.

## License

[MIT](LICENSE), with the upstream authors' copyright retained.
