#pragma once

#include "DrawableData.hpp"
#include "DrawableItem.hpp"

class LineItem final: public DrawableItem {
private:
    LineData _data;
    QPainterPath _path;
    void rebuildPath();

public:
    explicit LineItem(QUuid elementId, const LineData& data);
    explicit LineItem(const LineData& data);
    QRectF boundingRect() const override;
    //void sync(const LineData& data);
    void paint(
        QPainter *painter,
        const QStyleOptionGraphicsItem *option,
        QWidget *widget) override;

    //DrawableData getData() const override;
    //QPainterPath shape() const override;

    void sync(const DrawableData& data)override;//promena
    DrawableData getData() const override;
    DrawableDraft* getDraft() const override;
    QPainterPath shape() const override;
    //void move(const QPointF& delta) override;
};
