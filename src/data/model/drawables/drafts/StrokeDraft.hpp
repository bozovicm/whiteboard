#pragma once

#include "DrawableDraft.hpp"
#include "StrokeItem.hpp"

class StrokeDraft final: public DrawableDraft {
private:
    QVector<QPointF> _points;
    QColor _color;
    qreal _thickness;
    const qreal _minDistance = 1.0;

public:
    StrokeDraft(QColor color, qreal thickness, qreal minDistance = 1.0);
    StrokeDraft(QUuid elementId, const StrokeData& data);
    void update(const QPointF &scenePos) override;
    StrokeData data() const;
    DrawableElement toElement() const override;
    void move(const QPointF& delta) override;
    void setColor(const QColor& color) override;
    void setThickness(const qreal thickness) override;
    void resize(QTransform t, DrawableData data) override;


};
