#include <iomanip>
#include <iostream>
#include <mongocxx/client.hpp>

#include "bsoncxx/builder/basic/array.hpp"
#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/json.hpp"
#include "enums.h"
#include "env.h"
#include "mongocxx/exception/exception.hpp"
#include "mongodb.h"
#include "util.h"

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;


class DepoURI : public mongocxx::uri {
public:
    DepoURI(std::string value) : uri(value){}

    std::string maskedPasswd() {
        return std::string(password().size(), '*');
    }
};

std::string parseURI() {
    std::ostringstream uriBuff;
    auto appendIfVar{
        [&uriBuff](std::string_view name, std::string_view def)
        {
            std::string_view var{depo::core::Env::get(name)};
            uriBuff << (!var.empty() ? var : def);
        }
    };
    uriBuff << "mongodb://";
    appendIfVar("DEPO_USER_NAME", "guest");
    uriBuff<<':';
    appendIfVar("DEPO_USER_PASSWD", "guest_passwd");
    uriBuff << '@';
    appendIfVar("DEPO_DB_SERVER", "localhost");
    uriBuff << ':';
    appendIfVar("DEPO_DB_PORT", "27017");
    uriBuff << "/store?authSource=admin";
    return uriBuff.str();
}


int main(int argc, char **argv) {
    DepoURI uri{"mongodb://pako:pakush1111@localhost:27017/store?authSource=admin"};

    // try
    // {
    //     // mongocxx::uri ur{"mongodb://yaro:Houdini150!@localhost:27017/depo"};
    //     // mongocxx::uri ur{"mongodb://db_user:db_passwd@localhost:27017/admin"};
    //     mongocxx::uri ur{"mongodb://pako:pakush1111@localhost:27017/store?authSource=admin"};
    //     // mongocxx::uri ur{"mongodb://Nela:Nekushka1997@localhost:27017/admin"};
    //     mongocxx::client client{ur};
    //     auto a{client.database("depo")};
    //     auto col = a.collection("projects");
    //     col.drop();
    //     for (int i{0}; i< 10; ++i)
    //     {
    //         col.insert_one(make_document(
    //             kvp("name", std::format("name_{}", i)),
    //             kvp("description", "description for assset, "),
    //             kvp("inuse", 0),
    //             kvp("tags", make_array("pbr", "carpaint", "flakes", "karma", "mantra")),
    //             kvp("versions", make_array(make_document(kvp("latest", "key for latest version")), make_document("asd", "asd")))
    //             ));
    //     }
    //
    //     auto m{make_document(kvp("tags", "karma"), kvp("name", "name_5"))};
    //     auto res{col.find_one(m.view())};
    //     auto v{res->view()};
    //
    //
    //     if (res.has_value())
    //     {
    //         auto nest = v["_id"];
    //         // auto d{bsoncxx::to_json(res.value())};
    //         std::cout << nest.get_oid().value.to_string() << std::endl;
    //     }
    //
    //
    // // auto command{
    // //     make_document(
    // //     kvp("updateUser", "pako"),
    // //     // kvp("pwd", "pakush1111"),
    // //     kvp("roles", make_array(
    // //     make_document(kvp("role", "readWrite"), kvp("db", "depo"))
    // //     // make_document(kvp("role", "readWrite"), kvp("db", "store"))
    // //         ))
    // //         )
    // // };
    // //
    // // auto res{client["admin"].run_command(command.view())};
    // // std::cout << "User created: " << bsoncxx::to_json(res.view()) << "\n";
    //
    //
    // }catch (const mongocxx::exception& ex)
    // {
    //     std::cerr << "MongoDB error: " << ex.what() << "\n";
    // }
    //
    //
    //
    //

    return 0;
}
