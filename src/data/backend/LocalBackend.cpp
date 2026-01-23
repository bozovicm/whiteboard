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
#include "RemoveElementCmd.hpp"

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
