#include "../lib/calculator.h"
#include "../lib/string_utils.h"
#include <iostream>
#include <string>
#include <sstream>

void printHelp() {
    std::cout << "Available commands:\n";
    std::cout << "  calc <operation> <a> <b>  - Perform calculation (add, sub, mul, div)\n";
    std::cout << "  power <base> <exp>        - Calculate base^exp\n";
    std::cout << "  fact <n>                  - Calculate factorial of n\n";
    std::cout << "  upper <text>              - Convert text to uppercase\n";
    std::cout << "  lower <text>              - Convert text to lowercase\n";
    std::cout << "  palindrome <text>         - Check if text is palindrome\n";
    std::cout << "  words <text>              - Count words in text\n";
    std::cout << "  reverse <text>            - Reverse the text\n";
    std::cout << "  help                      - Show this help\n";
    std::cout << "  exit                      - Exit the CLI\n";
}

void processCommand(const std::string& input, math::Calculator& calc) {
    std::istringstream iss(input);
    std::string cmd;
    iss >> cmd;

    if (cmd == "help") {
        printHelp();
    } else if (cmd == "exit") {
        std::cout << "Goodbye!\n";
        exit(0);
    } else if (cmd == "calc") {
        std::string op;
        int a, b;
        iss >> op >> a >> b;

        try {
            if (op == "add") {
                std::cout << "Result: " << calc.add(a, b) << "\n";
            } else if (op == "sub") {
                std::cout << "Result: " << calc.subtract(a, b) << "\n";
            } else if (op == "mul") {
                std::cout << "Result: " << calc.multiply(a, b) << "\n";
            } else if (op == "div") {
                std::cout << "Result: " << calc.divide(a, b) << "\n";
            } else {
                std::cout << "Unknown operation: " << op << "\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    } else if (cmd == "power") {
        int base, exp;
        iss >> base >> exp;
        try {
            std::cout << "Result: " << calc.power(base, exp) << "\n";
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    } else if (cmd == "fact") {
        int n;
        iss >> n;
        try {
            std::cout << "Result: " << calc.factorial(n) << "\n";
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    } else if (cmd == "upper") {
        std::string text;
        std::getline(iss, text);
        std::cout << "Result: " << utils::StringUtils::toUpper(utils::StringUtils::trim(text)) << "\n";
    } else if (cmd == "lower") {
        std::string text;
        std::getline(iss, text);
        std::cout << "Result: " << utils::StringUtils::toLower(utils::StringUtils::trim(text)) << "\n";
    } else if (cmd == "palindrome") {
        std::string text;
        std::getline(iss, text);
        bool result = utils::StringUtils::isPalindrome(utils::StringUtils::trim(text));
        std::cout << "Result: " << (result ? "Yes, it's a palindrome" : "No, not a palindrome") << "\n";
    } else if (cmd == "words") {
        std::string text;
        std::getline(iss, text);
        std::cout << "Result: " << utils::StringUtils::countWords(text) << " words\n";
    } else if (cmd == "reverse") {
        std::string text;
        std::getline(iss, text);
        std::cout << "Result: " << utils::StringUtils::reverse(utils::StringUtils::trim(text)) << "\n";
    } else {
        std::cout << "Unknown command: " << cmd << "\n";
        std::cout << "Type 'help' for available commands.\n";
    }
}

int main() {
    math::Calculator calc;

    std::cout << "=== Calculator & String Utils CLI ===\n";
    std::cout << "Type 'help' for available commands.\n\n";

    std::string input;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, input)) {
            break;
        }

        if (input.empty()) {
            continue;
        }

        processCommand(input, calc);
    }

    return 0;
}
