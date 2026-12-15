#pragma once
#include <regex>
#include <string_view>

namespace depo::util {
    bool isRegexMatch(std::string_view candidate, const char* regex);
    bool isRegexMatch(std::string_view candidate, const std::regex& regex);
    bool isUnreservedAscii(unsigned char c) noexcept;
    std::string percentEncodeReservedAscii(std::string_view value);
    [[nodiscard]] std::string getEnvOrDefault(std::string_view variable, std::string_view defValue);
} // namespace depo::util
