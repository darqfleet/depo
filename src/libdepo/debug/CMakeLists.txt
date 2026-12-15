add_executable(app debug.cpp)
target_link_libraries(app depocore mongo::bsoncxx_shared mongo::mongocxx_shared)