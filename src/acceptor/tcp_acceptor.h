/**
 * @file tcp_acceptor.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/2
 *
 */
#pragma once

#include "acceptor.h"

class TcpAcceptor : public Acceptor
{
public:
    ~TcpAcceptor();
    bool init(event_base* base, const Config::AcceptorConfig& config);
    void deinit();
    nlohmann::json to_json() const override;

private:
    static void listen_cb(struct evconnlistener *listener, evutil_socket_t sock, struct sockaddr *addr, int len, void *ptr);
    static void listen_error_cb(struct evconnlistener *listener, void* ptr);
    bool start_listen();

private:
    event_base* m_base = nullptr;
    evconnlistener* m_evl = nullptr;

    std::string m_host_name;
    uint16_t m_port;
};
