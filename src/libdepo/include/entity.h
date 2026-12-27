#pragma once
#include <string>
#include <enums.h>
#include <bsoncxx/builder/basic/document.hpp>
// #include <bsoncxx/builder/basic/kvp.hpp>
namespace depo::core
{


    std::string entityToStr(const EntityType type)
    {
        switch (type)
        {
        case EntityType::USD:
            return "usd";
        case EntityType::TEXTURE:
            return "texture";
        default:
            return "tmp";
        }
    }
    class AbstractEntity
    {
    public:
        AbstractEntity() = default;
        virtual ~AbstractEntity() = default;
        [[nodiscard]] virtual EntityType type() const = 0;
        [[nodiscard]] virtual bsoncxx::document::value toBson() const = 0;
        [[nodiscard]] bsoncxx::oid id() const {return m_id;}
        void setID(const bsoncxx::oid& id){m_id = id;}
    private:
        bsoncxx::oid m_id{};
    };


    class Asset final : public AbstractEntity
    {

    public:
        Asset()
        {
            m_type = EntityType::USD;
        }

        virtual ~Asset() = default;

        [[nodiscard]] bsoncxx::document::value toBson() const override
        {
            bsoncxx::builder::basic::document doc;
            doc.append(bsoncxx::builder::basic::kvp("_id", bsoncxx::types::b_oid(id())));
            doc.append(bsoncxx::builder::basic::kvp("name", m_name));
            return doc.extract();

        }
        [[nodiscard]] EntityType type() const override
        {
            return m_type;
        }

        EntityType m_type;
        std::string m_name;
    };
}