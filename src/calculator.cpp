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
    const double quotient = numerator / denominator;
    return quotient == 0.0 ? 0.0 : quotient;
}

int Calculator::sum(const std::vector<int>& values) const {
    int total = 0;
    for (int value : values) {
        total += value;
    }
    return total;
}

}  // namespace mathlib