/**
 * @file timer.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief 定时器封装
 * @version 0.1
 * @date 2021-10-11
 *
 * @copyright Copyright (c) 2021
 *
 */
#pragma once

#include <functional>
#include <vector>
#include <event.h>

/**
 * @brief 定时器封装
 *
 */
class Timer
{
public:
    Timer(struct event_base* base);
    ~Timer();

    Timer(const Timer&) = delete;
    Timer& operator=(const Timer&) = delete;

    static void single_shot(struct event_base* base, int msec, std::function<void()> callback);

    /**
     * @brief 返回定时间隔
     *
     * @return int 定时间隔
     */
    int interval() const;

    /**
     * @brief 返回是否激活
     *
     * @return true 已激活
     * @return false 未激活
     */
    bool is_active() const;

    /**
     * @brief 返回是否单次触发
     *
     * @return true 单次触发
     * @return false 重复触发
     */
    bool is_single_shot() const;

    /**
     * @brief 设定定时间隔
     *
     * @param msec 定时间隔ms
     */
    void set_interval(int msec);

    /**
     * @brief 设定单次触发
     *
     * @param single_shot 是否单次触发
     */
    void set_single_shot(bool single_shot);

    /**
     * @brief 开始/重开定时器
     *
     */
    void start();

    /**
     * @brief 开始/重开定时器
     *
     * @param msec 设定间隔时间
     */
    void start(int msec);

    /**
     * @brief 停止定时器
     *
     */
    void stop();

    /**
     * @brief 增加定时回调函数
     *
     * @param callback 回调函数
     */
    void add_callback(std::function<void(Timer*)> callback);

    /**
     * @brief 清空回调函数
     *
     */
    void clear_callback();

    /**
     * @brief 用于在回调中安全的删除Timer对象
     * 
     */
    void delete_later();

private:
    static void s_on_timeout(int sock, short event, void* arg);
    void on_timeout();

private:
    struct event_base* m_base;
    struct event* m_timer_event;
    int m_interval = 0;
    bool m_single_shot = false;
    bool m_actived = false;
    bool m_delete_later = false;

    std::vector<std::function<void(Timer*)>> m_callbacks;
};