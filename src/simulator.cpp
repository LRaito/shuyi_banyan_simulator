/**
 * @file simulator.cpp
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/3
 *
 */
#include "simulator.h"
#include "simulator_protocol.h"
#include "spdlog/spdlog.h"
#include "acceptor/acceptor_factory.h"
#include "data_provider/data_provider_factory.h"
#include "utils.h"

using nlohmann::json;

Simulator::Simulator()
{
}
Simulator::~Simulator()
{
}

bool Simulator::load(std::string config_file_path)
{
    unload();

    m_config_file_path = std::move(config_file_path);
    Config config;
    if (!config.load(m_config_file_path))
    {
        spdlog::warn("Simulator::load load config file failed");
        return false;
    }

    if (!m_api_service.init(config.get_api_service_config(), this))
    {
        spdlog::warn("Simulator::load init api service failed");
        return false;
    }

    AcceptorFactory acceptor_factory;
    m_acceptors.reserve(config.get_acceptors_config().size());
    for (auto&& acceptor_config : config.get_acceptors_config())
    {
        auto ptr = acceptor_factory.create(m_loop.base(), acceptor_config);
        if (!ptr)
        {
            spdlog::warn("Simulator::load create acceptor '{}' failed", acceptor_config.type);
            return false;
        }
        ptr->set_on_session_added([this](Session* session) {
            auto protocol = std::make_shared<SimulatorProtocol>(this, session->get_id());
            protocol->set_on_write_data([session](const std::string& data) {
                session->write(data.data(), data.size());
            });
            session->set_on_read_ready([=] {
                std::string buffer;
                buffer.resize(session->bytes_avariable());
                session->read(&buffer[0], buffer.size());
                protocol->read_data(buffer);
            });
            session->set_on_id_changed([=] {
                protocol->set_session_id(session->get_id());
            });
        });
        m_acceptors.push_back(std::move(ptr));
    }

    DataProviderFactory provider_factory;
    for (auto&& provider_config : config.get_provider_config())
    {
        auto ptr = provider_factory.create(provider_config.second);
        if (!ptr)
        {
            spdlog::warn("Simulator::load create provider '{}' failed", provider_config.first);
            return false;
        }
        m_provider.emplace(provider_config.first, std::move(ptr));
    }
    return true;
}

void Simulator::reload()
{
    if (m_config_file_path.empty())
    {
        spdlog::error("Simulator::reload not loaded before");
    }

    load(m_config_file_path);
}

void Simulator::unload()
{
    m_provider.clear();
    m_acceptors.clear();
    m_api_service.deinit();
}

int Simulator::exec()
{
    spdlog::info("Simulator::exec loop start");

    //优雅地退出循环
    auto exit = [](evutil_socket_t, short, void* ctx) {
        auto base = (event_base*)ctx;
        event_base_loopbreak(base);
    };

    event ev_term {};
    event ev_int {};
    evsignal_assign(&ev_term, m_loop.base(), SIGTERM, exit, m_loop.base());
    evsignal_assign(&ev_int, m_loop.base(), SIGINT, exit, m_loop.base());
    evsignal_add(&ev_term, NULL);
    evsignal_add(&ev_int, NULL);

    m_loop.loop();

    evsignal_del(&ev_int);
    evsignal_del(&ev_term);
    spdlog::info("Simulator::exec loop exit");
    return 0;
}

