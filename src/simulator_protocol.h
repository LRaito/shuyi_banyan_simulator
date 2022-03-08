/**
 * @file simulator_protocol.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief 
 * @version 0.1
 * @date 2022/3/2
 *
 */
#pragma once

#include <functional>
#include <string>
#include "simulator_interface.h"

class SimulatorProtocol {
public:
    SimulatorProtocol(SimulatorInterface* simulator, std::string session_id);
    void read_data(const std::string& data);
    void write_data(const std::string& data);

    void set_on_write_data(std::function<void(const std::string&)> callback);
    void set_session_id(std::string session_id);

private:
    bool decode(std::string& packet);

    void process_packet(const std::string& packet);
    void send_packet(const nlohmann::json& packet);

private:
    SimulatorInterface* m_simulator;
    std::string m_session_id;
    std::string m_read_buffer;
    std::function<void(const std::string& data)> m_on_write_data;
};


