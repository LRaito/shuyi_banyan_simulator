find_package(Libevent REQUIRED)

add_library(daqbase-common STATIC
    timer.cpp
    event_loop.cpp
    )

target_link_libraries(daqbase-common
    Libevent::Libevent
    )

target_include_directories(daqbase-common PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
)

target_compile_options(daqbase-common PRIVATE
    -Wall -Wextra
)