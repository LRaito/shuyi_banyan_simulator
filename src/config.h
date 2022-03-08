/**
 * @file config.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/2
 *
 */
#pragma once

#include <vector>
#include <string>
#include <map>
#include "nlohmann/json.hpp"

class Config
{
public:
    struct ApiServiceConfig
    {
        std::string listen;
    };

    struct AcceptorConfig
    {
        std::string type;
        std::string listen;
    };

    struct ProviderConfig
    {
        std::string name;
        std::string type;
        std::map<std::string, nlohmann::json> data;
    };

public:
    bool load(const std::string& file_name);

    const ApiServiceConfig& get_api_service_config() const;
    const std::vector<AcceptorConfig>& get_acceptors_config() const;
    const std::map<std::string, ProviderConfig>& get_provider_config() const;

private:
    struct {
        ApiServiceConfig api_service;
        std::vector<AcceptorConfig> acceptors;
        std::map<std::string, ProviderConfig> provider;
    } m_config;
};
