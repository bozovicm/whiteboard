#pragma once

#include <QColor>

struct PageTheme {
    QColor backgroundColor;
    QString name;

    PageTheme(QColor backgroundColor, QString name)
        : _backgroundColor(backgroundColor), _name(name) {}

    static PageTheme Light() {
        return {
            QColor::white,
            "Light"
        };
    }

    static PageTheme Dark() {
        return {
            QColor::fromRgb(49, 49, 49),
            "Dark"
        };
    }

    static PageTheme EasyReader() {
        return {
            QColor::fromRgb(245, 234, 219),
            "Easy reader"
        };
    }
};
