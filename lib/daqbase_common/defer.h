/**
 * @file defer.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief 析构清理器
 * @version 0.1
 * @date 2021-11-12
 * 
 * @copyright Copyright (c) 2021
 * 
 */
#include <functional>

/**
 * @brief 析构清理器
 * @note 当Defer对象析构时，执行回调函数，可用于资源释放等工作
 */
class Defer
{
public:
    Defer() = default;

    Defer(std::function<void()> cb)
        : m_defer_cb(std::move(cb))
    {
    }

    Defer& operator=(std::function<void()> cb)
    {
        m_defer_cb = std::move(cb);
        return *this;
    }

    ~Defer()
    {
        if (m_defer_cb)
        {
            m_defer_cb();
        }
    }

private:
    std::function<void()> m_defer_cb;
};