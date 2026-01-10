#pragma once

#include "Tool.hpp"
#include <QSet>

class DrawableItem;

class EraserTool final : public Tool {
private:
    QSet<DrawableItem*> _hoveredItems;
    qreal _eraserSize = 10.0;

public:
    explicit EraserTool(QObject* parent = nullptr) : Tool(parent) {}
    ~EraserTool() override = default;
    qreal eraserSize() const { return _eraserSize; }


    void setEraserSize(qreal size) { _eraserSize = size; }

    void onMousePress(QGraphicsSceneMouseEvent* event,
                      PageScene* scene) override;
    void onMouseMove(QGraphicsSceneMouseEvent* event,
                     PageScene* scene) override;
    void onMouseRelease(QGraphicsSceneMouseEvent* event,
                        PageScene* scene) override;

private:
    DrawableItem* itemAt(PageScene* scene, const QPointF& pos);
};
