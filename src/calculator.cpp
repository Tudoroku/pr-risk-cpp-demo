#include "mathlib/calculator.hpp"

#include <stdexcept>

namespace mathlib {

int Calculator::add(int a, int b) const {
    return a + b;
}

int Calculator::subtract(int a, int b) const {
    return a - b;
}

int Calculator::multiply(int a, int b) const {
    return a * b;
}

double Calculator::divide(double numerator, double denominator) const {
    if (denominator == 0.0) {
        throw std::invalid_argument("Division by zero");
    }
    return numerator / denominator;
}

int Calculator::sum(const std::vector<int>& values) const {
    int total = 0;
    for (int value : values) {
        // Intentional compile error for pr-risk Scenario 5 (--run-checks build failure demo)
        accumulated_total += value;
    }
    return total;
}

}  // namespace mathlib