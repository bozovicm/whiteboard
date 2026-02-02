#include "MarkerDraft.hpp"

MarkerDraft::MarkerDraft(QColor color, qreal thickness)
    : _color(color), _thickness(thickness) {
    if (_color.alpha() == 255) _color.setAlpha(120);
}
MarkerDraft::MarkerDraft(QUuid elementId, const StrokeData& data)
    : DrawableDraft(elementId) {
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

void MarkerDraft::move(const QPointF& delta) {
    for (auto& p : _points)
        p += delta;
}

void MarkerDraft::resize(QTransform t, DrawableData data) {
    if (const auto* strokeData = std::get_if<StrokeData>(&data)) {

        StrokeData tempData = *strokeData;
        for(int i = 0; i < tempData.points.size(); i++)
            _points[i] = t.map(tempData.points[i]);
    }

}

void MarkerDraft::setColor(const QColor& color) {_color = color;}
void MarkerDraft::setThickness(const qreal thickness) {_thickness = thickness;}
