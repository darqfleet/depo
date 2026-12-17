#pragma once
#include <set>
#include <bsoncxx/builder/basic/document.hpp>
#include <chrono>
#include <ranges>
#include <string>
#include "path.h"
#include <iostream>


namespace depo::core {
    struct Version {
        std::string m_name;
        std::string m_description;
        std::string m_owner;
        Path m_out;
        Path m_preview;
        std::chrono::time_point<std::chrono::system_clock> m_date;
        bool operator>(const Version& ver) const {
            return  m_date > ver.m_date;
        }
        bool operator<(const Version& ver) const {
            return  m_date < ver.m_date;
        }
    };



    inline std::string toString(const Version& ver) {
        std::stringstream out;
        out << "name: " << ver.m_name << "\n";
        out << "description: " << ver.m_description << "\n";
        out << "created: " << std::format("{:%F %H:%M}", ver.m_date) << "\n";
        out << "preview: " << ver.m_out.unexpandedString() << "\n";
        out << "owner: " << ver.m_owner << "\n";
        return out.str();
    }

    inline std::ostream& operator<<(std::ostream& stream, const Version& ver) {
        stream << toString(ver);
        return stream;
    }

    template<typename T>
    class VersionStore {
    public:
        void push(Version& ver) {
            m_store.insert(std::move(ver));
        }
        [[nodiscard]] Version get(std::string_view name) const {
        auto res{std::ranges::find_if(m_store.begin(), m_store.end(),
            [&name](const Version& ver){return ver.m_name==name;})};
            Version ver;
            if (res != m_store.end())
            {
                ver = *res;
            }
            return ver;
        }


        [[nodiscard]] Version latest() const {
            if (!m_store.empty())
            {
                auto first{m_store.begin()};
                if (first != m_store.end())
                {
                    return *first;
                }
            }
            Version v;
            return v;
        }
        std::set<Version, T> m_store;

    };


    inline bsoncxx::document::value to_bson(const Version& version) {
        bsoncxx::builder::basic::document doc;
        doc.append(bsoncxx::builder::basic::kvp("name", version.m_name));
        doc.append(bsoncxx::builder::basic::kvp("description", version.m_description));
        doc.append(bsoncxx::builder::basic::kvp("owner", version.m_owner));
        doc.append(bsoncxx::builder::basic::kvp("out", version.m_out.unexpandedString()));
        doc.append(bsoncxx::builder::basic::kvp("preview", version.m_out.unexpandedString()));
        doc.append(bsoncxx::builder::basic::kvp("date", bsoncxx::types::b_date{version.m_date}));
        return doc.extract();
    }


    inline Version to_version(const bsoncxx::document::value& value) {
        Version ver;
        ver.m_name = value["name"].get_string().value;
        ver.m_description = value["description"].get_string().value;
        ver.m_owner = value["owner"].get_string().value;
        ver.m_out = Path{value["out"].get_string().value};
        ver.m_preview = Path{value["preview"].get_string().value};
        ver.m_date = value["date"].get_date();
        return ver;
    }

    struct VersionTimeComparator {
        bool operator()(const Version& l, const Version& r) const {
            return l.m_date > r.m_date;
        }
    };
    struct VersionNameComparator {
        bool operator()(const Version& l, const Version& r) const {
            return l.m_name > r.m_name;
        }
    };
    // struct VersionNameComparator;
    // struct VersionContainer;
    // struct AssetContainer;
} // namespace depo::core