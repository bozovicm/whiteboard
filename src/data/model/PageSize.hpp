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

    static PageSize A3() {
        return { QSizeF(297., 420.), "A3", false };
    }

    static PageSize A5() {
        return { QSizeF(148., 210.), "A5", false };
    }
};

Q_DECLARE_METATYPE(PageSize)
