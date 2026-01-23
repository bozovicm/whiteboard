#pragma once

#include "DrawableDraft.hpp"

class StrokeDraft final: public DrawableDraft {
private:
    QVector<QPointF> _points;
    QColor _color;
    qreal _thickness;
    const qreal _minDistance = 1.0;
    QUuid _id;

public:
    StrokeDraft(QColor color, qreal thickness, qreal minDistance = 1.0);
    QUuid id() const;
    void update(const QPointF &scenePos) override;
    StrokeData data() const;
    DrawableElement toElement() const override;
};
