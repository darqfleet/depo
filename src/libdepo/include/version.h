#pragma once
#include <bsoncxx/builder/basic/document.hpp>
#include <chrono>
#include <iostream>
#include <ranges>
#include <set>
#include <string>
#include <bsoncxx/builder/basic/array.hpp>

#include "path.h"
#include "util.h"


namespace depo::core {
    class VersionToken {
    public:
        VersionToken(const int val = 1, const int dig = 3) noexcept :
            m_count{val}, m_digits{dig}
        {
            if (m_count <=0 )
            {
                m_count = 1;
            }
        }

        explicit VersionToken(std::string_view version) {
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
        bool operator==(const VersionToken& rhs) const noexcept { return m_count == rhs.m_count; }
        bool operator>(const VersionToken& rhs) const noexcept { return m_count > rhs.m_count; }
        bool operator<(const VersionToken& rhs) const noexcept { return m_count < rhs.m_count; }
        constexpr void next() noexcept { ++m_count; }
        VersionToken& operator++(int) noexcept {
            m_count++;
            return *this;
        }
        void setVersion(const int value) noexcept { m_count = value; }

        void setDigits(const int value) noexcept { m_digits = value; }
        [[nodiscard]] int digits() const noexcept { return m_digits; }
        [[nodiscard]] int count() const noexcept { return m_count; }
        [[nodiscard]] std::string str() const { return std::format("v{:0{}d}", m_count, m_digits); }

    private:
        int m_count;
        int m_digits;
        static std::regex m_rgx;
    };

    std::regex VersionToken::m_rgx{R"(^v\d+$)"};


    struct Version {
        VersionToken m_token;
        std::string m_description;
        std::string m_owner;
        Path m_out;
        Path m_preview;
        std::chrono::time_point<std::chrono::system_clock> m_date;
    };


    inline std::string toString(const Version& ver) {
        std::stringstream out;
        out << "token: " << ver.m_token.count() << "\n";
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
    inline bsoncxx::document::value toBson(const Version& version) {
        bsoncxx::builder::basic::document doc;
        doc.append(bsoncxx::builder::basic::kvp("token", bsoncxx::types::b_int32(version.m_token.count())));
        doc.append(bsoncxx::builder::basic::kvp("description", version.m_description));
        doc.append(bsoncxx::builder::basic::kvp("owner", version.m_owner));
        doc.append(bsoncxx::builder::basic::kvp("out", version.m_out.unexpandedString()));
        doc.append(bsoncxx::builder::basic::kvp("preview", version.m_preview.unexpandedString()));
        doc.append(bsoncxx::builder::basic::kvp("date", bsoncxx::types::b_date{version.m_date}));
        return doc.extract();
    }


    inline Version toVersion(const bsoncxx::document::value& value) {
        Version ver;
        ver.m_token = VersionToken{value["token"].get_int32()};
        ver.m_description = value["description"].get_string().value;
        ver.m_owner = value["owner"].get_string().value;
        ver.m_out = Path{value["out"].get_string().value};
        ver.m_preview = Path{value["preview"].get_string().value};
        ver.m_date = value["date"].get_date();
        return ver;
    }

    struct VersionTimeComparator {
        bool operator()(const Version& l, const Version& r) const {
            if (l.m_date != r.m_date)
            {
                return l.m_date > r.m_date;
            }
            return l.m_token < r.m_token;
        }
    };
    struct VersionTokenComparator {
        bool operator()(const Version& l, const Version& r) const {
            if (l.m_token != r.m_token)
            {
                return l.m_token > r.m_token;
            }
            return l.m_date > r.m_date;
        }
    };

    template <typename Comparator = VersionTimeComparator>
    class VersionStore {
    public:
        void push(Version ver) { m_store.insert(std::move(ver)); }
        [[nodiscard]] std::optional<Version> get(int count) const {
            auto res{std::ranges::find_if(m_store.begin(), m_store.end(),
                                          [&count](const Version& ver) { return ver.m_token.count() == count; })};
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
        [[nodiscard]] std::string toString() {
            std::stringstream out;
            for (const Version& v : m_store)
            {

                out << v << "\n";
            }
            return out.str();
        }

        [[nodiscard]] bsoncxx::document::value toBson() const
        {
            bsoncxx::builder::basic::document doc;
            bsoncxx::builder::basic::array versions;
            for (const Version& ver: m_store)
            {
                versions.append(depo::core::toBson(ver));
            }
            doc.append(bsoncxx::builder::basic::kvp("versions", versions));
            return doc.extract();

        }
        std::set<Version, Comparator> m_store;
    };




} // namespace depo::core
