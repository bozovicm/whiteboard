#pragma once

#include <QColor>

struct PageTheme {
    QColor pageColor;
    QColor backgroundColor;
    QColor foregroundColor;
    QString name;

    PageTheme(QColor pageColor, QColor backgroundColor, QColor foregroundColor, QString name)
        : pageColor(pageColor), backgroundColor(backgroundColor), foregroundColor(foregroundColor), name(name) {}

    static PageTheme Light() {
        return {
            QColor::fromRgb(255, 255, 255),
            QColor::fromRgb(240, 240, 240),
            QColor::fromRgb(49, 49, 49),
            "Light"
        };
    }

    static PageTheme Dark() {
        return {
            QColor::fromRgb(49, 49, 49),
            QColor::fromRgb(80, 80, 80),
            QColor::fromRgb(255, 255, 255),
            "Dark"
        };
    }

    static PageTheme EasyReader() {
        return {
            QColor::fromRgb(245, 234, 219),
            QColor::fromRgb(220, 220, 220),
            QColor::fromRgb(49, 49, 49),
            "Easy reader"
        };
    }
};
