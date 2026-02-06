#pragma once

#include "Tool.hpp"
#include "DrawableData.hpp"
#include "DrawableDraft.hpp"


class DrawableElement;

class SelectTool final : public Tool {
private:
    DrawableItem* _selected = nullptr;
    DrawableElement* _element = nullptr;
    QPointF _lastPos;
    QPointF _pressPos;
    QPointF _originalItemPos;
    bool _selecting = false;
    PageScene* _scene = nullptr;


    enum class Mode {
        Idle,
        Selecting,
        Moving,
        Resizing
    };

    Mode _mode = Mode::Idle;
    bool _resizing = false;

    QList<DrawableItem*> _items;
    QHash<QUuid, DrawableDraft*> _drafts;
    QHash<DrawableItem*, QPointF> _startPositions;
    QHash<DrawableItem*, QTransform> _startTransforms;
    QHash<QUuid, DrawableData> _originalData;

    QPointF _pressScenePos;
    QPointF _lastScenePos;

    QRectF _origBounds;
    QRectF _currentBounds;

    enum class ResizeHandle {
        None,
        TopLeft, TopRight,
        BottomLeft, BottomRight
    };

    ResizeHandle _activeHandle = ResizeHandle::None;

    QTransform resizeTransform(
        const QRectF& from,
        const QRectF& /*to*/,
        const QPointF& /*pivot*/,
        const QPointF& mouse) const;
    ResizeHandle hitTestHandle(const QRectF& bounds, const QPointF& scenePos) const;
    QRectF selectionBounds(PageScene* scene) const;


public:
    void onMousePress(QGraphicsSceneMouseEvent* event, PageScene* scene) override;
    void onMouseMove(QGraphicsSceneMouseEvent* event, PageScene* scene) override;
    void onMouseRelease(QGraphicsSceneMouseEvent* event, PageScene* scene) override;
    ~SelectTool();

};
