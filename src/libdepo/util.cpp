#include "util.h"
#include "env.h"
#include <regex>

bool depo::util::isRegexMatch(std::string_view candidate, const char* regex) {
    return std::regex_match(candidate.cbegin(), candidate.cend(), std::regex{regex});
}
bool depo::util::isRegexMatch(std::string_view candidate, const std::regex& regex) {
    return std::regex_match(candidate.cbegin(), candidate.cend(), regex);
}
bool depo::util::isUnreservedAscii(unsigned char c) noexcept {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '.' ||
        c == '_' || c == '~';
}


std::string depo::util::percentEncodeReservedAscii(std::string_view value) {
    std::string str{};
    str.reserve(value.size());
    constexpr char hex[] = "0123456789ABCDEF";
    for (unsigned char c : value)
    {
        if (isUnreservedAscii(c))
        {
            str.push_back(static_cast<char>(c));
        }
        else
        {
            str.push_back('%');
            str.push_back(hex[(c >> 4) & 0x0f]);
            str.push_back(hex[c & 0x0f]);
        }
    }
    return str;
}

std::string depo::util::getEnvOrDefault(std::string_view variable, std::string_view defValue) {
    if (std::string var{depo::core::Env::get(variable)}; !var.empty())
    {
        return var;
    }
    return std::string{defValue};
}
