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
#include "RemoveElementsCmd.hpp"

void LocalBackend::addElement(const Request<AddItemRequestModel>& request) {
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto element = requestModel.element;
    Document::instance()->history.push(new AddElementCmd(request.pendingOpId(), pageIdx, element));
}
void LocalBackend::addPage(const Request<AddPageRequestModel>& request) {
    auto newPage = new Page();
    newPage->id(Document::instance()->size());
    Document::instance()->history.push(new AddPageCmd(request.pendingOpId(), newPage));
}
void LocalBackend::removeElements(const Request<RemoveItemsRequestModel> &request) {
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto listIds = requestModel.listIds;
    QVector<DrawableElement> elements;
    for (auto id: listIds) {
        if (auto el = Document::instance()->getElement(pageIdx, id)) {
            elements.push_back(el.value());
        }
    }
    Document::instance()->history.push(new RemoveElementsCmd(request.pendingOpId(), pageIdx, elements));
}
