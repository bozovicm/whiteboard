#include "TextTool.hpp"
#include "TextItem.hpp"
#include "AddItemOperation.hpp"
#include "Controller.hpp"
#include "Request.hpp"
#include "AddItemRequestModel.hpp"

void TextTool::onMousePress(QGraphicsSceneMouseEvent* event, PageScene* scene) {
    for (auto* item : scene->items(event->scenePos())) {
        if (auto* textItem = dynamic_cast<TextItem*>(item)) {
            // Dobijamo DrawableData iz TextItem-a
            DrawableData drawable = textItem->getData();

            // Probamo da uzmemo TextData iz varijante
            if (auto* textData = std::get_if<TextData>(&drawable)) {
                _draft = std::make_unique<TextDraft>(
                    textData->rect.topLeft(),
                    textData->font,
                    textData->color
                    );
                _item = textItem;
                _pendingOpId = QUuid::createUuid();
                return; // nastavljamo kucanje
            }
        }
    }

    // Novi draft ako ne kliknemo na postojeći TextItem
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

    if (!_item) {
        _item = new TextItem(_draft->data());
        scene->addOperation(new AddItemOperation(_pendingOpId, scene->pageIdx(), _item));
    } else {
        _item->sync(_draft->data());
    }
}

void TextTool::onBackspace() {
    if (!_draft) return;
    _draft->backspace();
    if (_item) _item->sync(_draft->data());
}
