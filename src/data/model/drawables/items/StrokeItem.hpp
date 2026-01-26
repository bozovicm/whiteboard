#pragma once

#include "DrawableData.hpp"
#include "DrawableItem.hpp"

class StrokeItem final: public DrawableItem {
private:
    StrokeData _data;
    QPainterPath _path;
    QRectF _cachedBoundingRect;

    mutable QPainterPath _strokedShapeCache;
    mutable bool _shapeModified = true; // samo kad se promeni

    void rebuildPath();
    void growBoundingRect(const QPointF& pt);
public:
    explicit StrokeItem(QUuid elementId, const StrokeData& data);
    explicit StrokeItem(const StrokeData& data);

    QRectF boundingRect() const override;
    void sync(const DrawableData& data)override;//promena
    DrawableData getData() const override;
    QPainterPath shape() const override;
    void paint(
        QPainter *painter,
        const QStyleOptionGraphicsItem *option,
        QWidget *widget) override;
    DrawableDraft* getDraft() const override;
};
