#pragma once
#include <mutex>
#include "mongocxx/instance.hpp"


namespace depo::db {
    class MongoInstance {
    public:
        static MongoInstance* get() {
            std::call_once(m_flag, initMongoInstance);
            return m_MongoInstance;
        };
        MongoInstance(const MongoInstance&) = delete;
        MongoInstance& operator=(const MongoInstance&)=delete;
    private:
        MongoInstance() = default;
        ~MongoInstance() = default;

        static void initMongoInstance() {
            m_MongoInstance = new MongoInstance();
        }
        static MongoInstance* m_MongoInstance;
        static std::once_flag m_flag;
        static mongocxx::instance m_instance;
    };

    MongoInstance* MongoInstance::m_MongoInstance=nullptr;
    std::once_flag MongoInstance::m_flag;
    mongocxx::instance MongoInstance::m_instance;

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
}
