#pragma once
#include <string>
#include <enums.h>
#include <unordered_map>
#include <bsoncxx/builder/basic/document.hpp>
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
        [[nodiscard]] virtual bsoncxx::document::value filter() const = 0;
        [[nodiscard]] bsoncxx::oid oid() const {return m_id;}
        void setOID(const bsoncxx::oid& id){m_id = id;}

    private:
        std::vector<std::string> m_tags;
        std::unordered_map<std::string, std::string> m_fields;
        bsoncxx::oid m_id{};
    };


    class AST_USD : public AbstractEntity
    {

    public:
        AST_USD()
        {
            m_type = EntityType::USD;
        }

        ~AST_USD() = default;

        [[nodiscard]] bsoncxx::document::value toBson() const override
        {
            bsoncxx::builder::basic::document doc;
            doc.append(bsoncxx::builder::basic::kvp("_id", bsoncxx::types::b_oid(oid())));
            doc.append(bsoncxx::builder::basic::kvp("name", m_name));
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
        EntityType m_type;
        std::string m_name;
    };
}