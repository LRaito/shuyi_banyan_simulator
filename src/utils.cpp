/**
 * @file utils.cpp
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/5
 *
 */
#include "utils.h"
#include <sstream>
#include <arpa/inet.h>
#include <sys/socket.h>

std::string sockaddr_to_string(const struct sockaddr* sa, size_t len)
{
    std::stringstream ss;
    char ip_buf[128];
    switch (sa->sa_family)
    {
    case AF_INET:
        ss << inet_ntop(AF_INET, &(((struct sockaddr_in*)sa)->sin_addr), ip_buf, len) << ":"
           << ntohs(((struct sockaddr_in*)sa)->sin_port);

        break;

    case AF_INET6:
        ss << inet_ntop(AF_INET6, &(((struct sockaddr_in6*)sa)->sin6_addr), ip_buf, len) << ":"
           << ntohs(((struct sockaddr_in6*)sa)->sin6_port);
        break;

    default:
        ss << "Unknown";
    }
    return ss.str();
}

nlohmann::json result_wrapper(int code, nlohmann::json body)
{
    return {{"code", code}, {"body", std::move(body)}};
}

nlohmann::json error_wrapper(int code, const std::string& error)
{
    return {{"code", code}, {"error", error}};
}
