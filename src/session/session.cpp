/**
 * @file session.cpp
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/5
 *
 */
#include "session.h"
#include "acceptor/acceptor.h"
#include "utils.h"
#include "spdlog/spdlog.h"

Session::Session(Acceptor* acceptor)
    : m_acceptor(acceptor)
{
    static uint64_t s_counter = 0;
    m_id = std::to_string(s_counter++);
}

Acceptor* Session::get_acceptor() const
{
    return m_acceptor;
}

const std::string& Session::get_id() const
{
    return m_id;
}

void Session::set_id(std::string id)
{
    spdlog::info("Session::set_id {} -> {}", m_id, id);
    m_id = std::move(id);
    if (m_on_id_changed)
    {
        m_on_id_changed();
    }
}

nlohmann::json Session::action(const std::string& action)
{
    if (action == "close")
    {
        disconnect();
        return result_wrapper(200, {{"action", action}});
    }
    return error_wrapper(500, "unsupported action");
}

void Session::disconnect()
{
    m_acceptor->remove_session(get_id());
}

void Session::set_on_read_ready(std::function<void()> callback)
{
    m_on_read_ready = std::move(callback);
}

void Session::set_on_id_changed(std::function<void()> callback)
{
    m_on_id_changed = std::move(callback);
}
