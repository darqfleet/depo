#include "example_entity.h"
#include <version.h>
#include "env.h"
#include "path.h"
using namespace depo::core;
using namespace std::chrono_literals;
depo::core::Entity depo::example::mkAsset(std::string_view name)
{

    Entity entity;
    TagManager tags{"texture", "seamless", "wood", "old"};
    entity.addTags(tags);
    entity.m_name = name;
    entity.versionStore().push(Version{
        1,
        "fist version",
        Env::get("USER"),
        Path{"/repo/dfg67j9k-name/out.usd"},
        Path{"/repo/dfg67j9k-name/out_preview"},
        std::chrono::system_clock::now()
    });
    entity.versionStore().push(Version{
        2,
        "second version",
        Env::get("USER"),
        Path{"/repo/dfg67jasdk-name/out.usd"},
        Path{"/repo/dfg67jasdk-name/out_preview"},
        std::chrono::system_clock::now()
    });
    entity.versionStore().push(Version{
        3,
        "third version",
        Env::get("USER"),
        Path{"/repo/sdaf34sdfs-name/out.usd"},
        Path{"/sdaf34sdfs-name/out_preview"},
        std::chrono::system_clock::now()
    });
    return entity;
}
