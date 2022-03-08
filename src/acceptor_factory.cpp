/**
 * @file accptor_factory.cpp
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/2
 *
 */
#include "acceptor_factory.h"
#include "tcp_acceptor.h"
#include "spdlog/spdlog.h"

std::unique_ptr<Acceptor> AcceptorFactory::create(event_base* base, const Config::AcceptorConfig& config)
{
    const std::string& type = config.type;

    if (type == "tcp")
    {
        auto acceptor = std::make_unique<TcpAcceptor>();
        if (acceptor->init(base, config))
        {
            return acceptor;
        }
    }
    else
    {
        spdlog::warn("AcceptorFactory::create unknown type '{}'", type);
    }

    return nullptr;
}
