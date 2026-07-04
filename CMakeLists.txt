cmake_minimum_required(VERSION 3.20)

project(Checkers)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

include_directories(include)

file(GLOB SRC_FILES CONFIGURE_DEPENDS
    src/*.cpp
)

add_executable(Checkers ${SRC_FILES})

target_link_libraries(Checkers PRIVATE raylib)

if(UNIX)
    target_link_libraries(Checkers PRIVATE m pthread dl rt X11)
endif()