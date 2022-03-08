/**
 * @file simulator_interface.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/3
 *
 */
#pragma once

#include "nlohmann/json.hpp"
#include "data_pair.h"

class SimulatorInterface
{
public:
    virtual nlohmann::json get_acceptors() = 0;
    virtual nlohmann::json get_sessions() = 0;
    virtual nlohmann::json get_sessions(const std::string& id) = 0;

    virtual nlohmann::json get_providers() = 0;
    virtual nlohmann::json get_providers(const std::string& provider) = 0;
    virtual nlohmann::json get_providers_key(const std::string& provider, const std::string& key) = 0;

    virtual nlohmann::json put_providers(const std::string& provider, const std::vector<DataPair>& datas) = 0;
    virtual nlohmann::json put_providers_key(const std::string& provider, const DataPair& data) = 0;

    virtual nlohmann::json delete_providers(const std::string& provider) = 0;
    virtual nlohmann::json delete_providers_key(const std::string& provider, const std::string& key) = 0;
    virtual nlohmann::json delete_sessions(const std::string& id) = 0;

    virtual nlohmann::json post_providers(const std::string& provider, const std::string& type, const std::vector<DataPair>& datas) = 0;
    virtual nlohmann::json post_providers_key(const std::string& provider, const DataPair& data) = 0;

    virtual nlohmann::json post_rename_sessions(const std::string& id, const std::string& new_id) = 0;
    virtual nlohmann::json post_action_sessions(const std::string& id, const std::string& action) = 0;
};