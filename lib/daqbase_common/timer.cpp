#include "timer.h"

Timer::Timer(struct event_base* base)
    : m_base(base)
{
    m_timer_event = event_new(m_base, -1, EV_PERSIST, &Timer::s_on_timeout, this);
}

void Timer::single_shot(struct event_base* base, int msec, std::function<void()> callback)
{
    auto timer = new Timer(base); //对象在回调结束后，delete_later释放
    timer->set_single_shot(true);
    timer->add_callback([callback = std::move(callback)](Timer* timer) {
        callback();
        timer->delete_later();
    });
    timer->start(msec);
}

Timer::~Timer()
{
    stop();
    event_free(m_timer_event);
}

int Timer::interval() const
{
    return m_interval;
}

bool Timer::is_active() const
{
    return m_actived;
}

bool Timer::is_single_shot() const
{
    return m_single_shot;
}

void Timer::set_interval(int msec)
{
    m_interval = msec;
}

void Timer::set_single_shot(bool single_shot)
{
    m_single_shot = single_shot;
}

void Timer::start()
{
    start(m_interval);
}

void Timer::start(int msec)
{
    stop();
    set_interval(msec);
    auto flag = short((is_single_shot() ? 0 : EV_PERSIST) | EV_TIMEOUT);
    event_assign(m_timer_event, m_base, -1, flag, &Timer::s_on_timeout, this);

    struct timeval tv
    {
        .tv_sec = msec / 1000, .tv_usec = (msec % 1000) * 1000,
    };
    event_add(m_timer_event, &tv);
    m_actived = true;
}

void Timer::stop()
{
    if (is_active())
    {
        evtimer_del(m_timer_event);
        m_actived = false;
    }
}

void Timer::add_callback(std::function<void(Timer*)> callback)
{
    m_callbacks.emplace_back(std::move(callback));
}

void Timer::clear_callback()
{
    m_callbacks.clear();
}

void Timer::delete_later()
{
    m_delete_later = true;
}

void Timer::s_on_timeout(int sock, short event, void* arg)
{
    (void)sock;
    (void)event;
    auto self = reinterpret_cast<Timer*>(arg);
    self->on_timeout();
}

void Timer::on_timeout()
{
    if (is_single_shot())
    {
        stop();
    }

    for (auto&& cb : m_callbacks)
    {
        cb(this);
    }

    if (m_delete_later)
    {
        delete this;
    }
}
