cmake_minimum_required(VERSION 4.4)
project(dungeon_crawler)

set(CMAKE_CXX_STANDARD 14)

add_executable(dungeon_crawler
        main.cpp)
target_compile_options(dungeon_crawler PRIVATE -Wall -Wextra)