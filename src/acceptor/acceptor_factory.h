/**
 * @file accptor_factory.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/2
 *
 */
#pragma once

#include <memory>
#include "acceptor.h"
#include "config.h"

class AcceptorFactory
{
public:
    std::unique_ptr<Acceptor> create(event_base* base, const Config::AcceptorConfig& config);
};
