#include <gtest/gtest.h>
#include "../../src/lib/calculator.h"
#include "../../src/lib/string_utils.h"

// Integration test: Calculator and String Utils working together
TEST(IntegrationTest, CalculatorWithStringFormatting) {
    math::Calculator calc;

    // Perform calculations
    int sum = calc.add(10, 20);
    int product = calc.multiply(5, 6);

    // Format results as strings
    std::string sumStr = std::to_string(sum);
    std::string productStr = std::to_string(product);

    // Use string utils on results
    EXPECT_EQ(utils::StringUtils::reverse(sumStr), "03");
    EXPECT_EQ(utils::StringUtils::reverse(productStr), "03");

    // Create operation history with string operations
    std::string operation = "Result: " + sumStr;
    calc.addToHistory(operation);

    EXPECT_EQ(calc.getHistory().size(), 1);
}

// Integration test: Complex workflow
TEST(IntegrationTest, ComplexWorkflow) {
    math::Calculator calc;

    // Calculate factorial
    int fact5 = calc.factorial(5);
    EXPECT_EQ(fact5, 120);

    // Convert to string and manipulate
    std::string factStr = std::to_string(fact5);
    std::string repeated = utils::StringUtils::repeat(factStr, 3);
    EXPECT_EQ(repeated, "120120120");

    // Word count on repeated string
    std::string sentence = "The factorial is " + factStr;
    EXPECT_EQ(utils::StringUtils::countWords(sentence), 4);

    // Track in history
    calc.addToHistory("factorial(5) = " + factStr);
    EXPECT_FALSE(calc.getHistory().empty());
}

// Integration test: Error handling across modules
TEST(IntegrationTest, ErrorHandlingAcrossModules) {
    math::Calculator calc;

    // Test exception propagation
    EXPECT_THROW({
        try {
            calc.divide(100, 0);
        } catch (const std::invalid_argument& e) {
            std::string error = e.what();
            std::string upperError = utils::StringUtils::toUpper(error);
            EXPECT_FALSE(upperError.empty());
            throw;
        }
    }, std::invalid_argument);
}

// Integration test: Performance with both modules
TEST(IntegrationTest, PerformanceTest) {
    math::Calculator calc;

    // Perform multiple operations
    for (int i = 0; i < 100; ++i) {
        int result = calc.add(i, i * 2);
        std::string resultStr = std::to_string(result);

        if (i % 10 == 0) {
            calc.addToHistory("Iteration " + std::to_string(i) + ": " + resultStr);
        }

        // String operations
        utils::StringUtils::reverse(resultStr);
        utils::StringUtils::toUpper(resultStr);
    }

    // Verify history size
    EXPECT_EQ(calc.getHistory().size(), 10);
}

// Integration test: Data transformation pipeline
TEST(IntegrationTest, DataTransformationPipeline) {
    math::Calculator calc;

    // Input data
    std::vector<int> numbers = {5, 10, 15, 20};
    std::vector<std::string> results;

    // Process each number
    for (int num : numbers) {
        int squared = calc.power(num, 2);
        std::string squaredStr = std::to_string(squared);

        // Transform string
        std::string upper = utils::StringUtils::toUpper("result: " + squaredStr);
        results.push_back(upper);

        calc.addToHistory(upper);
    }

    // Verify results
    EXPECT_EQ(results.size(), 4);
    EXPECT_EQ(calc.getHistory().size(), 4);

    // Verify some specific results
    EXPECT_EQ(results[0], "RESULT: 25");
    EXPECT_EQ(results[3], "RESULT: 400");
}
