/**
 * @file tcp_session.cpp
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/5
 *
 */
#include "tcp_session.h"
#include <event.h>
#include "spdlog/spdlog.h"
#include "utils.h"

TcpSession::TcpSession(Acceptor* acceptor, event_base* base, evutil_socket_t sock, std::string addr_info)
    : Session(acceptor)
    , m_addr_info(std::move(addr_info))
{
    m_bev = bufferevent_socket_new(base, sock, BEV_OPT_CLOSE_ON_FREE);
    if (!m_bev)
    {
        spdlog::critical("TcpSession::TcpSession create bufferevent failed");
        event_base_loopbreak(base);
        return;
    }

    bufferevent_setcb(
        m_bev,
        [](struct bufferevent*, void* base) {
            ((TcpSession*)base)->on_read();
        },
        [](struct bufferevent*, void* base) {
            ((TcpSession*)base)->on_write();
        },
        [](struct bufferevent*, short what, void* base) {
            ((TcpSession*)base)->on_event(what);
        },
        this);

    bufferevent_enable(m_bev, EV_WRITE | EV_READ);
}

TcpSession::~TcpSession()
{
    if (m_bev)
    {
        bufferevent_disable(m_bev, EV_WRITE | EV_READ);
        close(bufferevent_getfd(m_bev));
        bufferevent_free(m_bev);
        m_bev = nullptr;
    }
}

nlohmann::json TcpSession::to_json() const
{
    return {
        {"type", "tcp"},
        {"id", get_id()},
        {"peer", m_addr_info}
    };
}

void TcpSession::on_read()
{
    spdlog::debug("TcpSession::on_read");
    if (m_on_read_ready)
    {
        m_on_read_ready();
    }
}

void TcpSession::on_write()
{
    spdlog::debug("TcpSession::on_write");
}

void TcpSession::on_event(short what)
{
    std::stringstream ss;
    std::string error_message;
    const char* channel = (what & BEV_EVENT_READING) ? "read" : "write";

    switch (what & 0xf0)
    {
    case BEV_EVENT_EOF:
        error_message = "EVENT_EOF";
        break;
    case BEV_EVENT_ERROR:
        error_message = "EVENT_ERROR: " + std::string(evutil_socket_error_to_string(EVUTIL_SOCKET_ERROR()));
        break;
    case BEV_EVENT_TIMEOUT:
        error_message = "EVENT_TIMEOUT";
        break;
    }

    spdlog::debug("TcpSession::on_event addr_info: {}, channel: {}, {}", m_addr_info, channel, error_message);
    disconnect();
}

int TcpSession::write(const void* data, size_t len)
{
    return bufferevent_write(m_bev, data, len);
}

int TcpSession::read(void* data, size_t len)
{
    return (int)bufferevent_read(m_bev, data, len);
}

int TcpSession::peek(void* data, size_t len)
{
    struct evbuffer* input = bufferevent_get_input(m_bev);
    return (int)evbuffer_copyout(input, data, len);
}

int TcpSession::remove(size_t len)
{
    struct evbuffer* input = bufferevent_get_input(m_bev);
    return evbuffer_drain(input, len);
}

int TcpSession::bytes_avariable() const
{
    struct evbuffer* input = bufferevent_get_input(m_bev);
    return (int)evbuffer_get_length(input);
}
