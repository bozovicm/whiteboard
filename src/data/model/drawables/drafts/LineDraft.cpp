#include "LineDraft.hpp"
#include "LineItem.hpp"


LineDraft::LineDraft(QColor color, qreal thickness)
    : _color(color), _thickness(thickness) {}
LineDraft::LineDraft(QUuid elementId, const LineData& data)
    : DrawableDraft(elementId) {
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

void LineDraft::move(const QPointF& delta) {

    _start += delta;
    _end += delta;

}

void LineDraft::resize(QTransform t, DrawableData data) {
    if (const auto* lineData = std::get_if<LineData>(&data)) {

        LineData tempData = *lineData;
        _start = t.map(tempData.start);
        _end = t.map(tempData.end);
    }
}

void LineDraft::setColor(const QColor& color) {_color = color;}
void LineDraft::setThickness(const qreal thickness) {_thickness = thickness;}
