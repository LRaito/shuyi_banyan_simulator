/**
 * @file utils.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/5
 *
 */
#pragma once

#include <string>
#include "nlohmann/json.hpp"

std::string sockaddr_to_string(const struct sockaddr* sa, size_t len);

nlohmann::json result_wrapper(int code, nlohmann::json body);
nlohmann::json error_wrapper(int code, const std::string& error);
