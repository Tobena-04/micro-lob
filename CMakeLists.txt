cmake_minimum_required(VERSION 3.16)
project(MicroLOB CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-O3 -Wall -Wextra -pthread)
elseif(MSVC)
    add_compile_options(/02 /W4)
endif()

add_executable(micro_lob
    src/main.cpp
    src/OrderBook.cpp
    src/Simulator.cpp
)

target_include_directories(micro_lob PRIVATE include)

find_package(Threads REQUIRED)
target_link_libraries(micro_lob PRIVATE Threads::Threads)