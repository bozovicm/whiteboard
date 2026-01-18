#include "CursorFactory.hpp"

QCursor CursorFactory::createEraserCursor(qreal size, qreal scaleFactor) {
    int diameter = static_cast<int>(size * scaleFactor);

    QPixmap pixmap(diameter, diameter);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(Qt::gray));
    painter.setPen(QPen(Qt::black, 1));
    painter.drawEllipse(0, 0, diameter - 1, diameter - 1);
    painter.end();

    return QCursor(pixmap, diameter / 2, diameter / 2);
}
