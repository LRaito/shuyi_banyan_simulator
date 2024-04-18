/**
 * @file tcp_acceptor.cpp
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/2
 *
 */
#include "tcp_acceptor.h"
#include "string_utils.h"
#include "spdlog/spdlog.h"
#include "session/tcp_session.h"
#include "timer.h"
#include "utils.h"
#include <event2/bufferevent.h>
#include <event2/listener.h>
#include <arpa/inet.h>

TcpAcceptor::~TcpAcceptor()
{
    deinit();
}

bool TcpAcceptor::init(event_base* base, const Config::AcceptorConfig& config)
{
    deinit();

    std::vector<std::string> seps;
    StringUtils::split(config.listen, seps, ":");

    if (seps.size() != 2)
    {
        return false;
    }

    m_base = base;
    m_host_name = seps[0];
    m_port = std::stoul(seps[1]);

    return start_listen();
}

void TcpAcceptor::deinit()
{
    if (!m_base)
    {
        return;
    }

    evconnlistener_free(m_evl);
    m_evl = nullptr;
}

void TcpAcceptor::listen_cb(struct evconnlistener* listener, evutil_socket_t sock, struct sockaddr* addr, int len,
                            void* ptr)
{
    (void)listener;
    (void)len;

    auto acceptor = static_cast<TcpAcceptor*>(ptr);
    acceptor->add_session(
        std::make_unique<TcpSession>(acceptor, acceptor->m_base, sock, sockaddr_to_string(addr, len)));
}

void TcpAcceptor::listen_error_cb(struct evconnlistener *listener, void* ptr)
{
    int err = EVUTIL_SOCKET_ERROR();
    spdlog::error("TcpAcceptor Got an error {} ({}) on the listener. Retry after 5s.", err, evutil_socket_error_to_string(err));

    TcpAcceptor* acceptor = static_cast<TcpAcceptor*>(ptr);
    // libevent call after 5s
    Timer::single_shot(acceptor->m_base, 5000, [acceptor]{
        assert(acceptor->start_listen());
    });
}

bool TcpAcceptor::start_listen()
{
    if (m_evl)
    {
        evconnlistener_free(m_evl);
        m_evl = nullptr;
    }

    //初始化地址结构
    struct sockaddr_in serv_addr
    {
    };
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(m_port);
    if (inet_pton(AF_INET, m_host_name.c_str(), &serv_addr.sin_addr) <= 0)
    {
        spdlog::error("TcpAcceptor::init invalid server address");
        return false;
    }

    //创建监听服务器
    m_evl = evconnlistener_new_bind(m_base, listen_cb, this, LEV_OPT_CLOSE_ON_FREE | LEV_OPT_REUSEABLE, -1,
                                    (struct sockaddr*)&serv_addr, sizeof(serv_addr));
    if (!m_evl)
    {
        spdlog::error("TcpAcceptor::init create listener failed, {}", strerror(errno));
        return false;
    }
    evconnlistener_set_error_cb(m_evl, listen_error_cb);
    spdlog::info("TcpAcceptor::init listen on {}:{}", m_host_name, m_port);
    return true;
}

nlohmann::json TcpAcceptor::to_json() const
{
    nlohmann::json sessions;

    for (const auto& item : m_sessions)
    {
        sessions.emplace_back(item->to_json());
    }

    return {
        {"type", "tcp"},
        {"listen", fmt::format("{}:{}", m_host_name, m_port)},
        {"sessions", std::move(sessions)},
    };
}
