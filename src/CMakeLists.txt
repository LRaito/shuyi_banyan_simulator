
add_executable(banyan_simulator
        main.cpp
        acceptor/acceptor.cpp
        acceptor/acceptor.h
        acceptor/acceptor_factory.cpp
        acceptor/acceptor_factory.h
        acceptor/tcp_acceptor.cpp
        acceptor/tcp_acceptor.h
        api_service.cpp
        api_service.h
        config.cpp
        config.h
        data_pair.h
        data_provider/data_provider.h
        data_provider/data_provider_factory.cpp
        data_provider/data_provider_factory.h
        data_provider/memory_data_provider.cpp
        data_provider/memory_data_provider.h
        data_provider/python_data_provider.cpp
        data_provider/python_data_provider.h
        session/session.cpp
        session/session.h
        session/tcp_session.cpp
        session/tcp_session.h
        simulator.cpp
        simulator.h
        simulator_interface.h
        simulator_protocol.cpp
        simulator_protocol.h
        utils.cpp
        utils.h)

find_package(PythonLibs 3 COMPONENTS Interpreter Development REQUIRED)

target_link_libraries(banyan_simulator PUBLIC
        daqbase-common
        httplib
        nlohmann-json
        spdlog
        pybind11::embed
        pybind11_json
        ${PYTHON_LIBRARIES}
        )

target_include_directories(banyan_simulator PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}
        ${PYTHON_INCLUDE_DIRS}
        )

target_compile_options(banyan_simulator PUBLIC
        -fvisibility=hidden
        )
