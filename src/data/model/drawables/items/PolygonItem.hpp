#pragma once

#include "DrawableItem.hpp"

class PolygonItem final : public DrawableItem {
public:
    PolygonItem(QUuid elementId, const PolygonData& data);
    PolygonItem(const PolygonData& data);
    QRectF boundingRect() const override;
    void paint(QPainter*, const QStyleOptionGraphicsItem*, QWidget*) override;
    void sync(const DrawableData& data) override;
    DrawableData getData() const override;
    DrawableDraft* getDraft() const override;

private:
    PolygonData _data;
};