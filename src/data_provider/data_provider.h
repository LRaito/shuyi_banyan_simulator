/**
 * @file data_provider.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/2
 *
 */
#pragma once

#include "config.h"
#include "data_pair.h"
#include <boost/noncopyable.hpp>

class DataProvider : boost::noncopyable
{
public:
    virtual ~DataProvider() = default;
    virtual bool load(const Config::ProviderConfig& config) = 0;

    virtual bool create(const std::vector<DataPair>& datas) = 0;
    virtual bool read(std::vector<DataPair>& datas) = 0;
    virtual bool update(const std::vector<DataPair>& datas) = 0;
    virtual bool remove(const std::vector<std::string>& keys) = 0;

    virtual nlohmann::json to_json() const = 0;
};
