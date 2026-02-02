#include "CircleTool.hpp"
#include "AddItemOperation.hpp"
#include "AddItemRequestModel.hpp"
#include "Controller.hpp"
#include "Request.hpp"
#include <QGraphicsSceneMouseEvent>
#include "ToolManager.hpp"
#include "AddItemResponse.hpp"

void CircleTool::onMousePress(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene) {
    _centerPos = event->scenePos();

    _draft = std::make_unique<CircleDraft>(_centerPos);
    _item = new CircleItem(_draft->elementId(), _draft->data());

    auto manager = ToolManager::instance();
    _draft->setStyle(manager->lineColor(), manager->lineThickness());

    // AddItemOperation* op = new AddItemOperation(_pendingOpId, scene->pageIdx(), _item);
    // scene->addOperation(op);
    auto* op = scene->operationManager().create<AddItemOperation>(scene, scene->pageIdx(), _item);
    _pendingOpId = op->id;
}

void CircleTool::onMouseMove(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene) {

    if (!_draft || !_item) return;

    QPointF scenePos = event->scenePos();
    QRectF pageRect = scene->pageRect();
    QPointF fixedCenter = scenePos;
    fixedCenter.setX(qBound(pageRect.left(), fixedCenter.x(), pageRect.right()));
    fixedCenter.setY(qBound(pageRect.top(), fixedCenter.y(), pageRect.bottom()));

    _draft->update(fixedCenter);

    CircleData data = _draft->data();
    qreal halfStroke = data.strokeWidth * 0.5;
    qreal maxRadius = std::min(
        std::min(data.center.x() - pageRect.left(), pageRect.right() - data.center.x()),
        std::min(data.center.y() - pageRect.top(), pageRect.bottom() - data.center.y())
    );
    maxRadius = std::max<qreal>(0.0, maxRadius - halfStroke);
    if (data.radius > maxRadius) data.radius = maxRadius;

    if (auto* op = scene->operationManager().get(_pendingOpId))
        op->update(_draft->elementId(), data);
}

void CircleTool::onMouseRelease(
    QGraphicsSceneMouseEvent*,
    PageScene* scene) {

    if (!_draft) return;

    if (_draft->data().radius > 2.0) {
        AddItemRequestModel request(
            scene->pageIdx(),
            _draft->toElement()
            );

        scene->controller().addElement(
            Request<AddItemRequestModel>(_pendingOpId, request)
            );
    } else {
        AddItemResponse response(_pendingOpId, scene->pageIdx(), false, _draft->toElement());
        scene->receiveAddItemResponse(response);
        _item = nullptr;
    }

    _draft.reset();
}
