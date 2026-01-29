cmake_minimum_required(VERSION 3.25)
project(graph_app)
add_subdirectory(graph)

if(WIN32)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
endif()
add_subdirectory(googletest/)

add_executable(app source/test.cpp)
target_link_libraries(app PRIVATE graph)
target_link_libraries(app PUBLIC GTest::gtest_main)