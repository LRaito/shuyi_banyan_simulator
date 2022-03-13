/**
 * @file data_provider_factory.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/3
 *
 */
#pragma once

#include "data_provider.h"

class DataProviderFactory
{
public:
    std::unique_ptr<DataProvider> create(const Config::ProviderConfig& config);
};
