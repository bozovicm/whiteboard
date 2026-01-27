#include "LocalBackend.hpp"
#include "Page.hpp"
#include "DrawableElement.hpp"
#include "DrawableItem.hpp"
#include "AddItemRequestModel.hpp"
#include "AddPageRequestModel.hpp"
#include "AddItemOperation.hpp"
#include "AddPageOperation.hpp"
#include "EditItemOperation.hpp"
#include "AddElementCmd.hpp"
#include "AddPageCmd.hpp"
#include "RemovePageCmd.hpp"
#include "RemoveElementCmd.hpp"
#include "RemovePageRequestModel.hpp"
#include "MoveItemRequestModel.hpp"

void LocalBackend::addElement(const Request<AddItemRequestModel>& request) {
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto element = requestModel.element;
    Document::instance()->history.push(new AddElementCmd(request.pendingOpId(), pageIdx, element));
}
void LocalBackend::addPage(const Request<AddPageRequestModel>& request) {
    auto requestModel = request.payload();
    auto newPage = new Page(requestModel.pageIdx, requestModel.size, requestModel.theme);
    Document::instance()->history.push(new AddPageCmd(request.pendingOpId(), newPage));
}
void LocalBackend::removeElement(const Request<RemoveItemRequestModel> &request) {
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto elementId = requestModel.elementId;

    if (auto el = Document::instance()->getElement(pageIdx, elementId)) {
        Document::instance()->history.push(new RemoveElementCmd(request.pendingOpId(), pageIdx, el.value()));
    }
    else {
        qDebug() << "ERROR: element with id " << elementId << " on page " << pageIdx << " doesn't exist";
    }
}
void LocalBackend::removePage(const Request<RemovePageRequestModel> &request) {
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;

    auto page = Document::instance()->getPage(pageIdx);
    Document::instance()->history.push(new RemovePageCmd(request.pendingOpId(), page));
}
void LocalBackend::moveElement(const Request<MoveItemRequestModel>& request) {

    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto elementId = requestModel.elementId;
    auto delta = requestModel.delta;
    Document::instance()->moveElement(request.pendingOpId(), pageIdx, elementId, delta);
}

void LocalBackend::editElement(const Request<EditItemRequestModel>& request) {
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto elementId = requestModel.elementId;
    //auto newData = requestModel.newData;
    auto newElement = requestModel.newElement;

    //Document::instance()->editElement(request.pendingOpId(), pageIdx, elementId, newData);
    Document::instance()->editElement(request.pendingOpId(), pageIdx, elementId, newElement);

}

void LocalBackend::undo() {
    Document::instance()->history.undo();
}
void LocalBackend::redo() {
    Document::instance()->history.redo();
}
