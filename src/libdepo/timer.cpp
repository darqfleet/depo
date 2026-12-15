#include "timer.h"
using namespace depo::util;
void Timer::start() noexcept {
    if (!m_started.load())
    {
        m_firstPoint = std::chrono::high_resolution_clock::now();
        m_started.store(true);
    }
}
void Timer::stop() noexcept {
    if (m_started.load())
    {
        m_lastPoint = std::chrono::high_resolution_clock::now();
    }
}

std::string Timer::formatter(const std::chrono::milliseconds& duration) {
    std::chrono::hh_mm_ss rep{duration};
    if (duration < std::chrono::seconds{1})
    {
        return std::format("{}", rep.subseconds());
    }
    else if (duration < std::chrono::minutes{1})
    {
        return std::format("{} {}", rep.seconds(), rep.subseconds());
    }
    else if (duration < std::chrono::hours{1})
    {
        return std::format("{} {} {}", rep.minutes(), rep.seconds(), rep.subseconds());
    }
    else
    {
        return std::format("{} {} {} {}", rep.hours(), rep.minutes(), rep.seconds(), rep.subseconds());
    }
}

[[nodiscard]] std::string Timer::elapsed() const {
    std::chrono::milliseconds length{std::chrono::duration_cast<std::chrono::milliseconds>(m_lastPoint - m_firstPoint)};
    return formatter(length);
}

[[nodiscard]] std::string Timer::now() const {
    std::chrono::milliseconds length{std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::high_resolution_clock::now() - m_firstPoint)};
    return formatter(length);
}
