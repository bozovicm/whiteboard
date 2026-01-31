#pragma once

#include "DrawableItem.hpp"
#include "DrawableData.hpp"

class CircleItem final : public DrawableItem {
 public:
    CircleItem(QUuid elementId, const CircleData& data);
    CircleItem(const CircleData& data);

    QRectF boundingRect() const override;
    void paint(QPainter*, const QStyleOptionGraphicsItem*, QWidget*) override;

    void sync(const DrawableData& data) override;
    DrawableData getData() const override;
    DrawableDraft* getDraft() const override;

 private:
    CircleData _data;
};
