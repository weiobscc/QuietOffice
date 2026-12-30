#pragma once

#include <QString>

namespace qo::core {

struct Error {
    QString message;

    [[nodiscard]] bool isOk() const { return message.isEmpty(); }
};

} // namespace qo::core
