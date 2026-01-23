#include "StrokeDraft.hpp"

StrokeDraft::StrokeDraft(QColor color, qreal thickness, qreal minDistance)
    : _color(color), _thickness(thickness), _minDistance(minDistance) {
    _id = QUuid::createUuid();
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
        _id,
        StrokeData {
            _points, _color, _thickness
        }); //cs goes brrrr
}

StrokeData StrokeDraft::data() const {
    return StrokeData {
        _points, _color, _thickness
    };
}

QUuid StrokeDraft::id() const {
    return _id;
}
