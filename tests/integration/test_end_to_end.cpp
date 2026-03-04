#include <gtest/gtest.h>
#include "../../src/lib/calculator.h"
#include "../../src/lib/string_utils.h"
#include <vector>
#include <algorithm>

// End-to-end test: Simulating real application usage
TEST(EndToEndTest, CalculatorSession) {
    math::Calculator calc;

    // User performs a series of calculations
    EXPECT_EQ(calc.add(10, 5), 15);
    calc.addToHistory("10 + 5 = 15");

    EXPECT_EQ(calc.multiply(3, 7), 21);
    calc.addToHistory("3 * 7 = 21");

    EXPECT_DOUBLE_EQ(calc.divide(20, 4), 5.0);
    calc.addToHistory("20 / 4 = 5");

    // Verify history
    auto history = calc.getHistory();
    EXPECT_EQ(history.size(), 3);

    // Process history with string utils
    for (const auto& entry : history) {
        EXPECT_GT(utils::StringUtils::countWords(entry), 0);
    }
}

// End-to-end test: String processing pipeline
TEST(EndToEndTest, StringProcessingPipeline) {
    std::vector<std::string> inputs = {
        "Hello World",
        "  Trim Me  ",
        "UPPERCASE",
        "A man a plan a canal Panama"
    };

    std::vector<std::string> processed;

    for (const auto& input : inputs) {
        // Step 1: Trim
        std::string step1 = utils::StringUtils::trim(input);

        // Step 2: Convert to lower
        std::string step2 = utils::StringUtils::toLower(step1);

        // Step 3: Check if palindrome
        bool isPalindrome = utils::StringUtils::isPalindrome(step2);

        if (isPalindrome) {
            processed.push_back(utils::StringUtils::toUpper(step2));
        } else {
            processed.push_back(step2);
        }
    }

    EXPECT_EQ(processed.size(), 4);

    // Verify palindrome was uppercased
    EXPECT_EQ(processed[3], "A MAN A PLAN A CANAL PANAMA");
}

// End-to-end test: Mixed operations
TEST(EndToEndTest, MixedOperations) {
    math::Calculator calc;

    // Calculate some values
    int sum = calc.add(100, 200);
    int product = calc.multiply(10, 10);
    int power = calc.power(2, 10);

    // Create a report string
    std::string report = "Sum: " + std::to_string(sum) + ", ";
    report += "Product: " + std::to_string(product) + ", ";
    report += "Power: " + std::to_string(power);

    // Process the report
    int wordCount = utils::StringUtils::countWords(report);
    EXPECT_EQ(wordCount, 6);

    std::string upperReport = utils::StringUtils::toUpper(report);
    EXPECT_TRUE(upperReport.find("SUM:") != std::string::npos);

    // Store in history
    calc.addToHistory(report);
    EXPECT_EQ(calc.getHistory().size(), 1);
}

// End-to-end test: Error recovery
TEST(EndToEndTest, ErrorRecoveryScenario) {
    math::Calculator calc;

    // Start with valid operations
    EXPECT_EQ(calc.add(10, 20), 30);
    calc.addToHistory("10 + 20 = 30");

    // Encounter an error
    EXPECT_THROW(calc.divide(10, 0), std::invalid_argument);

    // Continue with valid operations after error
    EXPECT_EQ(calc.subtract(50, 25), 25);
    calc.addToHistory("50 - 25 = 25");

    // Verify history still intact
    EXPECT_EQ(calc.getHistory().size(), 2);

    // Process history strings
    for (const auto& entry : calc.getHistory()) {
        EXPECT_FALSE(utils::StringUtils::trim(entry).empty());
    }
}

// End-to-end test: Large data processing
TEST(EndToEndTest, LargeDataProcessing) {
    math::Calculator calc;
    std::vector<std::string> results;

    // Process 50 numbers
    for (int i = 1; i <= 50; ++i) {
        int squared = calc.power(i, 2);
        std::string result = "Square of " + std::to_string(i) + " = " + std::to_string(squared);

        // Apply string transformations
        if (i % 2 == 0) {
            result = utils::StringUtils::toUpper(result);
        } else {
            result = utils::StringUtils::toLower(result);
        }

        results.push_back(result);

        // Add every 10th to history
        if (i % 10 == 0) {
            calc.addToHistory(result);
        }
    }

    EXPECT_EQ(results.size(), 50);
    EXPECT_EQ(calc.getHistory().size(), 5);

    // Verify some specific results
    EXPECT_TRUE(results[0].find("square of 1") != std::string::npos);
    EXPECT_TRUE(results[1].find("SQUARE OF 2") != std::string::npos);
}
