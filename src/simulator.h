/**
 * @file simulator.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/3
 *
 */
#pragma once

#include "event_loop.h"
#include "api_service.h"
#include "data_provider.h"
#include "acceptor.h"
#include <boost/noncopyable.hpp>
#include <mutex>

class Simulator : boost::noncopyable, public SimulatorInterface
{
public:
    Simulator();
    ~Simulator();

    /**
     * 加载配置文件
     * @param config_file_path
     * @return bool 配置加载结果
     */
    bool load(std::string config_file_path);

    /**
     * 重新加载配置文件
     */
    void reload();

    /**
     * 释放配置
     */
    void unload();

    /**
     * 启动事件循环
     */
    int exec();

public:
    nlohmann::json get_acceptors() override;
    nlohmann::json get_sessions() override;
    nlohmann::json get_sessions(const std::string& id) override;
    nlohmann::json get_providers() override;
    nlohmann::json get_providers(const std::string& provider) override;
    nlohmann::json get_providers_key(const std::string& provider, const std::string& key) override;
    nlohmann::json put_providers(const std::string& provider, const std::vector<DataPair>& datas) override;
    nlohmann::json put_providers_key(const std::string& provider, const DataPair& data) override;
    nlohmann::json delete_providers_key(const std::string& provider, const std::string& key) override;
    nlohmann::json post_providers(const std::string& provider, const std::string& type,
                                  const std::vector<DataPair>& datas) override;
    nlohmann::json delete_providers(const std::string& provider) override;
    nlohmann::json delete_sessions(const std::string& id) override;
    nlohmann::json post_rename_sessions(const std::string& id, const std::string& new_id) override;
    nlohmann::json post_action_sessions(const std::string& id, const std::string& action) override;
    nlohmann::json post_providers_key(const std::string& provider, const DataPair& data) override;

private:
    std::mutex m_mutex;
    std::string m_config_file_path;
    EventLoop m_loop;                                                //主线程loop
    APIService m_api_service;                                        // api服务，子线程中
    std::vector<std::unique_ptr<Acceptor>> m_acceptors;              //请求监听
    std::map<std::string, std::unique_ptr<DataProvider>> m_provider; //数据提供者
};
