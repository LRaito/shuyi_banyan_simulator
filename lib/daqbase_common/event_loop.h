/**
 * @file event_base.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/2
 *
 */
#pragma once

#include "event.h"

class EventLoop
{
public:
    EventLoop();
    ~EventLoop();

    EventLoop(const EventLoop&) = delete;
    EventLoop& operator=(const EventLoop&) = delete;

    /**
     * 启动事件循环，直到调用loop_break
     */
    void loop();

    /**
     * 启动事件循环，执行一次事件后退出
     */
    void loop_once();

    /*
     * 启动事件循环，当没有挂起和激活事件时退出
     */
    void loop_dispatch();

    /**
     * 退出事件循环
     */
    void loop_break();

    event_base* base();

private:
    event_base* m_base;
};
