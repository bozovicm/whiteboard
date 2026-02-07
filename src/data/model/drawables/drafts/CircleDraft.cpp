#include "CircleDraft.hpp"

CircleDraft::CircleDraft(const QPointF& centerPos) {
    _data.center = centerPos;
    _data.radius = 1.0;
    _data.strokeWidth = 0.0;
}

CircleDraft::CircleDraft(QUuid elementId, const CircleData& data)
    : DrawableDraft(elementId), _data(data) {}

void CircleDraft::setStyle(const QColor& color, qreal thickness) {
    _data.strokeColor = color;
    _data.strokeWidth = thickness;
}

void CircleDraft::update(const QPointF& scenePos) {
    qreal dx = scenePos.x() - _data.center.x();
    qreal dy = scenePos.y() - _data.center.y();
    _data.radius = std::sqrt(dx * dx + dy * dy);
}

DrawableElement CircleDraft::toElement() const {
    return DrawableElement(_elementId, _data);
}

void CircleDraft::move(const QPointF& delta) {
    _data.center += delta;
}

void CircleDraft::resize(QTransform t, DrawableData data) {
    if (const auto* circleData = std::get_if<CircleData>(&data)) {
        CircleData tempData = *circleData;
        _data.center = t.map(tempData.center);
        QPointF radiusPoint = tempData.center + QPointF(tempData.radius, 0);
        radiusPoint = t.map(radiusPoint);
        _data.radius = QLineF(_data.center, radiusPoint).length();
    }
}

void CircleDraft::setColor(const QColor& color) { _data.strokeColor = color; }
void CircleDraft::setThickness(const qreal thickness) { _data.strokeWidth = thickness; }
