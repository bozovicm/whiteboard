#include "Logger.hpp"
#include <QDebug>

void Logger::log(LogType type, QString msg, QString func) {
    QString fullMsg("");
    fullMsg += "[" + func + "]";
    switch (type) {
    case INFO:
        fullMsg += " INFO: "; break;
    case WARN:
        fullMsg += " WARN: "; break;
    case ERR:
        fullMsg += " ERR: "; break;
    }

    qDebug() << fullMsg + msg;
}
