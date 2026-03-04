#include <gtest/gtest.h>
#include "../../src/lib/string_utils.h"

TEST(StringUtilsTest, ToUpper) {
    EXPECT_EQ(utils::StringUtils::toUpper("hello"), "HELLO");
    EXPECT_EQ(utils::StringUtils::toUpper("Hello World"), "HELLO WORLD");
    EXPECT_EQ(utils::StringUtils::toUpper("123abc"), "123ABC");
    EXPECT_EQ(utils::StringUtils::toUpper(""), "");
}

TEST(StringUtilsTest, ToLower) {
    EXPECT_EQ(utils::StringUtils::toLower("HELLO"), "hello");
    EXPECT_EQ(utils::StringUtils::toLower("Hello World"), "hello world");
    EXPECT_EQ(utils::StringUtils::toLower("123ABC"), "123abc");
    EXPECT_EQ(utils::StringUtils::toLower(""), "");
}

TEST(StringUtilsTest, Trim) {
    EXPECT_EQ(utils::StringUtils::trim("  hello  "), "hello");
    EXPECT_EQ(utils::StringUtils::trim("\t\ntest\r\n"), "test");
    EXPECT_EQ(utils::StringUtils::trim("no-trim"), "no-trim");
    EXPECT_EQ(utils::StringUtils::trim("   "), "");
    EXPECT_EQ(utils::StringUtils::trim(""), "");
}

TEST(StringUtilsTest, IsPalindrome) {
    EXPECT_TRUE(utils::StringUtils::isPalindrome("racecar"));
    EXPECT_TRUE(utils::StringUtils::isPalindrome("A man a plan a canal Panama"));
    EXPECT_TRUE(utils::StringUtils::isPalindrome("Was it a car or a cat I saw"));
    EXPECT_TRUE(utils::StringUtils::isPalindrome("Madam"));
    EXPECT_FALSE(utils::StringUtils::isPalindrome("hello"));
    EXPECT_FALSE(utils::StringUtils::isPalindrome("world"));
    EXPECT_TRUE(utils::StringUtils::isPalindrome(""));
    EXPECT_TRUE(utils::StringUtils::isPalindrome("a"));
}

TEST(StringUtilsTest, CountWords) {
    EXPECT_EQ(utils::StringUtils::countWords("hello world"), 2);
    EXPECT_EQ(utils::StringUtils::countWords("one two three four"), 4);
    EXPECT_EQ(utils::StringUtils::countWords("   multiple   spaces   "), 2);
    EXPECT_EQ(utils::StringUtils::countWords("single"), 1);
    EXPECT_EQ(utils::StringUtils::countWords(""), 0);
    EXPECT_EQ(utils::StringUtils::countWords("   "), 0);
}

TEST(StringUtilsTest, Split) {
    auto result = utils::StringUtils::split("a,b,c", ',');
    ASSERT_EQ(result.size(), 3);
    EXPECT_EQ(result[0], "a");
    EXPECT_EQ(result[1], "b");
    EXPECT_EQ(result[2], "c");

    result = utils::StringUtils::split("one:two:three", ':');
    ASSERT_EQ(result.size(), 3);
    EXPECT_EQ(result[0], "one");
    EXPECT_EQ(result[1], "two");
    EXPECT_EQ(result[2], "three");

    result = utils::StringUtils::split("no-delimiter", ',');
    ASSERT_EQ(result.size(), 1);
    EXPECT_EQ(result[0], "no-delimiter");

    result = utils::StringUtils::split("", ',');
    ASSERT_EQ(result.size(), 1);
    EXPECT_EQ(result[0], "");
}

TEST(StringUtilsTest, Reverse) {
    EXPECT_EQ(utils::StringUtils::reverse("hello"), "olleh");
    EXPECT_EQ(utils::StringUtils::reverse("racecar"), "racecar");
    EXPECT_EQ(utils::StringUtils::reverse("12345"), "54321");
    EXPECT_EQ(utils::StringUtils::reverse("a"), "a");
    EXPECT_EQ(utils::StringUtils::reverse(""), "");
}

TEST(StringUtilsTest, Repeat) {
    EXPECT_EQ(utils::StringUtils::repeat("hi", 3), "hihihi");
    EXPECT_EQ(utils::StringUtils::repeat("abc", 2), "abcabc");
    EXPECT_EQ(utils::StringUtils::repeat("x", 5), "xxxxx");
    EXPECT_EQ(utils::StringUtils::repeat("test", 0), "");
    EXPECT_EQ(utils::StringUtils::repeat("", 5), "");
}

TEST(StringUtilsTest, CombinedOperations) {
    std::string text = "  Hello World  ";
    text = utils::StringUtils::trim(text);
    EXPECT_EQ(text, "Hello World");

    text = utils::StringUtils::toUpper(text);
    EXPECT_EQ(text, "HELLO WORLD");

    text = utils::StringUtils::reverse(text);
    EXPECT_EQ(text, "DLROW OLLEH");
}
