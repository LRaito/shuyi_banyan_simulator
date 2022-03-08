/**
 * @file pipe_mq.h
 * @author Hu Zhiheng (huzh@shuyilink.com)
 * @brief 基于管道的消息队列
 * @version 0.1
 * @date 2021-10-11
 *
 * @copyright Copyright (c) 2021
 *
 */
#pragma once

// pipe
#include <fcntl.h>
#include <unistd.h>

#include <queue>
#include <mutex>
#include <exception>
#include <functional>

#define PIPEMQ_SUPPORT_LIBEVENT
#ifdef PIPEMQ_SUPPORT_LIBEVENT
#include <event.h>
#endif

/**
 * @brief 基于管道的消息队列
 *
 * @tparam T 消息类型，支持移动语义可提高效率
 */
template <typename T>
class PipeMq
{
public:
    PipeMq();
    ~PipeMq();

    PipeMq(const PipeMq&) = delete;
    PipeMq& operator=(const PipeMq&) = delete;

    /**
     * @brief 管道读fd
     * 用于监听fd的可读事件
     *
     * @return int 读fd
     */
    int fd() const;

    /**
     * @brief 压入消息 [线程安全]
     *
     * @tparam 支持完美转发
     * @param message 消息
     */
    template <typename U>
    void push(U&& message);

    /**
     * @brief 弹出消息 [线程安全]
     * 如果队列空，将会阻塞等待
     * @return T 消息
     */
    T pop();

    /**
     * @brief 如果队列非空，返回消息
     *
     * @param[out] message 队列非空，输出消息
     * @return true 存在消息
     * @return false 队列为空
     */
    bool try_pop(T& message);

#ifdef PIPEMQ_SUPPORT_LIBEVENT
    /**
     * @brief 通过libevent监听可读
     *
     * @param base libevent事件base
     * @param callback 可读时回调
     */
    void listen_event(struct event_base* base, std::function<void()> callback);

    /**
     * @brief 停止libevent监听
     * 
     */
    void remove_event();
#endif

private:
    std::queue<T> m_queue;
    std::mutex m_mutex;
#ifdef PIPEMQ_SUPPORT_LIBEVENT
    std::function<void()> m_callback;
    struct event* m_event = nullptr;
#endif

    int m_pipefd[2]{};
};

template <typename T>
PipeMq<T>::PipeMq()
{
    pipe(m_pipefd);
}

template <typename T>
PipeMq<T>::~PipeMq()
{
#ifdef PIPEMQ_SUPPORT_LIBEVENT
    remove_event();
#endif
    close(m_pipefd[0]);
    close(m_pipefd[1]);
}

template <typename T>
int PipeMq<T>::fd() const
{
    return m_pipefd[0];
}

template <typename T>
template <typename U>
void PipeMq<T>::push(U&& message)
{
    std::lock_guard<std::mutex> guard(m_mutex);

    m_queue.push(std::forward<U>(message));
    int a = 0;
    write(m_pipefd[1], &a, sizeof(int));
}

template <typename T>
T PipeMq<T>::pop()
{
    std::lock_guard<std::mutex> guard(m_mutex);

    int a;
    int len = read(m_pipefd[0], &a, sizeof(int));
    if (len != sizeof(int))
    {
        throw std::runtime_error("queue is not empty but read pipe failed");
    }

    if (m_queue.empty())
    {
        throw std::logic_error("queue is empty");
    }

    T message = std::move(m_queue.front());
    m_queue.pop();
    return message;
}

template <typename T>
bool PipeMq<T>::try_pop(T& message)
{
    std::lock_guard<std::mutex> guard(m_mutex);

    if (m_queue.empty())
    {
        return false;
    }

    int a;
    int len = read(m_pipefd[0], &a, sizeof(int));
    if (len != sizeof(int))
    {
        throw std::runtime_error("queue is not empty but read pipe failed");
    }

    message = std::move(m_queue.front());
    m_queue.pop();
    return true;
}

#ifdef PIPEMQ_SUPPORT_LIBEVENT
template <typename T>
void PipeMq<T>::listen_event(struct event_base* base, std::function<void()> callback)
{
    remove_event();

    m_callback = std::move(callback);
    m_event = event_new(
        base, fd(), EV_READ | EV_PERSIST,
        [](int, short, void* arg) {
            ((PipeMq<T>*)arg)->m_callback();
        },
        this);
    event_add(m_event, nullptr);
}

template<typename T>
void PipeMq<T>::remove_event() 
{
    if (m_event)
    {
        event_free(m_event);
        m_event = nullptr;
    }
}
#endif

/**
 * @brief 双向管道消息队列
 *
 * @tparam T 消息类型
 */
template <typename T>
using BiPipeMq = std::array<PipeMq<T>, 2>;