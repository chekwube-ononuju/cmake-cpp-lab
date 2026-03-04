#pragma once

#include <string>
#include <vector>

namespace math {

class Calculator {
public:
    Calculator();

    // Basic operations
    int add(int a, int b) const;
    int subtract(int a, int b) const;
    int multiply(int a, int b) const;
    double divide(int a, int b) const;

    // Advanced operations
    int power(int base, int exponent) const;
    int factorial(int n) const;

    // History tracking
    void addToHistory(const std::string& operation);
    std::vector<std::string> getHistory() const;
    void clearHistory();

private:
    std::vector<std::string> history_;
};

} // namespace math
