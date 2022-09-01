cmake_minimum_required(VERSION 3.1)

project(banyan_simulator VERSION 1.1.1)

set(CMAKE_CXX_STANDARD 14)

set(CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/cmake;${CMAKE_MODULE_PATH})

add_subdirectory(3rdparty)
add_subdirectory(lib)
add_subdirectory(src)

# install
set(CMAKE_INSTALL_PREFIX /usr)
install(TARGETS banyan_simulator
        RUNTIME DESTINATION local/banyan/simulator
        COMPONENT app
        )

install(DIRECTORY conf
        DESTINATION local/banyan/simulator
        COMPONENT app
        )

install(DIRECTORY cli
        DESTINATION local/banyan/simulator
        COMPONENT app
        )

install(FILES systemd/banyan_simulator.service
        DESTINATION /lib/systemd/system
        COMPONENT app
        )

# deb package
include(InstallRequiredSystemLibraries)
set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_DEBIAN_PACKAGE_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
set(CPACK_DEBIAN_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_DEBIAN_FILE_NAME "${PROJECT_NAME}-${PROJECT_VERSION}.deb")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "shuyilink@gmail.com")
set(CPACK_GENERATOR "DEB")
set(CPACK_COMPONENTS_GROUPING ALL_COMPONENTS_IN_ONE)
set(CPACK_DEB_COMPONENT_INSTALL ON)
set(CPACK_COMPONENTS_ALL app)
include(CPack)
