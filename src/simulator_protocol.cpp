/**
 * @file simulator_protocol.cpp
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/2
 *
 */
#include "simulator_protocol.h"
#include "nlohmann/json.hpp"
#include "spdlog/spdlog.h"
#include "utils.h"

SimulatorProtocol::SimulatorProtocol(SimulatorInterface* simulator, std::string session_id)
    : m_simulator(simulator)
    , m_session_id(std::move(session_id))
{
}

void SimulatorProtocol::read_data(const std::string& data)
{
    if (data.empty())
    {
        return;
    }

    m_read_buffer.append(data);

    std::string packet;
    while (decode(packet))
    {
        process_packet(packet);
    }
}

void SimulatorProtocol::write_data(const std::string& data)
{
    if (m_on_write_data)
    {
        m_on_write_data(data);
    }
}

bool SimulatorProtocol::decode(std::string& packet)
{
    size_t pos = m_read_buffer.find("\r\n");
    if (pos != std::string::npos)
    {
        packet = m_read_buffer.substr(0, pos);
        m_read_buffer = m_read_buffer.substr(pos + 2);
        return true;
    }
    return false;
}

void SimulatorProtocol::set_on_write_data(std::function<void(const std::string&)> callback)
{
    m_on_write_data = std::move(callback);
}

void SimulatorProtocol::process_packet(const std::string& packet)
{
    try
    {
        nlohmann::json j = nlohmann::json::parse(packet);
        spdlog::debug("SimulatorProtocol::process_packet packet: {}", j.dump());

        std::string cmd = j.at("cmd");
        if (cmd == "get_id")
        {
            send_packet(result_wrapper(200, {{"id", m_session_id}}));
        }
        else if (cmd == "put_id")
        {
            send_packet(m_simulator->post_rename_sessions(m_session_id, j.at("id")));
        }
        else if (cmd == "get_datas")
        {
            std::string provider = j.at("provider");
            send_packet(m_simulator->get_providers(provider));
        }
        else if (cmd == "get_data")
        {
            std::string provider = j.at("provider");
            std::string key = j.at("key");
            send_packet(m_simulator->get_providers_key(provider, key));
        }
        else if (cmd == "put_data")
        {
            std::string provider = j.at("provider");
            send_packet(m_simulator->post_providers_key(provider, DataPair{j.at("key"), j.at("data")}));
        }
        else if (cmd == "put_datas")
        {
            std::string provider = j.at("provider");
            std::vector<DataPair> pairs;
            for (const auto &item : j.at("datas").items())
            {
                pairs.push_back({item.key(), item.value()});
            }
            send_packet(m_simulator->post_providers(provider, "python", pairs));
        }
        else
        {
            send_packet(error_wrapper(404, "unknown cmd: " + cmd));
        }
    }
    catch (nlohmann::json::exception& e)
    {
        spdlog::warn("SimulatorProtocol::process_packet exception: {}", e.what());
        send_packet(error_wrapper(500, std::string("exception: ") + e.what()).dump());
    }
}

void SimulatorProtocol::send_packet(const nlohmann::json& packet)
{
    write_data(packet.dump());
    write_data("\r\n");
}

void SimulatorProtocol::set_session_id(std::string session_id)
{
    m_session_id = std::move(session_id);
}
