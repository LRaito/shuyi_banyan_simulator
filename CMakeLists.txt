cmake_minimum_required(VERSION 3.1)

project(banyan_simulator)

set(CMAKE_CXX_STANDARD 14)

set(CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/cmake;${CMAKE_MODULE_PATH})

add_subdirectory(3rdparty)
add_subdirectory(lib)
add_subdirectory(src)
