#include "../lib/calculator.h"
#include "../lib/string_utils.h"
#include <iostream>
#include <iomanip>

void printBanner() {
    std::cout << "========================================\n";
    std::cout << "  Calculator & String Utils App\n";
    std::cout << "========================================\n\n";
}

void demoCalculator() {
    std::cout << "--- Calculator Demo ---\n";
    math::Calculator calc;

    int a = 10, b = 5;
    std::cout << "a = " << a << ", b = " << b << "\n";
    std::cout << "add(a, b) = " << calc.add(a, b) << "\n";
    std::cout << "subtract(a, b) = " << calc.subtract(a, b) << "\n";
    std::cout << "multiply(a, b) = " << calc.multiply(a, b) << "\n";
    std::cout << "divide(a, b) = " << std::fixed << std::setprecision(2)
              << calc.divide(a, b) << "\n";
    std::cout << "power(2, 8) = " << calc.power(2, 8) << "\n";
    std::cout << "factorial(5) = " << calc.factorial(5) << "\n\n";

    // History demo
    calc.addToHistory("10 + 5 = 15");
    calc.addToHistory("10 * 5 = 50");
    std::cout << "History (" << calc.getHistory().size() << " entries):\n";
    for (const auto& entry : calc.getHistory()) {
        std::cout << "  - " << entry << "\n";
    }
    std::cout << "\n";
}

void demoStringUtils() {
    std::cout << "--- String Utils Demo ---\n";

    std::string text = "Hello World";
    std::cout << "Original: \"" << text << "\"\n";
    std::cout << "Upper: \"" << utils::StringUtils::toUpper(text) << "\"\n";
    std::cout << "Lower: \"" << utils::StringUtils::toLower(text) << "\"\n";
    std::cout << "Reversed: \"" << utils::StringUtils::reverse(text) << "\"\n";
    std::cout << "Word count: " << utils::StringUtils::countWords(text) << "\n\n";

    std::string palindrome = "A man a plan a canal Panama";
    std::cout << "\"" << palindrome << "\"\n";
    std::cout << "Is palindrome? " << (utils::StringUtils::isPalindrome(palindrome) ? "Yes" : "No") << "\n\n";

    std::string csv = "apple,banana,cherry";
    std::cout << "Split \"" << csv << "\" by ',':\n";
    auto parts = utils::StringUtils::split(csv, ',');
    for (const auto& part : parts) {
        std::cout << "  - " << part << "\n";
    }
    std::cout << "\n";
}

int main() {
    printBanner();
    demoCalculator();
    demoStringUtils();

    std::cout << "Application completed successfully!\n";
    return 0;
}
