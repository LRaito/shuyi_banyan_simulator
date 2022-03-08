/**
 * @file acceptor.cpp
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/2
 *
 */
#include "acceptor.h"
#include "spdlog/spdlog.h"

void Acceptor::add_session(std::unique_ptr<Session> session)
{
    Session* p = session.get();
    spdlog::info("Acceptor::add_session {}", session->to_json().dump());
    m_sessions.emplace_back(std::move(session));
    if (m_on_session_added)
    {
        m_on_session_added(p);
    }
}

void Acceptor::remove_session(std::string id)
{
    m_sessions.erase(std::remove_if(m_sessions.begin(), m_sessions.end(), [&id](std::unique_ptr<Session>& session) {
      return session->get_id() == id;
    }), m_sessions.end());
    spdlog::info("Acceptor::remove_session {}", id);
}

Session* Acceptor::get_session(const std::string& id) const
{
    for (const auto &session : m_sessions)
    {
        if (session->get_id() == id)
        {
            return session.get();
        }
    }
    return nullptr;
}

void Acceptor::set_on_session_added(std::function<void(Session*)> callback)
{
    m_on_session_added = std::move(callback);
}
