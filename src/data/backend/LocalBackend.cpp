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
#include "EditPageCmd.hpp"

void LocalBackend::addElement(const Request<AddItemRequestModel>& request) {
    auto* doc = Document::instance();
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto element = requestModel.element;
    if (!doc->pageExists(pageIdx)) {
        QString msg = QString("page %1 doesn't exist").arg(pageIdx);
        ErrorResponse response(request.pendingOpId(), -1, msg);
        emit doc->sendErrorResponse(response);
        return;
    }
    if (doc->elementExists(pageIdx, element.id)) {
        QString msg = QString("element " + element.id.toString() + " on page %1 already exists").arg(pageIdx);
        ErrorResponse response(request.pendingOpId(), pageIdx, msg);
        emit doc->sendErrorResponse(response);
        return;
    }
    doc->history.push(new AddElementCmd(request.pendingOpId(), pageIdx, element));
}
void LocalBackend::addPage(const Request<AddPageRequestModel>& request) {
    auto* doc = Document::instance();
    auto requestModel = request.payload();
    auto* newPage = new Page(requestModel.pageIdx, requestModel.size, requestModel.theme);
    auto* cmd = new AddPageCmd(request.pendingOpId(), newPage);
    doc->history.push(cmd);
}
void LocalBackend::removeElement(const Request<RemoveItemRequestModel> &request) {
    auto* doc = Document::instance();
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto elementId = requestModel.elementId;
    if (!doc->pageExists(pageIdx)) {
        QString msg = QString("page %1 doesn't exist").arg(pageIdx);
        ErrorResponse response(request.pendingOpId(), -1, msg);
        emit doc->sendErrorResponse(response);
        return;
    }

    if (auto el = doc->getElement(pageIdx, elementId)) {
        doc->history.push(new RemoveElementCmd(request.pendingOpId(), pageIdx, el.value()));
    }
    else {
        QString msg = QString("element " + elementId.toString( )+ " on page %1 doesn't exist").arg(pageIdx);
        ErrorResponse response(request.pendingOpId(), pageIdx, msg);
        emit doc->sendErrorResponse(response);
        return;
    }
}
void LocalBackend::removePage(const Request<RemovePageRequestModel> &request) {
    auto* doc = Document::instance();
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    if (!doc->pageExists(pageIdx)) {
        QString msg = QString("page %1 doesn't exist").arg(pageIdx);
        ErrorResponse response(request.pendingOpId(), -1, msg);
        emit doc->sendErrorResponse(response);
        return;
    }
    auto page = doc->getPage(pageIdx);
    doc->history.push(new RemovePageCmd(request.pendingOpId(), page));
}
void LocalBackend::editPage(const Request<EditPageRequestModel> &request) {
    auto* doc = Document::instance();
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    if (!doc->pageExists(pageIdx)) {
        QString msg = QString("page %1 doesn't exist").arg(pageIdx);
        ErrorResponse response(request.pendingOpId(), -1, msg);
        emit doc->sendErrorResponse(response);
        return;
    }
    auto page = doc->getPage(pageIdx);
    doc->history.push(new EditPageCmd(
        request.pendingOpId(), pageIdx, page->size(), requestModel.size, page->theme(), requestModel.theme));
}

void LocalBackend::editElement(const Request<EditItemRequestModel>& request) {
    auto* doc = Document::instance();
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto elementId = requestModel.elementId;
    auto newElement = requestModel.newElement;
    if (!doc->pageExists(pageIdx)) {
        QString msg = QString("page %1 doesn't exist").arg(pageIdx);
        ErrorResponse response(request.pendingOpId(), -1, msg);
        emit doc->sendErrorResponse(response);
        return;
    }

    if (auto el = doc->getElement(pageIdx, elementId)) {
        doc->history.push(
            new EditElementCmd(request.pendingOpId(), pageIdx, el.value(), newElement));
    }
    else {
        QString msg = QString("element " + elementId.toString() + " on page %1 doesn't exist").arg(pageIdx);
        ErrorResponse response(request.pendingOpId(), pageIdx, msg);
        emit doc->sendErrorResponse(response);
        return;
    }
}

void LocalBackend::undo() {
    Document::instance()->history.undo();
}
void LocalBackend::redo() {
    Document::instance()->history.redo();
}
