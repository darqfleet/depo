#pragma once
#include <bsoncxx/builder/basic/document.hpp>
#include <chrono>
#include <string>
#include "path.h"
namespace depo::core {
    class Version {
    public:
        friend bsoncxx::document::value to_bson(const Version& version);

    private:
        std::string m_name;
        std::string m_description;
        std::string m_owner;
        Path m_out;
        Path m_preview;
        std::chrono::time_point<std::chrono::system_clock> m_date;
    };

    bsoncxx::document::value to_bson(const Version& version) {
        bsoncxx::builder::basic::document doc;
        doc.append(bsoncxx::builder::basic::kvp("name", version.m_name));
        doc.append(bsoncxx::builder::basic::kvp("description", version.m_description));
        doc.append(bsoncxx::builder::basic::kvp("owner", version.m_owner));
        doc.append(bsoncxx::builder::basic::kvp("out", version.m_out.unexpandedString()));
        doc.append(bsoncxx::builder::basic::kvp("preview", version.m_out.unexpandedString()));
        doc.append(bsoncxx::builder::basic::kvp("date", bsoncxx::types::b_date{version.m_date}));
    }
    struct VersionTimeComparator;
    struct VersionNameComparator;
    struct VersionContainer;
    struct AssetContainer;
} // namespace depo::core
