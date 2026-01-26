#include "LineDraft.hpp"
#include "LineItem.hpp"

LineDraft::LineDraft(QColor color, qreal thickness)
    : _color(color), _thickness(thickness) {}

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
