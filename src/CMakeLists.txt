
add_executable(banyan_simulator
        main.cpp
        acceptor.cpp
        acceptor.h
        acceptor_factory.cpp
        acceptor_factory.h
        api_service.cpp
        api_service.h
        config.cpp
        config.h
        data_pair.h
        data_provider.h
        data_provider_factory.cpp
        data_provider_factory.h
        memory_data_provider.cpp
        memory_data_provider.h
        session.cpp
        session.h
        simulator.cpp
        simulator.h
        simulator_interface.h
        tcp_acceptor.cpp
        tcp_acceptor.h
        tcp_session.cpp
        tcp_session.h
        utils.cpp
        utils.h
        simulator_protocol.cpp
        simulator_protocol.h
        )

target_link_libraries(banyan_simulator PUBLIC
        daqbase-common
        httplib
        nlohmann-json
        spdlog
        )
