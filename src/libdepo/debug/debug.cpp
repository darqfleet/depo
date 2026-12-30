#include <chrono>
// // #include <iostream>
// // #include <bits/this_thread_sleep.h>
//
#include "depo.h"
// #include <bits/this_thread_sleep.h>
//
#include "mongodb.h"
#include "example_entity.h"
#include <bsoncxx/json.hpp>
using namespace depo::core;

#include <algorithm>
#include <iostream>
#include <ranges>



int main()
{
    using namespace std::chrono;
    using namespace std::chrono_literals;
    std::chrono::system_clock::time_point asd{std::chrono::sys_days{2026y / December / 30d}  + 14h + 12min + 12s};
    depo::core::Env::set("DEPO_USER_NAME", "db_user");
    depo::core::Env::set("DEPO_USER_PASSWD", "db_passwd");
    depo::db::Connection conn;

    auto db{conn.db("depo")};
    auto col{db.collection("assets")};

    std::optional<bsoncxx::document::value> target{col.find_one(make_document(kvp("name", "Test asset 1")))};
    Entity toTest;
    if (target.has_value())
    {
        //point to serialization//
        bsoncxx::document::view doc{target->view()};
        toTest.m_name = doc["name"].get_string().value;
        toTest.setOID(doc["_id"].get_oid().value);
        auto elem{doc["versions"]};
        //
        // if (!elem || elem.type() != bsoncxx::type::k_array)
        // {
        //     std::cout << "this not array" << std::endl;
        // }


        bsoncxx::array::view arr{elem.get_array().value};
        VersionStore<VersionTokenComparator> store;
        if (elem.type() == bsoncxx::type::k_array)
        {
            std::cout << "this is array" << std::endl;
            for (bsoncxx::array::element item : arr)
            {
                Version ver;
                ver.m_token = item["token"].get_int32().value;
                ver.m_owner = item["owner"].get_string().value;
                ver.m_description = item["description"].get_string().value;
                ver.m_out = Path{item["out"].get_string().value};
                ver.m_preview = Path{item["preview"].get_string().value};
                ver.m_date = item["date"].get_date();
                toTest.versionStore().push(ver);
            }
        }
    }
    auto latest{toTest.versionStore().latest()};
    VersionToken vt{latest.value().m_token};
    vt.next();
    toTest.versionStore().push(Version{
        vt,
        "dodana poprawka kliemta " + vt.str(),
        Env::get("USER"),
        Path{"/valid/path/out.usd"},
        Path{"/path/to/preview"},
        std::chrono::system_clock::now()

    });

    std::cout << toTest.versionStore().toString() <<std::endl;

    col.replace_one(toTest.filter(), toTest.toBson());
}
