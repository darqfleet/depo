add_library(depocore_obj OBJECT
        depo.cpp
        path.cpp
        trim_string.cpp
        string_resolver.cpp
        env.cpp
        util.cpp
        timer.cpp
        mongodb.cpp
        version.cpp
        entity.cpp
        example_entity.cpp
        version_token.cpp
        tag_manager.cpp

)
target_include_directories(depocore_obj PUBLIC include)
#target_include_directories(depocore_obj INTERFACE
#        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/depo>"
#        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
#)

set_target_properties(depocore_obj PROPERTIES
        POSITION_INDEPENDENT_CODE 1)

target_sources(depocore_obj
        PUBLIC FILE_SET HEADERS
        BASE_DIRS include
        FILES include/depo.h

)
find_package(mongocxx 4.0 REQUIRED)
find_package(bsoncxx 4.0 REQUIRED)
target_link_libraries(depocore_obj PRIVATE
        mongo::bsoncxx_shared
        mongo::mongocxx_shared
)

add_library(depocore SHARED
        include/version.h
        include/entity.h
        include/container.h
        include/example_entity.h
        include/version_token.h
        include/tag_manager.h
)
target_link_libraries(depocore
        depocore_obj
        mongo::bsoncxx_shared
        mongo::mongocxx_shared
)

add_library(depocore_static STATIC)
target_link_libraries(depocore_static depocore_obj)

add_subdirectory(debug)



CoveragePrepare(depocore_obj)
CoveragePostCleanup(depocore_static)
ApplyClangFormat(depocore_static .)
ApplyCPPCheck(depocore_obj)