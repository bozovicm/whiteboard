#include "PolygonDraft.hpp"
#include <cmath>
#include <QLineF>
#include <QTransform>
#include <QPolygonF>
#include <variant>

PolygonDraft::PolygonDraft(const QPointF& centerPos, int sides) {
    _data.center = centerPos;
    _data.radius = 1.0;
    _data.sides = sides;
    updatePolygonPoints();
}

PolygonDraft::PolygonDraft(QUuid elementId, const PolygonData& data)
    : DrawableDraft(elementId), _data(data) {}

void PolygonDraft::setStyle(const QColor& color, qreal thickness) {
    _data.strokeColor = color;
    _data.strokeWidth = thickness;
}

void PolygonDraft::update(const QPointF& scenePos) {
    qreal dx = scenePos.x() - _data.center.x();
    qreal dy = scenePos.y() - _data.center.y();
    _data.radius = std::sqrt(dx * dx + dy * dy);
    updatePolygonPoints();
}

void PolygonDraft::updatePolygonPoints() {
    _data.points.clear();
    
    const qreal angleStep = 2.0 * M_PI / _data.sides;
    qreal startAngle = (3.0 * M_PI / 2.0) + (M_PI / _data.sides);
    
    for (int i = 0; i < _data.sides; ++i) {
        qreal angle = startAngle - i * angleStep;
        qreal x = _data.center.x() + _data.radius * std::cos(angle);
        qreal y = _data.center.y() - _data.radius * std::sin(angle);
        _data.points.append(QPointF(x, y));
    }
}

DrawableElement PolygonDraft::toElement() const {
    return DrawableElement(_elementId, _data);
}

void PolygonDraft::move(const QPointF& delta) {
    _data.center += delta;
    for (auto& point : _data.points)
        point += delta;
}

void PolygonDraft::resize(QTransform t, DrawableData data) {
    const auto* polygonData = std::get_if<PolygonData>(&data);
    if (!polygonData) return;

    _data.center = t.map(polygonData->center);
    _data.points = t.map(QPolygonF(polygonData->points)); 

    if (!_data.points.isEmpty()) {
        _data.radius = QLineF(_data.center, _data.points.first()).length();
    }
}

void PolygonDraft::setColor(const QColor& color) { _data.strokeColor = color; }
void PolygonDraft::setThickness(const qreal thickness) { _data.strokeWidth = thickness; }
