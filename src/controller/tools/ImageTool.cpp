#include "ImageTool.hpp"
#include "ImageItem.hpp"
#include "Controller.hpp"
#include "Request.hpp"
#include "AddItemOperation.hpp"
#include "AddItemRequestModel.hpp"

void ImageTool::setImagePath(const QString& path) {
    _imagePath = path;
}

void ImageTool::onMousePress(
    QGraphicsSceneMouseEvent *event,
    PageScene* scene) {
    if (_imagePath.isEmpty() || _imagePlaced) return; // dodato _imagePlaced

    _pendingOpId = QUuid::createUuid();
    _startPos = event->scenePos();

    _draft = std::make_unique<ImageDraft>(_imagePath, _startPos);
    _item = new ImageItem(_draft->elementId(), _draft->data());

    auto* op = new AddItemOperation(
        _pendingOpId,
        scene->pageIdx(),
        _item
        );
    scene->addOperation(op);
}

void ImageTool::onMouseMove(
    QGraphicsSceneMouseEvent* event,
    PageScene* scene) {
    if (!_draft || !_item) return;

    QRectF rect(_startPos, event->scenePos());
    rect = rect.normalized();

    _draft->updateRect(rect);
    scene->getOperation(_pendingOpId)->update(_draft->elementId(), _draft->data());
}

void ImageTool::onMouseRelease(
    QGraphicsSceneMouseEvent *event,
    PageScene* scene) {
    if (!_draft) return;

    AddItemRequestModel request(
        scene->pageIdx(),
        _draft->toElement()
        );

    scene->controller().addElement(
        Request<AddItemRequestModel>(_pendingOpId, request)
        );

    _draft.reset();
    _item = nullptr;
    _imagePlaced = true;
}
