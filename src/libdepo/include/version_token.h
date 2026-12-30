#pragma once
#include <string_view>

#include "util.h"


namespace depo::core
{
    class VersionToken {
    public:
        VersionToken(int val = 1, int dig = 3) noexcept;

        explicit VersionToken(std::string_view version);
        bool operator==(const VersionToken& rhs) const noexcept;
        bool operator>(const VersionToken& rhs) const noexcept;
        bool operator<(const VersionToken& rhs) const noexcept;
        void next();
        void setVersion(int value) noexcept;

        void setDigits(int value) noexcept;
        [[nodiscard]] int digits() const noexcept;
        [[nodiscard]] int count() const noexcept;
        [[nodiscard]] std::string str() const;

    private:
        int m_count;
        int m_digits;
        static std::regex m_rgx;
    };



}