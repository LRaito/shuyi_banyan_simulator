/**
 * @file api_service.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/2
 *
 */
#pragma once

#include <memory>
#include "config.h"
#include "httplib.h"
#include "simulator_interface.h"
#include <thread>
#include <boost/noncopyable.hpp>

class APIService : boost::noncopyable
{
public:
    ~APIService();
    bool init(const Config::ApiServiceConfig& config, SimulatorInterface* simulator);
    void deinit();

private:
    void register_api();
    void start_listen_thread(std::string host_name, uint16_t port);
    static void response_json(httplib::Response& res, const nlohmann::json& content);

private:
    SimulatorInterface* m_simulator = nullptr;
    std::unique_ptr<httplib::Server> m_server;
    std::thread m_thread;
};
