#ifndef MATHLIB_CALCULATOR_HPP
#define MATHLIB_CALCULATOR_HPP

#include <vector>

namespace mathlib {

enum class RoundingMode {
    Nearest,
    Truncate,
};

class Calculator {
public:
    int add(int a, int b) const;
    int subtract(int a, int b) const;
    int multiply(int a, int b) const;
    double divide(double numerator, double denominator) const;
    int sum(const std::vector<int>& values) const;
};

}  // namespace mathlib

#endif  // MATHLIB_CALCULATOR_HPP
