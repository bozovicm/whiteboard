#include "LocalBackend.hpp"
#include "Page.hpp"
#include "DrawableElement.hpp"
#include "DrawableItem.hpp"
#include "AddItemRequestModel.hpp"
#include "AddPageRequestModel.hpp"
#include "AddItemOperation.hpp"
#include "AddPageOperation.hpp"
#include "EditItemOperation.hpp"
#include "MoveItemRequestModel.hpp"

void LocalBackend::addElement(const Request<AddItemRequestModel>& request) {
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto element = requestModel.element;
    Document::instance()->addElement(request.pendingOpId(), pageIdx, element);
}
void LocalBackend::addPage(const Request<AddPageRequestModel>& request) {
    auto newPage = new Page();
    newPage->id(Document::instance()->size());
    Document::instance()->addPage(request.pendingOpId(), newPage);
}
void LocalBackend::removeElements(const Request<RemoveItemsRequestModel> &request) {
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto listIds = requestModel.listIds;
    Document::instance()->removeElements(request.pendingOpId(), pageIdx, listIds);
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
    auto newData = requestModel.newData;

    Document::instance()->editElement(request.pendingOpId(), pageIdx, elementId, newData);
}
