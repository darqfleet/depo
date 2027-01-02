#pragma once
#include <string>
#include <enums.h>
#include <unordered_map>
#include <bsoncxx/builder/basic/document.hpp>

#include "tag_manager.h"
#include "version.h"
namespace depo::core
{

    class AbstractEntity
    {
    public:
        AbstractEntity() = default;
        virtual ~AbstractEntity() = default;
        [[nodiscard]] virtual EntityType type() const = 0;
        [[nodiscard]] virtual bsoncxx::document::value toBson() const = 0;
        [[nodiscard]] virtual bsoncxx::document::value filter() const = 0;
        [[nodiscard]] bsoncxx::oid oid() const {return m_id;}
        void setOID(const bsoncxx::oid& id){m_id = id;}

    private:
        std::vector<std::string> m_tags;
        std::unordered_map<std::string, std::string> m_fields;
        bsoncxx::oid m_id{};
    };


    class Entity : public AbstractEntity, public TagManager
    {

    public:
        Entity()
        {
            m_type = EntityType::USD;
        }

        ~Entity() override = default;

        [[nodiscard]] bsoncxx::document::value toBson() const override
        {
            bsoncxx::builder::basic::document doc;
            bsoncxx::builder::basic::array tags;
            for (const std::string& tag: tagsData())
            {
                tags.append(tag);
            }
            doc.append(bsoncxx::builder::basic::kvp("_id", bsoncxx::types::b_oid(oid())));
            doc.append(bsoncxx::builder::basic::kvp("name", m_name));
            doc.append(bsoncxx::builder::basic::kvp("tags", tags));
            doc.append(bsoncxx::builder::concatenate(m_store.toBson()));
            return doc.extract();

        }

        [[nodiscard]] bsoncxx::document::value filter() const override
        {
            bsoncxx::builder::basic::document doc;
            doc.append(bsoncxx::builder::basic::kvp("_id", bsoncxx::types::b_oid(oid())));
            return doc.extract();
        }

        [[nodiscard]] EntityType type() const override
        {
            return m_type;
        }

        VersionStore<VersionTokenComparator>& versionStore(){return m_store;}

        EntityType m_type;
        std::string m_name;
        VersionStore<VersionTokenComparator> m_store;
    };
}