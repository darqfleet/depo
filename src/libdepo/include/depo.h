#pragma once
#include "enums.h"
#include "env.h"
#include "logger.h"
#include "path.h"
#include "trim_string.h"
#include "util.h"

namespace depo::core {
    class BaseLoggable {
    public:
        BaseLoggable();
        virtual ~BaseLoggable();
        [[nodiscard]] util::Logger& logger() const;

    private:
        util::Logger& m_logger;
    };
} // namespace depo::core
