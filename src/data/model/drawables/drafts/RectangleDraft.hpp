#pragma once
#include "DrawableDraft.hpp"
#include "DrawableData.hpp"
#include <QRectF>

class RectangleDraft final : public DrawableDraft {
public:
    RectangleDraft(const QPointF& startPos);
    RectangleDraft(QUuid elementId, const RectangleData& data);
    void setStyle(const QColor& color, qreal thickness); // boja i debljina ivice
    void update(const QPointF& scenePos) override;
    const RectangleData& data() const { return _data; }
    DrawableElement toElement() const override;
    void updateRect(const QRectF& rect);
    void move(const QPointF& delta) override;
    void setColor(const QColor& color) override;
    void setThickness(const qreal thickness) override;
    void resize(QTransform t, DrawableData data) override;



private:
    RectangleData _data;
};

