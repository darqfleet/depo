#pragma once
#include <atomic>
#include <chrono>

namespace depo::util {
    class Timer {
    public:
        Timer() = default;
        ~Timer() = default;
        void start() noexcept;
        void stop() noexcept;
        static std::string formatter(const std::chrono::milliseconds& duration);
        [[nodiscard]] std::string elapsed() const;
        [[nodiscard]] std::string now() const;

    private:
        std::atomic<bool> m_started{false};
        std::chrono::time_point<std::chrono::high_resolution_clock> m_firstPoint;
        std::chrono::time_point<std::chrono::high_resolution_clock> m_lastPoint;
    };
} // namespace depo::util
