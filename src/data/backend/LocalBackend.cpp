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
#include "EditElementCmd.hpp"
#include "RemoveElementCmd.hpp"
#include "RemovePageRequestModel.hpp"
#include "MoveItemRequestModel.hpp"

void LocalBackend::addElement(const Request<AddItemRequestModel>& request) {
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto element = requestModel.element;
    // provera da li stranica postoji
    // provera da li vec postoji element sa istim id-jem
    Document::instance()->history.push(new AddElementCmd(request.pendingOpId(), pageIdx, element));
}
void LocalBackend::addPage(const Request<AddPageRequestModel>& request) {
    auto requestModel = request.payload();
    auto newPage = new Page(requestModel.pageIdx, requestModel.size, requestModel.theme);
    // provera da li vec postoji stranica sa istim id-jem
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
        _logger.log(LogType::ERR, "element with id " + elementId + " on page " + pageIdx + " doesn't exist");
    }
}
void LocalBackend::removePage(const Request<RemovePageRequestModel> &request) {
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    // provera da li postoji stranica sa tim id-jem
    auto page = Document::instance()->getPage(pageIdx);
    Document::instance()->history.push(new RemovePageCmd(request.pendingOpId(), page));
}

void LocalBackend::editElement(const Request<EditItemRequestModel>& request) {
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto elementId = requestModel.elementId;
    auto newElement = requestModel.newElement;
    // provera stranice takodje
    if (auto el = Document::instance()->getElement(pageIdx, elementId)) {
        Document::instance()->history.push(
            new EditElementCmd(request.pendingOpId(), pageIdx, el.value(), newElement));
    }
    else {
        _logger.log(LogType::ERR, "element with id " + elementId + " on page " + pageIdx + " doesn't exist");
    }
}

void LocalBackend::undo() {
    Document::instance()->history.undo();
}
void LocalBackend::redo() {
    Document::instance()->history.redo();
}
