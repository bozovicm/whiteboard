#include "RectangleItem.hpp"
#include "RectangleDraft.hpp"
#include <QPainter>

RectangleItem::RectangleItem(QUuid elementId, const RectangleData& data)
    : DrawableItem(elementId), _data(data) {}
RectangleItem::RectangleItem(const RectangleData& data)
    : _data(data) {}

QRectF RectangleItem::boundingRect() const {
    qreal margin = _data.strokeWidth / 2.0;
    return _data.rect.adjusted(-margin, -margin, margin, margin); // da ne ostavlja tragove pri menjanju velicine dok se crta
}
void RectangleItem::sync(const DrawableData& data) {
    if (const auto* rectData = std::get_if<RectangleData>(&data)) {
        prepareGeometryChange(); // zamenjen redosled 
        _data = *rectData;
        update();
    }
    else {
        Q_ASSERT(false);
    }
}

DrawableData RectangleItem::getData() const {
    return _data;
}
DrawableDraft* RectangleItem::getDraft() const {
    return new RectangleDraft(_elementId, _data);
}

void RectangleItem::paint(
    QPainter* painter,
    const QStyleOptionGraphicsItem* option,
    QWidget*) {

    if (option->state & QStyle::State_Selected) {
        QPen penSelect;

        penSelect.setStyle(Qt::DashLine);
        penSelect.setColor(Qt::blue);
        penSelect.setWidthF(2);
        //painter->setPen(penSelect);
        painter->drawRect(boundingRect());
    }


    QPen pen(_data.strokeColor);
    pen.setWidthF(_data.strokeWidth);
    pen.setJoinStyle(Qt::MiterJoin); // za debele linije da se lepo povezu uglovi
    painter->setPen(pen);
    painter->setBrush(_data.fillColor); 
    painter->drawRect(_data.rect);
}
