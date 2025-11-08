# TurlipCpp

TurlipCpp is a beginner-friendly C++ wrapper/library that provides human-readable commands
to simplify common C++ syntax for developers. It's intentionally small and modular so
you can read the code, learn how the sugar maps to standard C++, and extend it.

## Overview

Key features:
- Friendly aliases: `num` (double), `text` (std::string), `truefalse` (bool)
- Print/input helpers: `tprint(...)`, `tinput(prompt)`
- Control flow helpers: `check(...).otherwise(...)`, `repeat(n, lambda)`, `loop_while(cond, body)`
- Function sugar: `DO(name, (args)) { ... }` defines a named lambda
- Project macros: `START` -> `int main()`, `TYPE(name)` -> `class name`, `self` -> `(*this)`

This starter focuses on clarity and documentation. Each helper is implemented in
`include/turlipcore.h` and `src/turlipcore.cpp`. Examples live in `examples/`.

## Installation / Build

This is a header + source C++ project. A simple way to build the main program and
examples using a common compiler (g++ or MSVC):

Using g++ (on Windows, use MSYS2 / MinGW or WSL):

```bash
g++ -std=c++17 -Iinclude main.cpp src/turlipcore.cpp -o turlip_main
```

Build an example:

```bash
g++ -std=c++17 -Iinclude examples/print_input.cpp src/turlipcore.cpp -o examples/print_input
```

Using MSVC (Developer Command Prompt):

```powershell
cl /EHsc /Iinclude main.cpp src\turlipcore.cpp
```

Notes:
- The project uses simple macros for readability. Beginners should inspect the
  macros and implementations in `include/turlipcore.h`.

Local build note: In the environment where this starter was created, a compiler
wasn't available in the automated terminal. To build locally, ensure you have
one of the following installed and available on PATH:

- g++ (from MinGW-w64 or MSYS2) — use the g++ commands shown above
- MSVC (Developer Command Prompt) — use the cl command shown above

If you run into compilation errors, open an issue or ask for help with the
diagnostic output and I'll help fix them.

## Examples

- `examples/print_input.cpp`: printing and input
- `examples/variables.cpp`: using `num`, `text`, `truefalse`
- `examples/simple_loop.cpp`: `repeat` and `loop_while`
- `examples/function_demo.cpp`: `DO` macro for functions
- `examples/class_demo.cpp`: `TYPE` macro and basic class usage

## How it maps to standard C++

Each helper is a thin layer over C++:
- `tprint(...)` streams values to `std::cout` and appends a newline.
- `tinput(prompt)` prints the prompt then calls `std::getline(std::cin, ...)`.
- `check(cond, thenLambda).otherwise(elseLambda)` calls the appropriate lambda
  based on the condition — identical semantics to `if/else`.
- `DO(name, (args)) { ... }` expands to a named lambda; it's not a true free
  function declaration, but it behaves similarly.

## Contributing

This project is intentionally small. Good first contributions:
- Add array helpers and container sugar
- Implement numeric parsing helpers and error handling for `tinput`
- Add unit tests and CI configuration
- Improve documentation and add more examples

Please open issues/pull requests with clear descriptions. Keep changes small and
document how the new sugar maps back to standard C++.

## License

MIT-style — feel free to modify and redistribute.
