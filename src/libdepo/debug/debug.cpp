#include <charconv>
#include <chrono>
#include <iostream>
#include "depo.h"
#include "mongodb.h"
#include "version.h"

using namespace depo::core;

int main() {
    depo::core::Env::set("DEPO_USER_NAME", "db_user");
    depo::core::Env::set("DEPO_USER_PASSWD", "db_passwd");
    depo::db::Connection conn;

    auto db{conn.db("depo")};
    auto coll{db.collection("assets")};

    Version v{12,
              "some description",
              Env::get("USER"),
              Path{"/some/path/to/asset" },
              Path{"/some/path/to/preview/"},
              std::chrono::system_clock::now()
    };
    Version v2{v};
    Version v3{v};
    Version v4{v};
    Version v5{v};
    v2.m_token.setVersion(102);
    v3.m_token.setVersion(123);
    v4.m_token.setVersion(23);
    v5.m_token.setVersion(32);
    VersionStore<VersionTokenComparator> store;
    store.push(v);
    store.push(v2);
    store.push(v3);
    store.push(v4);
    store.push(v5);
    // std::cout << store.toString() << std::endl;
    std::optional<Version> latest{store.latest()};
    if (latest.has_value())
    {
        std::cout << latest.value() << std::endl;
    }


    coll.drop();
    coll.insert_one(store.toBson());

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
