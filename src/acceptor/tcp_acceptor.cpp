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

    m_host_name = seps[0];
    m_port = std::stoul(seps[1]);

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
    m_evl = evconnlistener_new_bind(base, listen_cb, this, LEV_OPT_CLOSE_ON_FREE | LEV_OPT_REUSEABLE, -1,
                                    (struct sockaddr*)&serv_addr, sizeof(serv_addr));
    if (!m_evl)
    {
        spdlog::error("TcpAcceptor::init create listener failed, {}", strerror(errno));
        return false;
    }
    m_base = base;
    spdlog::info("TcpAcceptor::init listen on {}:{}", m_host_name, m_port);
    return true;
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
