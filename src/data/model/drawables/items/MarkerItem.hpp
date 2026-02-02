#pragma once

#include "DrawableItem.hpp"
#include "DrawableData.hpp"

class MarkerItem final : public DrawableItem {
private:
    StrokeData _data;
    QPainterPath _path;
    QRectF _cachedBoundingRect;

    void rebuildPath();
public:
    explicit MarkerItem(QUuid elementId, const StrokeData& data);
    QRectF boundingRect() const override;

    void sync(const DrawableData& data) override;
    DrawableData getData() const override;
    DrawableDraft* getDraft() const override;
    void paint(
        QPainter *painter, 
        const QStyleOptionGraphicsItem *option, 
        QWidget *widget) override;
};
