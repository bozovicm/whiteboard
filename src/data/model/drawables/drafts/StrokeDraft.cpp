#include "StrokeDraft.hpp"

StrokeDraft::StrokeDraft(QColor color, qreal thickness, qreal minDistance)
    : DrawableDraft(QUuid::createUuid()), _color(color), _thickness(thickness), _minDistance(minDistance) {}
StrokeDraft::StrokeDraft(QUuid elementId, const StrokeData& data)
    : DrawableDraft(elementId) {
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


void StrokeDraft::move(const QPointF& delta) {

    for (auto& p : _points)
        p += delta;
}

void StrokeDraft::resize(QTransform t, DrawableData data) {
    if (const auto* strokeData = std::get_if<StrokeData>(&data)) {

        StrokeData tempData = *strokeData;
        for(int i = 0; i < tempData.points.size(); i++)
            _points[i] = t.map(tempData.points[i]);
    }

}

void StrokeDraft::setColor(const QColor& color) {_color = color;}
void StrokeDraft::setThickness(const qreal thickness) {_thickness = thickness;}

