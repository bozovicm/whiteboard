#pragma once
#include "DrawableItem.hpp"

class RectangleItem final : public DrawableItem {
public:
    RectangleItem(QUuid elementId, const RectangleData& data);
    RectangleItem(const RectangleData& data);

    QRectF boundingRect() const override;
    void paint(QPainter*, const QStyleOptionGraphicsItem*, QWidget*) override;

    void sync(const DrawableData& data) override;
    DrawableData getData() const override;
    DrawableDraft* getDraft() const override;

private:
    RectangleData _data;
};
