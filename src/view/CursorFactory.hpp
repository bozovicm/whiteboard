#pragma once
#include <QCursor>
#include <QPixmap>
#include <QPainter>
#include <QBrush>
#include <QPen>
#include <Qt>

class CursorFactory {
public:
    static QCursor createEraserCursor(qreal size, qreal scaleFactor = 3.0);
};
