#ifndef MOVETOOL_HPP
#define MOVETOOL_HPP


#include "Tool.hpp"
#include "DrawableDraft.hpp"

class DrawableItem;
class DrawableElement;

class MoveTool final : public Tool {
private:

    QList<DrawableItem*> _items;
    QHash<QUuid, DrawableDraft*> _drafts;
    //QList<DrawableDraft*> _drafts;
    QHash<DrawableItem*, QPointF> _startPositions;
    QPointF _lastPos;
    QPointF _pressPos;
    QPointF _originalItemPos;
    QPointF _lastScenePos;
    //QUuid _pendingOpId;

public:
    void onMousePress(QGraphicsSceneMouseEvent* event, PageScene* scene) override;
    void onMouseMove(QGraphicsSceneMouseEvent* event, PageScene* scene) override;
    void onMouseRelease(QGraphicsSceneMouseEvent* event, PageScene* scene) override;
};


#endif // MOVETOOL_HPP
