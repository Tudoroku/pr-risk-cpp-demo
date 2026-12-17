# mathlib Overview

`mathlib` is a small C++17 static library built with modern CMake and verified with CTest.

## Layout

- `CMakeLists.txt`: builds the `mathlib` static library and `test_calculator` CTest target.
- `include/mathlib/calculator.hpp`: public C++ header defining `mathlib::Calculator` and `mathlib::RoundingMode`.
- `src/calculator.cpp`: arithmetic implementation.
- `tests/test_calculator.cpp`: standalone unit tests registered with CTest.

## Public API Summary

- `Calculator::add(int, int)`: returns the integer sum of two operands.
- `Calculator::subtract(int, int)`: returns the difference `a - b`.
- `Calculator::multiply(int, int)`: returns the product `a * b`.
- `Calculator::divide(double, double)`: divides `numerator` by `denominator`, throwing `std::invalid_argument` when `denominator == 0.0`.
- `Calculator::sum(const std::vector<int>&)`: sums all elements in a vector (returns `0` for an empty vector).

## Local Build & Test

```bash
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```