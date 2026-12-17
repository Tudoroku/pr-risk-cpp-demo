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
        total += value;
    }
    return total;
}

double compute_mean(const std::vector<int>& values) {
    if (values.empty()) {
        throw std::invalid_argument("Cannot compute mean of an empty vector");
    }
    Calculator calc;
    return static_cast<double>(calc.sum(values)) / static_cast<double>(values.size());
}

int clamp_value(int value, int min_value, int max_value) {
    if (min_value > max_value) {
        throw std::invalid_argument("min_value must not exceed max_value");
    }
    if (value < min_value) {
        return min_value;
    }
    if (value > max_value) {
        return max_value;
    }
    return value;
}

}  // namespace mathlib