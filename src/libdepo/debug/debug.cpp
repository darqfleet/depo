// #include <chrono>
// #include <iostream>
// #include <bits/this_thread_sleep.h>

// #include "depo.h"
#include "mongodb.h"
#include "version.h"
#include <initializer_list>
#include <ranges>
#include "entity.h"
#include <bsoncxx/json.hpp>
using namespace depo::core;

// class Repository
// {
// public:
//     Repository(std::string_view repo = "depo"):m_repo{repo}
//     {
//         if (const std::string res{Env::get("DEPO_REPOSITORY_NAME")}; !repo.empty())
//         {
//             m_repo = res;
//         }
//     }
//
// private:
//     std::string m_repo;
//     std::string m_collection;
// };
//
// class Manager
// {
// public:
//     void create(const AbstractEntity* entity) const
//     {
//         auto db{conn.db("depo")};
//         auto coll{db.collection(entityToStr(entity->type()))};
//         coll.insert_one(entity->toBson());
//     }
//     void update(const AbstractEntity* entity)
//     {
//         auto db{conn.db("depo")};
//         auto coll{db.collection(entityToStr(entity->type()))};
//         coll.replace_one(make_document(kvp("_id", entity->id())), entity->toBson());
//
//     }
//     depo::db::Connection conn;
// };

int main()
{
    depo::core::Env::set("DEPO_USER_NAME", "db_user");
    depo::core::Env::set("DEPO_USER_PASSWD", "db_passwd");
    depo::db::Connection conn;

    auto db{conn.db("depo")};
    auto col{db.collection("assets")};
    auto res{col.find({})};

    for (const auto& i: res)
    {
        bsoncxx::oid s{i.find("_id")->get_oid().value};
        std::cout << s.to_string() << std::endl;
        std::cout << bsoncxx::to_json(i)  << std::endl;
    }
    AST_USD usd;




    // std::vector<std::string> tags{"sky", "blue", "texture"};
    // auto pred{
    //     [](const std::string& val, const std::string& cpm){return val==cpm;}
    // };
    // auto res{std::ranges::find_if(tags, [](const auto& x){return x=="fky";})};
    // if (res != tags.cend())
    // {
    //     std::cout << *res << std::endl;
    // }

    // depo::db::Connection connection;
    // connection.db("depo").collection("usd").drop();
    //
    // Asset testAsset;
    // testAsset.m_type = EntityType::USD;
    // testAsset.m_name = "Pierwszy Asset";
    //
    // Manager m;
    // m.create(&testAsset);
    // using namespace std::chrono_literals;
    // std::this_thread::sleep_for(5s);
    // testAsset.m_name = "drugi asset upfated";
    // m.update(&testAsset);

    // depo::db::Connection conn;
    //
    // auto db{conn.db("depo")};
    // auto coll{db.collection("assets")};
    // coll.drop();
    //
    //
    // bsoncxx::oid id{};
    // std::cout << id.to_string() << std::endl;
    //
    // auto doc{make_document(kvp("_id", bsoncxx::types::b_oid(id)))};
    // coll.insert_one(doc.view());

    // Version v{12,
    //           "some description",
    //           Env::get("USER"),
    //           Path{"/some/path/to/asset" },
    //           Path{"/some/path/to/preview/"},
    //           std::chrono::system_clock::now()
    // };
    // Version v2{v};
    // Version v3{v};
    // Version v4{v};
    // Version v5{v};
    // v2.m_token.setVersion(102);
    // v3.m_token.setVersion(123);
    // v4.m_token.setVersion(23);
    // v5.m_token.setVersion(32);
    // VersionStore<VersionTokenComparator> store;
    // store.push(v);
    // store.push(v2);
    // store.push(v3);
    // store.push(v4);
    // store.push(v5);
    // // std::cout << store.toString() << std::endl;
    // std::optional<Version> latest{store.latest()};
    // if (latest.has_value())
    // {
    //     std::cout << latest.value() << std::endl;
    // }
    //
    //
    // coll.drop();
    // coll.insert_one(store.toBson());

    // std::string_view text{"a2123"};
    // int res;
    // auto [ptr, err] = std::from_chars(text.data(), text.data() + text.size(), res);
    // if (err == std::errc{})
    // {
    //     std::cout << res << std::endl;
    // }
    // if (err == std::errc::invalid_argument)
    // {
    //     std::cout << "invalid argument: " << ptr << std::endl;
    // }
    //
    // // std::cout << "Hello Depo" << std::endl;
}
