#include "mathlib/calculator.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {

int failures = 0;

void expect_equal(int actual, int expected, const char* label) {
    if (actual != expected) {
        std::cerr << "FAIL: " << label << " (expected " << expected
                  << ", got " << actual << ")\n";
        ++failures;
    }
}

void expect_near(double actual, double expected, double tolerance, const char* label) {
    if (std::fabs(actual - expected) > tolerance) {
        std::cerr << "FAIL: " << label << " (expected " << expected
                  << ", got " << actual << ")\n";
        ++failures;
    }
}

}  // namespace

int main() {
    mathlib::Calculator calc;

    expect_equal(calc.add(2, 3), 5, "add(2, 3)");
    expect_equal(calc.subtract(10, 4), 6, "subtract(10, 4)");
    expect_equal(calc.multiply(3, 7), 21, "multiply(3, 7)");
    expect_near(calc.divide(9.0, 2.0), 4.5, 1e-9, "divide(9.0, 2.0)");
    expect_equal(calc.sum({1, 2, 3, 4}), 10, "sum({1, 2, 3, 4})");
    expect_equal(calc.sum({}), 0, "sum({})");

    const double normalized_zero = calc.divide(0.0, -5.0);
    expect_near(normalized_zero, 0.0, 1e-12, "divide(0.0, -5.0)");
    if (std::signbit(normalized_zero)) {
        std::cerr << "FAIL: divide(0.0, -5.0) should normalize negative zero to +0.0\n";
        ++failures;
    }

    bool threw = false;
    try {
        (void)calc.divide(1.0, 0.0);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    if (!threw) {
        std::cerr << "FAIL: divide by zero should throw std::invalid_argument\n";
        ++failures;
    }

    if (failures != 0) {
        std::cerr << failures << " test(s) failed\n";
        return 1;
    }

    std::cout << "All calculator tests passed.\n";
    return 0;
}