json Simulator::get_acceptors()
{
    std::lock_guard<std::mutex> guard(m_mutex);
    json out = json::array();
    for (const auto& item : m_acceptors)
    {
        out.emplace_back(item->to_json());
    }
    return result_wrapper(200, out);
}
json Simulator::get_sessions()
{
    json acceptors = get_acceptors().at("body");
    json out = json::array();
    for (const auto& acceptor : acceptors)
    {
        for (const auto& session : acceptor.at("sessions"))
        {
            out.emplace_back(session);
        }
    }
    return result_wrapper(200, out);
}
json Simulator::get_sessions(const std::string& id)
{
    std::lock_guard<std::mutex> guard(m_mutex);
    for (const auto& item : m_acceptors)
    {
        auto session = item->get_session(id);
        if (session)
        {
            return result_wrapper(200, session->to_json());
        }
    }
    return error_wrapper(404, "session not found");
}
json Simulator::get_providers()
{
    std::lock_guard<std::mutex> guard(m_mutex);
    json out;
    for (const auto& item : m_provider)
    {
        out.emplace(item.first, item.second->to_json());
    }
    return result_wrapper(200, out);
}
json Simulator::get_providers(const std::string& provider)
{
    std::lock_guard<std::mutex> guard(m_mutex);
    auto it = m_provider.find(provider);
    if (it == m_provider.end())
    {
        return error_wrapper(404, "provider not found");
    }

    return result_wrapper(200, it->second->to_json());
}
json Simulator::get_providers_key(const std::string& provider, const std::string& key)
{
    std::lock_guard<std::mutex> guard(m_mutex);
    auto it = m_provider.find(provider);
    if (it == m_provider.end())
    {
        return error_wrapper(404, "provider not found");
    }
    std::vector<DataPair> pairs {{key, nullptr}};
    if (!it->second->read(pairs))
    {
        return error_wrapper(500, "read failed");
    }
    json out = {{"data", pairs.at(0).value}};
    return result_wrapper(200, out);
}
json Simulator::put_providers(const std::string& provider, const std::vector<DataPair>& datas)
{
    std::lock_guard<std::mutex> guard(m_mutex);
    auto it = m_provider.find(provider);
    if (it == m_provider.end())
    {
        return error_wrapper(404, "provider not found");
    }
    if (!it->second->update(datas))
    {
        return error_wrapper(500, "update failed");
    }

    return result_wrapper(200, it->second->to_json());
}
json Simulator::put_providers_key(const std::string& provider, const DataPair& data)
{
    std::lock_guard<std::mutex> guard(m_mutex);
    auto it = m_provider.find(provider);
    if (it == m_provider.end())
    {
        return error_wrapper(404, "provider not found");
    }
    std::vector<DataPair> pairs {data};
    if (!it->second->update(pairs))
    {
        return error_wrapper(500, "update failed");
    }

    json out = {{"data", pairs.at(0).value}};
    return result_wrapper(200, out);
}
json Simulator::delete_providers_key(const std::string& provider, const std::string& key)
{
    std::lock_guard<std::mutex> guard(m_mutex);
    auto it = m_provider.find(provider);
    if (it == m_provider.end())
    {
        return error_wrapper(404, "provider not found");
    }
    if (!it->second->remove({key}))
    {
        return error_wrapper(500, "delete failed");
    }

    return result_wrapper(200, nullptr);
}
json Simulator::post_providers(const std::string& provider, const std::string& type, const std::vector<DataPair>& datas)
{
    std::lock_guard<std::mutex> guard(m_mutex);
    auto it = m_provider.find(provider);
    if (it != m_provider.end())
    {
        if (!it->second->create(datas))
        {
            return error_wrapper(500, "create failed");
        }
        json out = it->second->to_json();
        return result_wrapper(200, out);
    }
    Config::ProviderConfig config;
    config.name = provider;
    config.type = type;
    for (const auto& item : datas)
    {
        config.data.emplace(item.key, item.value);
    }
    auto ptr = DataProviderFactory().create(config);
    if (!ptr)
    {
        return error_wrapper(500, "create provider failed");
    }
    json out = ptr->to_json();
    m_provider.emplace(provider, std::move(ptr));
    return result_wrapper(200, out);
}
json Simulator::delete_providers(const std::string& provider)
{
    std::lock_guard<std::mutex> guard(m_mutex);
    auto it = m_provider.find(provider);
    if (it == m_provider.end())
    {
        return error_wrapper(404, "provider not found");
    }
    m_provider.erase(it);
    return result_wrapper(200, json());
}
json Simulator::delete_sessions(const std::string& id)
{
    std::lock_guard<std::mutex> guard(m_mutex);
    for (const auto& item : m_acceptors)
    {
        auto session = item->get_session(id);
        if (session)
        {
            session->disconnect();
            return result_wrapper(200, nullptr);
        }
    }
    return error_wrapper(404, "session not found");
}
json Simulator::post_rename_sessions(const std::string& id, const std::string& new_id)
{
    std::lock_guard<std::mutex> guard(m_mutex);
    Session* rename_session = nullptr;
    for (const auto& item : m_acceptors)
    {
        auto session = item->get_session(id);
        if (session)
        {
            rename_session = session;
        }
        if (item->get_session(new_id))
        {
            return error_wrapper(500, "session new id already exist");
        }
    }
    if (rename_session)
    {
        rename_session->set_id(new_id);
        return result_wrapper(200, rename_session->to_json());
    }
    return error_wrapper(404, "session not found");
}
json Simulator::post_action_sessions(const std::string& id, const std::string& action)
{
    std::lock_guard<std::mutex> guard(m_mutex);
    for (const auto& item : m_acceptors)
    {
        auto session = item->get_session(id);
        if (session)
        {
            return session->action(action);
        }
    }
    return error_wrapper(404, "session not found");
}
json Simulator::post_providers_key(const std::string& provider, const DataPair& data)
{
    std::lock_guard<std::mutex> guard(m_mutex);
    auto it = m_provider.find(provider);
    if (it == m_provider.end())
    {
        return error_wrapper(404, "provider not found");
    }
    std::vector<DataPair> pairs {data};
    if (!it->second->create(pairs))
    {
        return error_wrapper(500, "create failed");
    }

    json out = {{"data", pairs.at(0).value}};
    return result_wrapper(200, out);
}
