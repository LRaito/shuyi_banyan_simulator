cmake_minimum_required(VERSION 3.4.3)
project(pybind11_json)

set(PYBIND11_JSON_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_library(${PROJECT_NAME} INTERFACE)
target_include_directories(${PROJECT_NAME}
        INTERFACE
        ${PYBIND11_JSON_INCLUDE_DIR}
        )

target_link_libraries(${PROJECT_NAME}
        INTERFACE
        nlohmann-json
        pybind11::headers
        )