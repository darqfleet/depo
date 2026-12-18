#pragma once
#include <set>
#include <bsoncxx/builder/basic/document.hpp>
#include <chrono>
#include <ranges>
#include <string>
#include "path.h"
#include "util.h"
#include <iostream>


namespace depo::core {
    struct Version {
        std::string m_name;
        std::string m_description;
        std::string m_owner;
        Path m_out;
        Path m_preview;
        std::chrono::time_point<std::chrono::system_clock> m_date;
    };



    inline std::string toString(const Version& ver) {
        std::stringstream out;
        out << "name: " << ver.m_name << "\n";
        out << "description: " << ver.m_description << "\n";
        out << "created: " << std::format("{:%F %H:%M}", ver.m_date) << "\n";
        out << "out: " << ver.m_out.unexpandedString() << "\n";
        out << "preview: " << ver.m_preview.unexpandedString() << "\n";
        out << "owner: " << ver.m_owner << "\n";
        return out.str();
    }

    inline std::ostream& operator<<(std::ostream& stream, const Version& ver) {
        stream << toString(ver);
        return stream;
    }

    struct VersionTimeComparator {
        bool operator()(const Version& l, const Version& r) const {
            if (l.m_date != r.m_date)
            {
                return l.m_date > r.m_date;
            }
            return l.m_name < r.m_name;
        }
    };
    struct VersionNameComparator {
        bool operator()(const Version& l, const Version& r) const {
            if (l.m_name != r.m_name)
            {
                return l.m_name > r.m_name;
            }
            return l.m_date > r.m_date;
        }
    };

    template<typename Comparator = VersionTimeComparator>
    class VersionStore {
    public:
        void push(Version ver) {
            m_store.insert(std::move(ver));
        }
        [[nodiscard]] std::optional<Version> get(std::string_view name) const {
        auto res{std::ranges::find_if(m_store.begin(), m_store.end(),
            [&name](const Version& ver){return ver.m_name==name;})};
            if (res == m_store.end())
            {
                return std::nullopt;
            }
            return *res;
        }

        [[nodiscard]] std::optional<Version> latest() const {
            if (m_store.empty())
            {
                return std::nullopt;
            }
            return *m_store.begin();
        }
        [[nodiscard]] std::string toString()
        {
            std::stringstream out;
            for (const Version& v: m_store)
            {

                out << v << "\n";
            }
            return out.str();
        }
        std::set<Version, Comparator> m_store;
    };


    inline bsoncxx::document::value toBson(const Version& version) {
        bsoncxx::builder::basic::document doc;
        doc.append(bsoncxx::builder::basic::kvp("name", version.m_name));
        doc.append(bsoncxx::builder::basic::kvp("description", version.m_description));
        doc.append(bsoncxx::builder::basic::kvp("owner", version.m_owner));
        doc.append(bsoncxx::builder::basic::kvp("out", version.m_out.unexpandedString()));
        doc.append(bsoncxx::builder::basic::kvp("preview", version.m_preview.unexpandedString()));
        doc.append(bsoncxx::builder::basic::kvp("date", bsoncxx::types::b_date{version.m_date}));
        return doc.extract();
    }


    inline Version toVersion(const bsoncxx::document::value& value) {
        Version ver;
        ver.m_name = value["name"].get_string().value;
        ver.m_description = value["description"].get_string().value;
        ver.m_owner = value["owner"].get_string().value;
        ver.m_out = Path{value["out"].get_string().value};
        ver.m_preview = Path{value["preview"].get_string().value};
        ver.m_date = value["date"].get_date();
        return ver;
    }

    class VersionCounter
    {
    public:
        constexpr explicit VersionCounter(
            const unsigned int val=1,
            const unsigned int dig=3
            ) noexcept: m_count{val}, m_digits{dig}{}

        explicit VersionCounter(std::string_view version)
        {
            if (depo::util::isRegexMatch(version, m_rgx))
            {
                const std::string_view digits{version.substr(1)};
                m_digits = digits.size();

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

        constexpr void next() noexcept
        {
            ++m_count;
        }
        VersionCounter& operator++(int) noexcept
        {
            m_count++;
            return *this;
        }
        void setVersion(const unsigned int value) noexcept
        {
            m_count = value;
        }

        void setDigits(const unsigned int value) noexcept
        {
            m_digits = value;
        }

        [[nodiscard]] std::string str() const
        {
            return std::format("v{:0{}d}",  m_count, m_digits);
        }

    private:
        unsigned int m_count;
        unsigned int m_digits;
        static std::regex m_rgx;
    };

    std::regex VersionCounter::m_rgx{R"(^v\d+$)"};
} // namespace depo::core
