/**
 * @file tcp_session.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/5
 *
 */
#pragma once

#include "session.h"
#include <event2/bufferevent.h>

class TcpSession : public Session
{
public:
    TcpSession(Acceptor* acceptor, event_base* base, evutil_socket_t sock, std::string addr_info);
    ~TcpSession() override;

    int write(const void* data, size_t len) override;
    int read(void* data, size_t len) override;
    int peek(void* data, size_t len) override;
    int remove(size_t len) override;
    int bytes_avariable() const override;

    nlohmann::json to_json() const override;

private:
    void on_read();
    void on_write();
    void on_event(short what);

private:
    bufferevent* m_bev = nullptr;
    std::string m_addr_info;
};
