#pragma once

#include "DrawableData.hpp"
#include "DrawableItem.hpp"

class LineItem final: public DrawableItem {
private:
    LineData _data;
    QPainterPath _path;
    void rebuildPath();

public:
    explicit LineItem(const LineData& data);
    QRectF boundingRect() const override;
    void sync(LineData data);
    void paint(
        QPainter *painter,
        const QStyleOptionGraphicsItem *option,
        QWidget *widget) override;
};
