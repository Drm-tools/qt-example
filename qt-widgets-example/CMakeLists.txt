cmake_minimum_required(VERSION 3.16)
project(main)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(litehtml CONFIG REQUIRED)

add_executable(main main.cpp qpaintercontainer.cpp)
target_link_libraries(main Qt6::Widgets)
target_link_libraries(main PRIVATE litehtml)
