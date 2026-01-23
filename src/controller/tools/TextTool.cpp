#include "TextTool.hpp"
#include "TextItem.hpp"
#include "AddItemOperation.hpp"
#include "Controller.hpp"
#include "Request.hpp"
#include "AddItemRequestModel.hpp"

void TextTool::onMousePress(QGraphicsSceneMouseEvent* event, PageScene* scene) {

    _pendingOpId = QUuid::createUuid();
    _draft = std::make_unique<TextDraft>(event->scenePos(), _font, _color);
    _item = new TextItem(_draft->data());
    scene->addOperation(new AddItemOperation(_pendingOpId, scene->pageIdx(), _item));
}

void TextTool::onMouseMove(QGraphicsSceneMouseEvent*, PageScene*) {}

void TextTool::onMouseRelease(QGraphicsSceneMouseEvent*, PageScene*) {}

void TextTool::commit(PageScene* scene) {
    if (!_draft) return;
    AddItemRequestModel requestModel(scene->pageIdx(), _draft->toElement());
    Request<AddItemRequestModel> request(_pendingOpId, requestModel);
    scene->controller().addElement(request);

    _draft.reset();
    _item = nullptr;
}

void TextTool::onTextInput(const QString& text, PageScene* scene) {
    if (!_draft) return;

    _draft->append(text);
    _item->sync(_draft->data()); // uvek sinhronizuje novi item
}

void TextTool::onBackspace() {
    if (!_draft) return;

    _draft->backspace();
    _item->sync(_draft->data());
}


void TextTool::onEnter(PageScene* scene) {
    if (!_draft) return;

    _draft->append("\n");
    if (_item) _item->sync(_draft->data());
}




