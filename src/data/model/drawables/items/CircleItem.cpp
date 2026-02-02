#include "CircleItem.hpp"
#include "CircleDraft.hpp"
#include <QPainter>

CircleItem::CircleItem(QUuid elementId, const CircleData& data)
    : DrawableItem(elementId), _data(data) {}

CircleItem::CircleItem(const CircleData& data)
    : _data(data) {}

QRectF CircleItem::boundingRect() const {
    qreal margin = _data.strokeWidth / 2.0 + 2.0;
    return QRectF(_data.center.x() - _data.radius - margin,
                   _data.center.y() - _data.radius - margin,
                   2 * (_data.radius + margin),
                   2 * (_data.radius + margin));
}

void CircleItem::sync(const DrawableData& data) {
    if (const auto* circleData = std::get_if<CircleData>(&data)) {
        prepareGeometryChange();
        _data = *circleData;
        update();
    } else {
        Q_ASSERT(false);
    }
}

DrawableData CircleItem::getData() const {
    return _data;
}

DrawableDraft* CircleItem::getDraft() const {
    return new CircleDraft(_elementId, _data);
}

void CircleItem::paint(
    QPainter* painter,
    const QStyleOptionGraphicsItem* option,
    QWidget*) {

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
    painter->drawEllipse(_data.center, _data.radius, _data.radius);
}
