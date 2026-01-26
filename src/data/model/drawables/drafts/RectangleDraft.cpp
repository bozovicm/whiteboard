#include "RectangleDraft.hpp"

RectangleDraft::RectangleDraft(const QPointF& startPos) {
    _data.rect = QRectF(startPos, QSizeF(1, 1));
}
RectangleDraft::RectangleDraft(const RectangleData &data)
    : _data(data) {}

void RectangleDraft::updateRect(const QRectF& rect) {
    _data.rect = rect;
}

DrawableElement RectangleDraft::toElement() const {
    return DrawableElement(_elementId, _data);
}

void RectangleDraft::update(const QPointF& scenePos) {
    QRectF newRect(_data.rect.topLeft(), scenePos);
    _data.rect = newRect.normalized();
}

void RectangleDraft::setStyle(const QColor& color, qreal thickness) {
    _data.strokeColor = color;
    _data.strokeWidth = thickness;
} // boja i debljina ivice
