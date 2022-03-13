/**
 * @file acceptor.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/2
 *
 */
#pragma once

#include "config.h"
#include "event.h"
#include "session/session.h"
#include <map>
#include <memory>
#include <boost/noncopyable.hpp>

class Acceptor : boost::noncopyable
{
public:
    virtual ~Acceptor() = default;
    virtual nlohmann::json to_json() const = 0;

    Session* get_session(const std::string& id) const;
    void add_session(std::unique_ptr<Session> session);
    void remove_session(std::string id);

    void set_on_session_added(std::function<void(Session*)> callback);

protected:
    std::vector<std::unique_ptr<Session>> m_sessions;
    std::function<void(Session*)> m_on_session_added;
};
