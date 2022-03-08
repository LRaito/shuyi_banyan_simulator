/**
 * @file data_pair.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/3
 *
 */
#pragma once

#include "nlohmann/json.hpp"
#include <string>

struct DataPair
{
    std::string key;
    nlohmann::json value;
};
