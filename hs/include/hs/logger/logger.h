#ifndef HS_INCLUDE_HS_LOGGER_LOGGER_H
#define HS_INCLUDE_HS_LOGGER_LOGGER_H

#include "hs/export.h"
#include "hs/logger/appender.h"
#include "hs/logger/log_level.h"
#include <memory>
#include <string>
#include <string_view>

namespace hs {

namespace detail {
class LoggerAccess;
}

class HS_API Logger final {

public:
    class Impl;
    explicit Logger(std::string name = "root");
    ~Logger();

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;

    [[nodiscard]] bool shouldLog(LogLevel::Level level) const noexcept;

    void setLevel(LogLevel::Level level) noexcept;
    [[nodiscard]] LogLevel::Level getLevel() const noexcept;
    [[nodiscard]] std::string_view getName() const noexcept;
    void setFormatter(std::string_view pattern);
    [[nodiscard]] std::string_view getFormatterPattern() const;

    void addAppender(AppenderPtr appender);
    void removeAppender(const AppenderPtr& appender);
    void clearAppenders();

    void flush();
    void sync();

private:
    std::unique_ptr<Impl> m_impl;
    friend class detail::LoggerAccess;
};

using LoggerPtr = std::shared_ptr<Logger>;
[[nodiscard]] HS_API LoggerPtr GetRootLogger();
[[nodiscard]] HS_API LoggerPtr GetLogger(std::string_view name);

}

#endif