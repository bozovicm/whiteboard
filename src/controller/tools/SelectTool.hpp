#pragma once

#include "Tool.hpp"

class DrawableItem;
class DrawableElement;

class SelectTool final : public Tool {
private:
    DrawableItem* _selected = nullptr;
    DrawableElement* _element = nullptr;
    QPointF _lastPos;
    QPointF _pressPos;
    QPointF _originalItemPos;
    bool _selecting = false;

public:
    void onMousePress(QGraphicsSceneMouseEvent* event, PageScene* scene) override;
    void onMouseMove(QGraphicsSceneMouseEvent* event, PageScene* scene) override;
    void onMouseRelease(QGraphicsSceneMouseEvent* event, PageScene* scene) override;
};
