# mathlib Overview

`mathlib` is a small C++17 static library built with modern CMake and verified with CTest.

## Layout

- `CMakeLists.txt`: builds the `mathlib` static library and `test_calculator` CTest target.
- `include/mathlib/calculator.hpp`: public C++ header defining `mathlib::Calculator` and `mathlib::RoundingMode`.
- `src/calculator.cpp`: arithmetic implementation.
- `tests/test_calculator.cpp`: standalone unit tests registered with CTest.

## Local Build & Test

```bash
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```
