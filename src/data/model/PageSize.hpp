#pragma once

#include <QSizeF>
#include <QMetaType>
#include <QString>

struct PageSize {
    QSizeF size;
    QString name;
    bool infinite = false;

    bool operator==(const PageSize& other) const {
        return size == other.size
            && name == other.name
            && infinite == other.infinite;
    }

    static PageSize A4() {
        return { QSizeF(210., 297.), "A4", false };
    }

    static PageSize Infinite() {
        return { QSizeF(0., 0.), "Infinite", true };
    }
};

Q_DECLARE_METATYPE(PageSize)
