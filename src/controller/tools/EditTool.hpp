#ifndef EDITTOOL_HPP
#define EDITTOOL_HPP

#include "Tool.hpp"
#include "DrawableData.hpp"
#include <QColor>

class DrawableItem;
class DrawableElement;

class EditTool final : public Tool {
private:
    QRectF _origBounds;
    QRectF _currentBounds;

    QPointF _pressScenePos;
    QPointF _lastScenePos;

    QHash<DrawableItem*, QTransform> _startTransforms;
    QHash<QUuid, DrawableData> _originalData;

    enum class ResizeHandle {
        None,
        TopLeft, TopRight,
        BottomLeft, BottomRight
    };

    ResizeHandle _activeHandle = ResizeHandle::None;
    bool _resizing = false;

    QRectF selectionBounds(PageScene* scene) const;
    ResizeHandle hitTestHandle(const QRectF& bounds, const QPointF& scenePos) const;
    QTransform resizeTransform(
        const QRectF& from,
        const QRectF& to,
        const QPointF& pivot,
        const QPointF& mouse) const;

    DrawableData extractDataFromItem(DrawableItem* item);
    void normalizeItemTransform(DrawableItem* item);

    QList<DrawableItem*> _items;
    QColor _color;
    qreal _width;


public:
    void onMousePress(QGraphicsSceneMouseEvent* event, PageScene* scene) override;
    void onMouseMove(QGraphicsSceneMouseEvent* event, PageScene* scene) override;
    void onMouseRelease(QGraphicsSceneMouseEvent* event, PageScene* scene) override;

    DrawableData changeDrawableDataColor(const DrawableData& data, const QColor& newColor);
    DrawableData changeDrawableDataWidth(const DrawableData& data, const qreal width);
    void changeColor(PageScene* scene);
    void changeWidth(PageScene* scene);

    void setColor(QColor& color) {_color = color;}
    void setWidth(qreal width) {_width = width;}
};




#endif // EDITTOOL_HPP
