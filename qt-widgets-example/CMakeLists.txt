cmake_minimum_required(VERSION 3.16)
project(Qt6WidgetsHelloWorld)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(litehtml CONFIG REQUIRED)

add_executable(Qt6WidgetsHelloWorld main.cpp)
target_link_libraries(Qt6WidgetsHelloWorld Qt6::Widgets)
