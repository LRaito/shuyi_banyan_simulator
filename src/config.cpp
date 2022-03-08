/**
 * @file config.cpp
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/2
 *
 */
#include "config.h"
#include "spdlog/spdlog.h"
#include "nlohmann/json.hpp"
#include <fstream>

using namespace nlohmann;

bool Config::load(const std::string& file_name)
{
    try
    {
        std::ifstream file_stream(file_name);
        if (!file_stream.is_open())
        {
            spdlog::error("load form {} failed: open file failed", file_name);
            return false;
        }

        json configure = json::parse(file_stream);

        json api_service = configure.at("apiService");
        m_config.api_service = {api_service.at("listen")};

        json acceptors = configure.at("acceptors");
        m_config.acceptors.clear();
        m_config.acceptors.reserve(acceptors.size());
        for (auto&& item : configure.at("acceptors"))
        {
            m_config.acceptors.push_back({item.at("type"), item.at("listen")});
        }

        json provider = configure.at("provider");
        m_config.provider.clear();
        for (auto&& item : provider.items())
        {
            json& value = item.value();
            ProviderConfig provider_config;
            provider_config.name = item.key();
            provider_config.type = value.at("type");
            for (auto&& data : value.at("data").items())
            {
                provider_config.data.emplace(data.key(), data.value());
            }
            m_config.provider.emplace(item.key(), std::move(provider_config));
        }
    }
    catch (std::exception& e)
    {
        spdlog::error("load from {} failed: exception {}", file_name, e.what());
        return false;
    }

    return true;
}

const Config::ApiServiceConfig& Config::get_api_service_config() const
{
    return m_config.api_service;
}

const std::vector<Config::AcceptorConfig>& Config::get_acceptors_config() const
{
    return m_config.acceptors;
}

const std::map<std::string, Config::ProviderConfig>& Config::get_provider_config() const
{
    return m_config.provider;
}
