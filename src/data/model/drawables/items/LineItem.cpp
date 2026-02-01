#include "LineItem.hpp"
#include "LineDraft.hpp"
#include "QPainterPath"

LineItem::LineItem(QUuid elementId, const LineData& data)
    : DrawableItem(elementId), _data(data) {
    rebuildPath();
}
LineItem::LineItem(const LineData& data)
    : _data(data) {
    rebuildPath();
}

QRectF LineItem::boundingRect() const {
    QRectF rect = _path.boundingRect();

    //Bez ovoga ostaju tragovi
    qreal margin = _data.thickness;
    return rect.adjusted(-margin, -margin, margin, margin);
}
void LineItem::sync(const DrawableData& data) {
    if (const auto* lineData = std::get_if<LineData>(&data)) {
    prepareGeometryChange();

    _data = *lineData;
    rebuildPath();
    update();
    }
}

void LineItem::rebuildPath() {
    _path = QPainterPath();

    _path.moveTo(_data.start);
    _path.lineTo(_data.end);
}

void LineItem::paint(
    QPainter *painter,
    const QStyleOptionGraphicsItem *option,
    QWidget *widget) {


    if (option->state & QStyle::State_Selected) {
        QPen penSelect;

        penSelect.setStyle(Qt::DashLine);
        penSelect.setColor(Qt::blue);
        penSelect.setWidthF(2);
        //painter->setPen(penSelect);
        painter->drawRect(boundingRect());
    }

    QPen pen(_data.color, _data.thickness);
    painter->setPen(pen);
    painter->drawPath(_path);
}

QPainterPath LineItem::shape() const {
    QPainterPathStroker stroker;
    stroker.setWidth(_data.thickness + 4);
    return stroker.createStroke(_path);
}

DrawableData LineItem::getData()const{
    return _data;
}
DrawableDraft* LineItem::getDraft() const {
    return new LineDraft(_elementId, _data);
}

//void LineItem::move(const QPointF& delta) {

//}
