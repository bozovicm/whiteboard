#include "Logger.hpp"

void Logger::log(LogType type, QString msg) {
    switch (type) {
    case INFO:
        qInfo() << "INFO: " + msg; break;
    case WARN:
        qWarning() << "WARN: " + msg; break;
    case ERR:
        qDebug() << "ERR: " + msg; break;
    }
}
