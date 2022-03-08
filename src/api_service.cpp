/**
 * @file api_service.cpp
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/2
 *
 */
#include "api_service.h"
#include "string_utils.h"
#include "spdlog/spdlog.h"

APIService::~APIService()
{
    deinit();
}

bool APIService::init(const Config::ApiServiceConfig& config, SimulatorInterface* simulator)
{
    deinit();

    m_simulator = simulator;
    m_server = std::make_unique<httplib::Server>();

    register_api();

    std::vector<std::string> seps;
    StringUtils::split(config.listen, seps, ":");
    if (seps.size() != 2)
    {
        spdlog::error("APIService::init failed: configure listen_on = {}", config.listen);
        return false;
    }
    start_listen_thread(seps[0], std::stoul(seps[1]));
    return true;
}

void APIService::deinit()
{
    if (m_server)
    {
        m_server->stop();
    }
    if (m_thread.joinable())
    {
        m_thread.join();
    }
    m_simulator = nullptr;
}

void APIService::register_api()
{
    m_server->Get("/acceptors", [this](auto&& req, auto&& res) {
        response_json(res, m_simulator->get_acceptors());
    });
    m_server->Get("/sessions", [this](auto&& req, auto&& res) {
        response_json(res, m_simulator->get_sessions());
    });
    m_server->Get(R"(/sessions/(\d+))", [this](auto&& req, auto&& res) {
        response_json(res, m_simulator->get_sessions(req.matches[1]));
    });
    m_server->Get(R"(/providers)", [this](auto&& req, auto&& res) {
        response_json(res, m_simulator->get_providers());
    });
    m_server->Get(R"(/providers/(\w+))", [this](auto&& req, auto&& res) {
        response_json(res, m_simulator->get_providers(req.matches[1]));
    });
    m_server->Get(R"(/providers/(\w+)/(\w+))", [this](auto&& req, auto&& res) {
        response_json(res, m_simulator->get_providers_key(req.matches[1], req.matches[2]));
    });
    m_server->Put(R"(/providers/(\w+))", [this](auto&& req, auto&& res) {
        nlohmann::json j = nlohmann::json::parse(req.body);
        std::vector<DataPair> datas;
        for (const auto& item : j.at("data").items())
        {
            datas.push_back({item.key(), item.value()});
        }
        response_json(res, m_simulator->put_providers(req.matches[1], datas));
    });
    m_server->Put(R"(/providers/(\w+)/(\w+))", [this](auto&& req, auto&& res) {
        nlohmann::json j = nlohmann::json::parse(req.body);
        DataPair data {req.matches[2], j.at("data")};
        response_json(res, m_simulator->put_providers_key(req.matches[1], data));
    });
    m_server->Delete(R"(/providers/(\w+)/(\w+))", [this](auto&& req, auto&& res) {
        response_json(res, m_simulator->delete_providers_key(req.matches[1], req.matches[2]));
    });
    m_server->Post(R"(/providers/(\w+))", [this](auto&& req, auto&& res) {
        nlohmann::json j = nlohmann::json::parse(req.body);
        std::vector<DataPair> datas;
        for (const auto& item : j.at("data").items())
        {
            datas.push_back({item.key(), item.value()});
        }
        response_json(res, m_simulator->post_providers(req.matches[1], j.at("type"), datas));
    });
    m_server->Post(R"(/providers/(\w+)/(\w+))", [this](auto&& req, auto&& res) {
        nlohmann::json j = nlohmann::json::parse(req.body);
        DataPair data {req.matches[2], j.at("data")};
        response_json(res, m_simulator->post_providers_key(req.matches[1], data));
    });
    m_server->Delete(R"(/providers/(\w+))", [this](auto&& req, auto&& res) {
        response_json(res, m_simulator->delete_providers(req.matches[1]));
    });
    m_server->Delete(R"(/sessions/(\w+))", [this](auto&& req, auto&& res) {
      response_json(res, m_simulator->delete_sessions(req.matches[1]));
    });
    m_server->Post(R"(/action/sessions/(\w+))", [this](auto&& req, auto&& res) {
        nlohmann::json j = nlohmann::json::parse(req.body);
        response_json(res, m_simulator->post_action_sessions(req.matches[1], j.at("action")));
    });
}

void APIService::start_listen_thread(std::string host_name, uint16_t port)
{
    m_thread = std::thread([this, host_name = std::move(host_name), port] {
        spdlog::info("APIService::init listen on {}:{}", host_name, port);
        m_server->listen(host_name.c_str(), port);
    });
}

void APIService::response_json(httplib::Response& res, const nlohmann::json& content)
{
    res.status = content.at("code");
    res.set_content(content.dump(), "application/json");
}
