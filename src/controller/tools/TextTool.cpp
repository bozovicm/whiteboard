#include "TextTool.hpp"
#include "TextItem.hpp"
#include "AddItemOperation.hpp"
#include "Controller.hpp"
#include "Request.hpp"
#include "AddItemRequestModel.hpp"

void TextTool::onMousePress(QGraphicsSceneMouseEvent* event, PageScene* scene) {
    if (_draft) return;

    _pendingOpId = QUuid::createUuid();

    _draft = std::make_unique<TextDraft>(
        event->scenePos(),
        _font,
        _color
        );

    _item = new TextItem(_draft->data());

    scene->addOperation(
        new AddItemOperation(_pendingOpId, scene->pageIdx(), _item)
        );
}

void TextTool::onMouseMove(QGraphicsSceneMouseEvent*, PageScene*) {
    // Text ne reaguje na mouse move
}

void TextTool::onMouseRelease(QGraphicsSceneMouseEvent*, PageScene*) {
    // fokus ostaje dok korisnik kuca
}

void TextTool::onTextInput(const QString& text) {
    if (!_draft) return;
    _draft->append(text);
}

void TextTool::onBackspace() {
    if (!_draft) return;
    _draft->backspace();
}
