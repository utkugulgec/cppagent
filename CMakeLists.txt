cmake_minimum_required(VERSION 4.0)
project(agent)

set(CMAKE_CXX_STANDARD 17)

add_executable(agent main.cpp
        metrics.h
        metrics.cpp
        json.hpp
        httplib.h)
target_link_libraries(agent PRIVATE pthread)
find_package(CURL REQUIRED)
target_link_libraries(agent PRIVATE CURL::libcurl)