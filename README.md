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

The grammar parses C source without running the preprocessor, so these leave `ERROR` nodes:

- Macros used as annotations: `int a UNUSED`, `static int __init f(void)`, `void __iomem *p`, `API_EXPORT int f(void);`,
  `void f(void) PRINTF(1, 2);`. Whether a bare identifier there is a type, a qualifier or nothing is only known once the
  macro is expanded.
- Macros that stand for statements or blocks without a terminating `;`, and macros taking type names or other
  non-expressions as arguments (`va_arg` and `offsetof` are built in).
- Conditionals that cut through a construct, such as an `#ifdef` around one branch of an `if`/`else` chain.
- C++ code inside `#ifdef __cplusplus`, other than the `extern "C" {` wrapper.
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
