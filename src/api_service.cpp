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
#include "utils.h"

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

    for (int i = 0; i < 30; ++i)
    {
        if (m_server->is_running())
        {
            return true;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    return false;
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
    m_server->set_logger([](auto&& req, auto&& res) {
        spdlog::info("APIService logger {}: {} -> {}", req.method, req.path, res.status);
    });

    m_server->Get("/acceptors", [this](auto&& req, auto&& res) {
        response_json(res, m_simulator->get_acceptors());
    });
    m_server->Get("/sessions", [this](auto&& req, auto&& res) {
        response_json(res, m_simulator->get_sessions());
    });
    m_server->Get("/sessions/(.+)", [this](auto&& req, auto&& res) {
        response_json(res, m_simulator->get_sessions(req.matches[1]));
    });
    m_server->Get("/providers", [this](auto&& req, auto&& res) {
        response_json(res, m_simulator->get_providers());
    });
    m_server->Get("/providers/(.+)", [this](auto&& req, auto&& res) {
        std::vector<std::string> out;
        StringUtils::split(req.matches[1], out, "/");
        if(out.size() == 1)
        {
            response_json(res, m_simulator->get_providers(out[0]));
        }
        else
        {
            response_json(res, m_simulator->get_providers_key(out[0], out[1]));
        }
    });

    m_server->Put("/providers/(.+)", [this](auto&& req, auto&& res) {
        std::vector<std::string> out;
        StringUtils::split(req.matches[1], out, "/");
        nlohmann::json j = nlohmann::json::parse(req.body);
        if (out.size() == 1)
        {
            std::vector<DataPair> datas;
            for (const auto& item : j.at("data").items())
            {
                datas.push_back({item.key(), item.value()});
            }
            response_json(res, m_simulator->put_providers(out[0], datas));
        }
        else
        {
            DataPair data {out[1], j.at("data")};
            response_json(res, m_simulator->put_providers_key(out[0], data));
        }
    });

    m_server->Post("/providers/(.+)", [this](auto&& req, auto&& res) {
      std::vector<std::string> out;
      StringUtils::split(req.matches[1], out, "/");
        nlohmann::json j = nlohmann::json::parse(req.body);
        if (out.size() == 1)
        {
            std::vector<DataPair> datas;
            for (const auto& item : j.at("data").items())
            {
                datas.push_back({item.key(), item.value()});
            }
            std::string type;
            if (j.contains("type"))
            {
                j.at("type").get_to(type);
            }
            response_json(res, m_simulator->post_providers(out[0], type, datas));
        }
        else
        {
            DataPair data {out[1], j.at("data")};
            response_json(res, m_simulator->post_providers_key(out[0], data));
        }
    });
    m_server->Post("/action/sessions/(.+)", [this](auto&& req, auto&& res) {
        nlohmann::json j = nlohmann::json::parse(req.body);
        response_json(res, m_simulator->post_action_sessions(req.matches[1], j.at("action")));
    });

    m_server->Delete("/providers/(.+)", [this](auto&& req, auto&& res) {
      std::vector<std::string> out;
      StringUtils::split(req.matches[1], out, "/");
      if (out.size() == 1)
      {
          response_json(res, m_simulator->delete_providers(out[0]));
      }
      else
      {
          response_json(res, m_simulator->delete_providers_key(out[0], out[1]));
      }
    });
    m_server->Delete("/sessions/(.+)", [this](auto&& req, auto&& res) {
      response_json(res, m_simulator->delete_sessions(req.matches[1]));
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
