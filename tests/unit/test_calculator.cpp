#include <gtest/gtest.h>
#include "../../src/lib/calculator.h"
#include <thread>
#include <chrono>

class CalculatorTest : public ::testing::Test {
protected:
    math::Calculator calc;
};

TEST_F(CalculatorTest, AddPositiveNumbers) {
    EXPECT_EQ(calc.add(5, 3), 8);
    EXPECT_EQ(calc.add(100, 200), 300);
}

TEST_F(CalculatorTest, AddNegativeNumbers) {
    EXPECT_EQ(calc.add(-5, -3), -8);
    EXPECT_EQ(calc.add(-10, 5), -5);
}

TEST_F(CalculatorTest, SubtractNumbers) {
    EXPECT_EQ(calc.subtract(10, 5), 5);
    EXPECT_EQ(calc.subtract(5, 10), -5);
    EXPECT_EQ(calc.subtract(0, 0), 0);
}

TEST_F(CalculatorTest, MultiplyNumbers) {
    EXPECT_EQ(calc.multiply(5, 3), 15);
    EXPECT_EQ(calc.multiply(-5, 3), -15);
    EXPECT_EQ(calc.multiply(0, 100), 0);
}

TEST_F(CalculatorTest, DivideNumbers) {
    EXPECT_DOUBLE_EQ(calc.divide(10, 2), 5.0);
    EXPECT_DOUBLE_EQ(calc.divide(7, 2), 3.5);
    EXPECT_DOUBLE_EQ(calc.divide(-10, 2), -5.0);
}

TEST_F(CalculatorTest, DivideByZeroThrows) {
    EXPECT_THROW(calc.divide(10, 0), std::invalid_argument);
}

TEST_F(CalculatorTest, PowerCalculation) {
    EXPECT_EQ(calc.power(2, 0), 1);
    EXPECT_EQ(calc.power(2, 3), 8);
    EXPECT_EQ(calc.power(5, 2), 25);
    EXPECT_EQ(calc.power(10, 3), 1000);
}

TEST_F(CalculatorTest, PowerNegativeExponentThrows) {
    EXPECT_THROW(calc.power(2, -1), std::invalid_argument);
}

TEST_F(CalculatorTest, FactorialBaseCases) {
    EXPECT_EQ(calc.factorial(0), 1);
    EXPECT_EQ(calc.factorial(1), 1);
}

TEST_F(CalculatorTest, FactorialPositiveNumbers) {
    EXPECT_EQ(calc.factorial(5), 120);
    EXPECT_EQ(calc.factorial(6), 720);
    EXPECT_EQ(calc.factorial(10), 3628800);
}

TEST_F(CalculatorTest, FactorialNegativeThrows) {
    EXPECT_THROW(calc.factorial(-1), std::invalid_argument);
}

TEST_F(CalculatorTest, FactorialTooLargeThrows) {
    EXPECT_THROW(calc.factorial(21), std::overflow_error);
}

TEST_F(CalculatorTest, HistoryTracking) {
    EXPECT_TRUE(calc.getHistory().empty());

    calc.addToHistory("5 + 3 = 8");
    EXPECT_EQ(calc.getHistory().size(), 1);

    calc.addToHistory("10 * 2 = 20");
    EXPECT_EQ(calc.getHistory().size(), 2);

    auto history = calc.getHistory();
    EXPECT_EQ(history[0], "5 + 3 = 8");
    EXPECT_EQ(history[1], "10 * 2 = 20");
}

TEST_F(CalculatorTest, ClearHistory) {
    calc.addToHistory("Operation 1");
    calc.addToHistory("Operation 2");
    EXPECT_EQ(calc.getHistory().size(), 2);

    calc.clearHistory();
    EXPECT_TRUE(calc.getHistory().empty());
}

// Flaky test simulation - occasionally fails
TEST_F(CalculatorTest, FlakyTimingTest) {
    // This test simulates a timing-dependent operation
    auto start = std::chrono::high_resolution_clock::now();

    int result = calc.add(1000000, 2000000);

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    EXPECT_EQ(result, 3000000);

    // This assertion might occasionally fail due to system load
    // but passes most of the time - perfect for flake detection
    EXPECT_LT(duration.count(), 10000) << "Operation took too long: " << duration.count() << "us";
}

// Another potentially flaky test
TEST_F(CalculatorTest, FlakyRandomTest) {
    // Simulate flakiness based on timing
    auto now = std::chrono::system_clock::now();
    auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();

    // Fails approximately 10% of the time
    EXPECT_NE(millis % 10, 7) << "Flaky test failed due to timing";
}
