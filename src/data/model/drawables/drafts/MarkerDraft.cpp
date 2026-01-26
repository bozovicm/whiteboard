#include "MarkerDraft.hpp"

MarkerDraft::MarkerDraft(QColor color, qreal thickness)
    : _color(color), _thickness(thickness) {
    if (_color.alpha() == 255) _color.setAlpha(120);
}
MarkerDraft::MarkerDraft(const StrokeData& data) {
    _color = data.color;
    _thickness = data.thickness;
    _points = data.points;
}

void MarkerDraft::update(const QPointF& pos) {
    if (!_points.isEmpty()) {
        if (QLineF(_points.back(), pos).length() < _minDistance) return;
    }
    _points.push_back(pos);
}

DrawableElement MarkerDraft::toElement() const {
    return DrawableElement(_elementId, StrokeData{
        _points, _color, _thickness
    });
}

StrokeData MarkerDraft::data() const {
    return StrokeData{_points, _color, _thickness};
}
