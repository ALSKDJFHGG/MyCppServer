#ifndef HS_SRC_LOGGER_LOG_RECORD_H
#define HS_SRC_LOGGER_LOG_RECORD_H

#include <chrono>
#include <string_view>
// #include <source_location>

#include "hs/macros.h"
#include "hs/logger/log_level.h"

namespace hs::detail {
struct LogRecordView {
    LogLevel::Level m_level = LogLevel::Level::LOG_LV_DEBUG;
    std::string_view m_loggerName = "";                 // 日志器名字
    std::string_view m_message = "";                    // 日志内容
    std::chrono::system_clock::time_point m_timestamp;  // 时间戳
    std::chrono::steady_clock::duration m_elapsed;      // 起始到现在已经经过的时间
    u64 m_threadId = 0;                                 // 线程ID
    u64 m_fiberId = 0;                                  // 协程ID
    std::string_view m_threadName = "";                 // 线程名
    std::string_view m_fileName = "";                   // 文件名
    u32 m_line = 0;                                     // 行号
    // std::string_view m_functionName = "";            // 函数名
    // std::source_location m_location;                 // 表示文件位置，C++20标准，编译期完成，运行期零消耗
};
}

#endif