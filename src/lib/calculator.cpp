#include "calculator.h"
#include <stdexcept>
#include <cmath>

namespace math {

Calculator::Calculator() = default;

int Calculator::add(int a, int b) const {
    return a + b;
}

int Calculator::subtract(int a, int b) const {
    return a - b;
}

int Calculator::multiply(int a, int b) const {
    return a * b;
}

double Calculator::divide(int a, int b) const {
    if (b == 0) {
        throw std::invalid_argument("Division by zero");
    }
    return static_cast<double>(a) / b;
}

int Calculator::power(int base, int exponent) const {
    if (exponent < 0) {
        throw std::invalid_argument("Negative exponent not supported");
    }
    return static_cast<int>(std::pow(base, exponent));
}

int Calculator::factorial(int n) const {
    if (n < 0) {
        throw std::invalid_argument("Factorial of negative number");
    }
    if (n > 20) {
        throw std::overflow_error("Factorial too large");
    }
    if (n == 0 || n == 1) {
        return 1;
    }
    int result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= i;
    }
    return result;
}

void Calculator::addToHistory(const std::string& operation) {
    history_.push_back(operation);
}

std::vector<std::string> Calculator::getHistory() const {
    return history_;
}

void Calculator::clearHistory() {
    history_.clear();
}

} // namespace math
