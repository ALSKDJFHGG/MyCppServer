#ifndef HS_SRC_LOGGER_FORMATTER_H
#define HS_SRC_LOGGER_FORMATTER_H

#include <memory>
#include <string>
#include <vector>
#include <string_view>

#include "logger/buffer.h"
#include "logger/log_record.h"
#include "logger/buffer_config.h"

namespace hs::detail {

using FormattedRecordBuffer = InlineBuffer<FORMATTED_RECORD_INLINE_CAPACITY>;

class Formatter final {
public:
    class FormatItem {
    public:
        virtual ~FormatItem() = default;
        virtual void format(const LogRecordView&, FormattedRecordBuffer&) const = 0;
    };

    explicit Formatter(std::string_view);

    void format(const LogRecordView&, FormattedRecordBuffer&) const;

    [[nodiscard]] const std::string& getPattern() const noexcept {
        return m_pattern;
    }

private:
    int parse();

    void addLiteral(std::string&);

private:
    std::string m_pattern = "";
    std::vector<std::unique_ptr<FormatItem>> m_items;
};

}

#endif