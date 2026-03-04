#pragma once

#include <string>
#include <vector>

namespace utils {

class StringUtils {
public:
    // String manipulation
    static std::string toUpper(const std::string& str);
    static std::string toLower(const std::string& str);
    static std::string trim(const std::string& str);

    // String analysis
    static bool isPalindrome(const std::string& str);
    static int countWords(const std::string& str);
    static std::vector<std::string> split(const std::string& str, char delimiter);

    // String transformation
    static std::string reverse(const std::string& str);
    static std::string repeat(const std::string& str, int times);
};

} // namespace utils
