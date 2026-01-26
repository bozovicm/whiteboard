#include "LineDraft.hpp"
#include "LineItem.hpp"

LineDraft::LineDraft(QColor color, qreal thickness)
    : _color(color), _thickness(thickness) {}
LineDraft::LineDraft(const LineData& data) {
    _points = data.points;
    _color = data.color;
    _thickness = data.thickness;
    _start = data.start;
    _end = data.end;
}

void LineDraft::update(const QPointF& pos) {
    _end = pos;
}

void LineDraft::begin(const QPointF& pos) {

    _end = pos;
    _start = pos;
}

DrawableElement LineDraft::toElement() const {
    return DrawableElement(
        _elementId,
        LineData {
            _points, _color, _thickness, _start, _end
        });
}
LineData LineDraft::data() const {
    return LineData {
        _points, _color, _thickness, _start, _end
    };
}
