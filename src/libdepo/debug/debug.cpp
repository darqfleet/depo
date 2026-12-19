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

    Version v{VersionCounter{12},
              "some description",
              Env::get("USER"),
              Path{"/some/path/to/asset"},
              Path{"/some/path/to/preview"},
              std::chrono::system_clock::now()};


    coll.insert_one(toBson(v));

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
