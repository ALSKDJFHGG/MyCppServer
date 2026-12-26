#ifndef HS_INCLUDE_HS_LOGGER_APPENDER_H
#define HS_INCLUDE_HS_LOGGER_APPENDER_H

#include <memory>
#include <string>

#include "hs/export.h"
#include "hs/logger/log_level.h"

namespace hs {

namespace detail {
class AppenderAccess;
}

class HS_API Appender final {

public:

    class Impl;
    
    ~Appender() = default;

    Appender(Appender&) = delete;
    Appender& operator=(Appender&) = delete;
    
    Appender(Appender&&) = delete;
    Appender& operator=(Appender&&) = delete;

    void setLevel(LogLevel::Level level) noexcept;
    [[nodiscard]] LogLevel::Level getLevel() const noexcept;

    void flush();
    void sync();

private:

    explicit Appender(std::unique_ptr<Impl> impl) noexcept;
    std::unique_ptr<Impl> m_impl;
    friend class detail::AppenderAccess;

};

using AppenderPtr = std::shared_ptr<Appender>;

[[nodiscard]] HS_API AppenderPtr MakeStdoutAppender();

[[nodiscard]] HS_API AppenderPtr MakeFfileAppender(std::string file_name);

}

#endif