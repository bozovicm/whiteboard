#include "RectangleItem.hpp"
#include "RectangleDraft.hpp"

RectangleItem::RectangleItem(const RectangleData& data)
    : _data(data) {}
QRectF RectangleItem::boundingRect() const {
    return _data.rect;
}
void RectangleItem::sync(const DrawableData& data) {
    if (const auto* rectData = std::get_if<RectangleData>(&data)) {
        _data = *rectData;
        prepareGeometryChange();
        update();
    }
    else {
        Q_ASSERT(false);
    }
}
DrawableData RectangleItem::getData() const {
    return _data;
}
void RectangleItem::paint(
    QPainter *painter,
    const QStyleOptionGraphicsItem *option,
    QWidget *widget) {
    QPen pen(_data.strokeColor, _data.strokeThickness);
    painter->setPen(pen);
    painter->setBrush(_data.fillColor);
    painter->drawRect(_data.rect);
}
