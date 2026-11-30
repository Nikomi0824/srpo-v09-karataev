cmake_minimum_required(VERSION 3.16)
project(gui_app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

add_executable(app_gui main.cpp)
target_link_libraries(app_gui PRIVATE Qt6::Widgets)
target_include_directories(app_gui PRIVATE ../../include)
target_sources(app_gui PRIVATE ../../src/logger.cpp)