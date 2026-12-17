#include <iostream>
#include <version.h>
#include "env.h"
#include "path.h"
#include "mongodb.h"

using namespace depo::core;


int main(){
    Env::set("DEPO_USER_NAME", "db_user");
    Env::set("DEPO_USER_PASSWD", "db_passwd");
    Version v;
    v.m_name  ="v234";
    v.m_date = std::chrono::system_clock::now();
    v.m_description = "jakis asset";
    v.m_owner = depo::core::Env::get("USER");
    v.m_out = depo::core::Path{"$HOME/some/path/to/asset"};
    v.m_preview = depo::core::Path{"$HOME/some/path/to/preview"};
    depo::db::Connection conn;
    auto db{conn.db("depo")};
    auto col{db.collection("assets")};

    // col.insert_one(to_bson(v).view());
    auto res{col.find_one(make_document(kvp("name", "v234")))};

    Version fromDB{to_version(res.value())};

    std::cout << fromDB << std::endl;
    return 0;
}