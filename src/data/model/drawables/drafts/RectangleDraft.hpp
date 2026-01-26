#pragma once
#include "DrawableDraft.hpp"
#include "DrawableData.hpp"
#include <QRectF>

class RectangleDraft final : public DrawableDraft {
public:
    RectangleDraft(const QPointF& startPos);
    RectangleDraft(const RectangleData& data);
    void setStyle(const QColor& color, qreal thickness); // boja i debljina ivice
    void update(const QPointF& scenePos) override;
    const RectangleData& data() const { return _data; }
    DrawableElement toElement() const override;
    void updateRect(const QRectF& rect);


private:
    RectangleData _data;
};

