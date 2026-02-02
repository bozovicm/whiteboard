#include "RectangleDraft.hpp"

RectangleDraft::RectangleDraft(const QPointF& startPos) {
    _data.rect = QRectF(startPos, QSizeF(1, 1));
}
RectangleDraft::RectangleDraft(QUuid elementId, const RectangleData &data)
    : DrawableDraft(elementId), _data(data) {}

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


void RectangleDraft::move(const QPointF& delta) {
    RectangleData data = _data;
    data.rect.translate(delta);
    updateRect(data.rect);
}

void RectangleDraft::resize(QTransform t, DrawableData data) {
    //RectangleData data = _data;
    //data.rect = t.mapRect(data.rect);

    //updateRect(data.rect);
    if (const auto* rectangleData = std::get_if<RectangleData>(&data)) {

        RectangleData tempData = *rectangleData;
        tempData.rect = t.mapRect(tempData.rect);
        updateRect(tempData.rect);

    }
}

void RectangleDraft::setColor(const QColor& color) {_data.strokeColor = color;}
void RectangleDraft::setThickness(const qreal thickness) {_data.strokeWidth = thickness;}
