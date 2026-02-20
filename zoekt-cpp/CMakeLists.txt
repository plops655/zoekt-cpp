cmake_minimum_required(VERSION 4.1)
project(zoekt_cpp)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Folly CONFIG REQUIRED)

include_directories(include)

add_executable(zoekt_cpp
        main.cpp
        include/api.cpp
        include/api.h
        zoekt-cpp/zoekt_index.cpp
        include/api.h
        include/options.h
)

target_link_libraries(zoekt_cpp PRIVATE Folly::folly)