/**
 * @file event_base.cpp
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief
 * @version 0.1
 * @date 2022/3/2
 *
 */
#include "event_loop.h"

EventLoop::EventLoop()
    : m_base(event_base_new())
{
}

EventLoop::~EventLoop()
{
    loop_break();
    event_base_free(m_base);
}

void EventLoop::loop()
{
    event_base_loop(m_base, EVLOOP_NO_EXIT_ON_EMPTY);
}

void EventLoop::loop_once()
{
    event_base_loop(m_base, EVLOOP_ONCE);
}

void EventLoop::loop_dispatch()
{
    event_base_dispatch(m_base);
}

void EventLoop::loop_break()
{
    event_base_loopbreak(m_base);
}

event_base* EventLoop::base()
{
    return m_base;
}
