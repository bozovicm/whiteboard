#include "StrokeDraft.hpp"

StrokeDraft::StrokeDraft(QColor color, qreal thickness, qreal minDistance)
    : _color(color), _thickness(thickness), _minDistance(minDistance) {}
StrokeDraft::StrokeDraft(const StrokeData& data) {
    _color = data.color;
    _thickness = data.thickness;
    _points = data.points;
}

void StrokeDraft::update(const QPointF& pos) {
    if (!_points.isEmpty()) {
        const QPointF& last = _points.back();
        qreal dx = pos.x() - last.x();
        qreal dy = pos.y() - last.y();
        if ((dx * dx + dy * dy) < _minDistance * _minDistance) //ne apendujemo tacke ako je mala distanca
            return;
    }
    _points.push_back(pos);
}

DrawableElement StrokeDraft::toElement() const {
    return DrawableElement(
        _elementId,
        StrokeData {
            _points, _color, _thickness
        }); //cs goes brrrr
}

StrokeData StrokeDraft::data() const {
    return StrokeData {
        _points, _color, _thickness
    };
}
