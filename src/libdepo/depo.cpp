#include "depo.h"
using namespace depo::core;
BaseLoggable::BaseLoggable() : m_logger{util::Logger::get()} {}
BaseLoggable::~BaseLoggable() = default;
depo::util::Logger& BaseLoggable::logger() const { return m_logger; }
