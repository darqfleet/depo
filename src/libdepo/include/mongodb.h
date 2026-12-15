#pragma once
#include "depo.h"
#include <mongocxx/client.hpp>
#include <mongocxx/uri.hpp>
#include <mutex>
#include "bsoncxx/builder/basic/array.hpp"
#include "bsoncxx/builder/basic/document.hpp"
#include "mongocxx/instance.hpp"
using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;


namespace depo::db {
    class MongoInstance {
    public:
        static MongoInstance* get();
        MongoInstance(const MongoInstance&) = delete;
        MongoInstance& operator=(const MongoInstance&) = delete;
    private:
        MongoInstance() = default;
        ~MongoInstance() = default;
        static void initMongoInstance();
        static MongoInstance* m_MongoInstance;
        static std::once_flag m_flag;
        static mongocxx::instance m_instance;
    };

    class Connection : public BaseLoggable {
    public:
        explicit Connection(
            std::string_view user="",
            std::string_view passwd="",
            std::string_view host="",
            std::string_view port="",
            std::string_view options="");


        void resolve(std::string& field, std::string_view var, std::string_view defValue) const;
        [[nodiscard]] mongocxx::database db(const std::string& db) const;

        ~Connection() override;

    private:
        [[nodiscard]] std::string collectURI (bool hidePasswd=false) const;
        std::string m_user;
        std::string m_passwd;
        std::string m_host;
        std::string m_port;
        std::string m_options;
        MongoInstance* m_instance;
        mongocxx::client m_client;
    };



    //
    // class Connection {
    //     public:
    //     Connection(std::string db, std::string user, std::string passwd);
    // private:
    //     MongoInstance* m_mongoInstance;
    //     mongocxx::uri m_uri;
    // };
    //


    // class DepoURI : public mongocxx::uri {
    // public:
    //     DepoURI(const std::string& value) : uri(value) {}
    //     std::string maskedPasswd() { return std::string(password().size(), '*'); }
    //
    // private:
    //     std::string parseURI(const std::string& value) {
    //
    //         std::ostringstream uriBuff;
    //         auto appendIfVar{[&uriBuff](std::string_view name, std::string_view def)
    //                          {
    //                              std::string_view var{depo::core::Env::get(name)};
    //                              uriBuff << (!var.empty() ? var : def);
    //                          }};
    //         uriBuff << "mongodb://";
    //         appendIfVar("DEPO_USER_NAME", "guest");
    //         uriBuff << ':';
    //         appendIfVar("DEPO_USER_PASSWD", "guest_passwd");
    //         uriBuff << '@';
    //         appendIfVar("DEPO_DB_SERVER", "localhost");
    //         uriBuff << ':';
    //         appendIfVar("DEPO_DB_PORT", "27017");
    //         uriBuff << "/store?authSource=admin";
    //         return uriBuff.str();
    //     }
    // };


    // void createUser(mongocxx::client& cli, const std::string& name) {
    //     bsoncxx::document::value command{
    //         make_document(kvp("createUser", name), kvp("pwd", "nopasswd"),
    //                       kvp("roles", make_array(make_document(kvp("role", "readWrite"), kvp("db", "depo")))))};
    //     auto res{cli["admin"].run_command(command.view())};
    //     std::cout << bsoncxx::to_json(res) << std::endl;
    // }
    //
    // void showUser(mongocxx::client& cli) {
    //     auto command = make_document(kvp("usersInfo", "Pako"),
    //                                  kvp("showPrivileges", true), // Optional: include user roles & privileges
    //                                  kvp("showCredentials", false) // Optional: exclude password hashes
    //     );
    //     auto user{cli["admin"].run_command(command.view())};
    //     std::cout << bsoncxx::to_json(user) << std::endl;
    // }
    // class MongoConnection {
    // public:
    //     MongoConnection(std::string_view name, std::string passwd, std::string_view url, int port)
    //     : m_mongoInstance{MongoInstance::get()}
    //     {
    //
    //     }
    // private:
    //     MongoInstance* m_mongoInstance;
    //     mongocxx::uri m_uri;
    //     mongocxx::client m_client;
    // };
} // namespace depo::db
