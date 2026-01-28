#pragma once

#include <QString>

enum LogType {
    INFO,
    WARN,
    ERR
};

class Logger {
public:
    Logger() = default;

    void log(
        LogType type,
        QString msg,
        QString func);
};
