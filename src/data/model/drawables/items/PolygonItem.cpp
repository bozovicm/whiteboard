#include "PolygonItem.hpp"
#include "PolygonDraft.hpp"
#include <QPainter>

PolygonItem::PolygonItem(QUuid elementId, const PolygonData& data)
    : DrawableItem(elementId), _data(data) {}

PolygonItem::PolygonItem(const PolygonData& data)
    : _data(data) {}

QRectF PolygonItem::boundingRect() const {
    if (_data.points.isEmpty()) {
        return QRectF();
    }
    QRectF rect = QPolygonF(_data.points).boundingRect();
    qreal margin = _data.strokeWidth / 2.0 + 2.0;
    return rect.adjusted(-margin, -margin, margin, margin);
}

void PolygonItem::sync(const DrawableData& data) {
    if (const auto* polygonData = std::get_if<PolygonData>(&data)) {
        prepareGeometryChange();
        _data = *polygonData;
        update();
    } else {
        Q_ASSERT(false);
    }
}

DrawableData PolygonItem::getData() const {
    return _data;
}

DrawableDraft* PolygonItem::getDraft() const {
    return new PolygonDraft(_elementId, _data);
}

void PolygonItem::paint(
    QPainter* painter,
    const QStyleOptionGraphicsItem* option,
    QWidget*){

    if (option->state & QStyle::State_Selected) {
        QPen penSelect;
        penSelect.setStyle(Qt::DashLine);
        penSelect.setColor(Qt::blue);
        penSelect.setWidthF(2);
        painter->drawRect(boundingRect());
    }
    painter->setRenderHint(QPainter::Antialiasing, true);
    QPen pen(_data.strokeColor);
    pen.setWidthF(_data.strokeWidth);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    painter->setPen(pen);
    painter->setBrush(_data.fillColor);
    if (!_data.points.isEmpty()) {
        QPolygonF polygon(_data.points);
        painter->drawPolygon(polygon);
    }
}