#include <format>
#include <charconv>

#include "version_token.h"


std::regex depo::core::VersionToken::m_rgx{R"(^v\d+$)"};

using namespace depo::core;

VersionToken::VersionToken(int val, int dig) noexcept :
           m_count{val}, m_digits{dig}
{
    if (m_count <=0 )
    {
        m_count = 1;
    }
}

VersionToken::VersionToken(std::string_view version)
{
    if (depo::util::isRegexMatch(version, m_rgx))
    {
        const std::string_view digits{version.substr(1)};
        m_digits = static_cast<int>(digits.size());

        int value = 0;
        const auto [ptr, ec] = std::from_chars(digits.data(), digits.data() + digits.size(), value);

        if (ec == std::errc{} && ptr == digits.data() + digits.size())
        {
            m_count = (value == 0) ? 1 : value;
            return;
        }
    }
    m_count = 1;
    m_digits = 3;
}

bool VersionToken::operator==(const VersionToken& rhs) const noexcept { return m_count == rhs.m_count; }
bool VersionToken::operator>(const VersionToken& rhs) const noexcept { return m_count > rhs.m_count; }
bool VersionToken::operator<(const VersionToken& rhs) const noexcept { return m_count < rhs.m_count; }
void VersionToken::next() { ++m_count;}

void VersionToken::setVersion(const int value) noexcept
{
    m_count = (value <= 0) ? 1 : value;
}

void VersionToken::setDigits(int value) noexcept { m_digits = value; }
int VersionToken::digits() const noexcept { return m_digits; }
int VersionToken::count() const noexcept { return m_count; }
std::string VersionToken::str() const { return std::format("v{:0{}d}", m_count, m_digits); }
