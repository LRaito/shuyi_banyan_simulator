/**
 * @file session.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/5
 *
 */
#pragma once

#include "nlohmann/json.hpp"
#include <boost/noncopyable.hpp>

class Acceptor;
class Session : boost::noncopyable
{
public:
    explicit Session(Acceptor* acceptor);
    virtual ~Session() = default;

    Acceptor* get_acceptor() const;
    const std::string& get_id() const;
    void set_id(std::string id);

    virtual nlohmann::json action(const std::string& action);
    virtual nlohmann::json to_json() const = 0;

    void disconnect();

    /**
     * @brief 写数据
     *
     * @param data 数据
     * @param len 长度
     * @return int 实际写入长度,-1表示出错
     */
    virtual int write(const void* data, size_t len) = 0;

    /**
     * @brief 读数据
     *
     * @param[out] data 输出缓冲
     * @param len 长度
     * @return int 实际读取长度
     */
    virtual int read(void* data, size_t len) = 0;

    /**
     * @brief 查看数据，不会从读缓冲中删除数据
     *
     * @param[out] data 输出缓冲
     * @param len 长度
     * @return int 实际读取长度
     */
    virtual int peek(void* data, size_t len) = 0;

    /**
     * @brief 移除头部数据
     *
     * @param len 长度
     * @return int 实际移除长度
     */
    virtual int remove(size_t len) = 0;

    /**
     * @brief 返回可读的数据长度
     *
     * @return int 可读的数据长度
     */
    virtual int bytes_avariable() const = 0;

    /**
     * @brief 设定可读回调
     *
     * @param callback 回调函数
     */
    void set_on_read_ready(std::function<void()> callback);

    void set_on_id_changed(std::function<void()> callback);

protected:
    std::function<void()> m_on_read_ready;
    std::function<void()> m_on_id_changed;

private:
    Acceptor* m_acceptor;
    std::string m_id;
};
