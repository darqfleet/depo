#pragma once
namespace depo::core
{
    enum class TrimDir { LEFT, RIGHT, BOTH };

    enum class LogLevel { DEBUG = 10, INFO = 20, MESSAGE = 30, WARNING = 40, ERROR = 50, CRITICAL = 60, SYSMSG = 1000 };

    enum class EntityType
    {
        USD,
        TEXTURE,
    };
} // namespace depo::core
