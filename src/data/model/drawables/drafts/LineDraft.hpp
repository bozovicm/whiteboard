#pragma once

#include "DrawableDraft.hpp"

class LineDraft final: public DrawableDraft {
private:
    QVector<QPointF> _points;
    QPointF _start;
    QPointF _end;
    QColor _color;
    qreal _thickness;

public:
    LineDraft(QColor color, qreal thickness);
    LineDraft(QUuid elementId, const LineData& data);
    void update(const QPointF &scenePos) override;
    void begin(const QPointF& start);

    LineData data() const;
    DrawableElement toElement() const override;
    void move(const QPointF& delta) override;
    void setColor(const QColor& color) override;
    void setThickness(const qreal thickness) override;
    void resize(QTransform t, DrawableData data) override;

};
