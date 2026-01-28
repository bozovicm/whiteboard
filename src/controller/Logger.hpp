#pragma once

#include <QString>

enum LogType {
    INFO,
    WARN,
    ERR
};

class Logger {
public:
    void log(
        LogType type,
        QString msg);
};
