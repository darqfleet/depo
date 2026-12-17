add_executable(depocore_tests
        all_tests.cpp
        path_tests.cpp
        trim_string_tests.cpp
        env_tests.cpp
        utils_tests.cpp
        string_resolver_tests.cpp
        logger_tests.cpp
        containers.cpp

)

find_package(mongocxx 4.0 REQUIRED)
find_package(bsoncxx 4.0 REQUIRED)
target_link_libraries(depocore_tests PUBLIC depocore_static mongo::mongocxx_shared mongo::bsoncxx_shared)
AddGTest(depocore_tests)