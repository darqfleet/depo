#include <bsoncxx/json.hpp>
#include <mongocxx/client.hpp>
#include <mongocxx/uri.hpp>
#include "mongodb.h"
#include "depo.h"





int main() {
    depo::core::Env::set("DEPO_USER_NAME", "db_user");
    depo::core::Env::set("DEPO_USER_PASSWD", "db_passwd");
    // depo::core::Env::set("DEPO_SERVER_HOSTNAME", "123.1.21.54");
    // depo::core::Env::set("DEPO_SERVER_PORT", "12345");
    // MongoInstance* instance{MongoInstance::get()};

    depo::db::Connection conn;
    auto db{conn.db("depo")};
    auto res{db.collection("assets").find({})};

    for (auto& doc : res)
    {
        std::cout << bsoncxx::to_json(doc) << std::endl;
    }
    //
    // Connection conn2{};
    // auto db2{conn.db("depo")};
    // auto res2{db.collection("assets").find({})};
    //
    // for (auto& doc : res2)
    // {
    //     std::cout << bsoncxx::to_json(doc) << std::endl;
    // }
    // mongocxx::uri uri{"mongodb://db_user:db_passwd@localhost:27017"};
    // mongocxx::client client{uri};
    // auto col{client["depo"]["assets"]};
    //
    // auto res{col.find({})};
    //
    // for (auto& doc : res)
    // {
    //     std::cout << bsoncxx::to_json(doc) << std::endl;
    // }
    //
    // std::cout << "Hello Depo!" << std::endl;
}