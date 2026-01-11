#include "StrokeItem.hpp"
#include <QPainter>
#include <QPainterPathStroker>
#include <algorithm>

StrokeItem::StrokeItem(const StrokeData& data)
    : _data(data) {
    rebuildPath();
}

QRectF StrokeItem::boundingRect() const {
    return _cachedBoundingRect;
}

void StrokeItem::sync(StrokeData data) {

    prepareGeometryChange();
    int oldSize = _data.points.size();
    _data = data;
    int newSize = _data.points.size();

    if (newSize > oldSize && newSize >= 3) {
        const auto& pts = _data.points;
        QPointF p1 = pts[newSize - 2];
        QPointF mid = (p1 + pts[newSize - 1]) * 0.5;
        _path.quadTo(p1, mid);
        growBoundingRect(mid);
    } else {
        rebuildPath();
    }

    _shapeModified = true;
    update();
}

void StrokeItem::rebuildPath() {
    _path = QPainterPath();

    if (!_data.points.isEmpty()) {
        qDebug() << "First Point:" << _data.points[0];
    }

    const auto &pts = _data.points;
    if (pts.isEmpty()) {
        _cachedBoundingRect = QRectF();
        return;
    }

    _path.moveTo(pts[0]);
    for (int i = 1; i + 1 < pts.size(); ++i) {
        QPointF mid = (pts[i] + pts[i + 1]) * 0.5;
        _path.quadTo(pts[i], mid);
    }
    if (pts.size() >= 2)
        _path.lineTo(pts.last());


    qreal pad = std::max<qreal>(2.0, _data.thickness);
    _cachedBoundingRect = _path.boundingRect().adjusted(-pad, -pad, pad, pad);
    _shapeModified = true; // pravougaonik koji hvata nezavisno od thickness
}

void StrokeItem::growBoundingRect(const QPointF& pt) {
    qreal pad = std::max<qreal>(2.0, _data.thickness);
    _cachedBoundingRect |= QRectF(pt.x() - pad, pt.y() - pad, pad * 2, pad * 2);
    // dva pravougaonika stavlja u jedan bounding
}
