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
    auto* doc = Document::instance();
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto element = requestModel.element;
    if (!doc->pageExists(pageIdx)) {
        QString msg("page " + QString(QChar(pageIdx)) + " doesn't exist");
        ErrorResponse response(request.pendingOpId(), -1, msg);
        emit sendErrorResponse(response);
        return;
    }
    if (doc->elementExists(pageIdx, element.id)) {
        QString msg("element " + element.id.toString( )+ " on page " + QString(QChar(pageIdx)) + " already exists");
        ErrorResponse response(request.pendingOpId(), pageIdx, msg);
        emit sendErrorResponse(response);
        return;
    }
    doc->history.push(new AddElementCmd(request.pendingOpId(), pageIdx, element));
}
void LocalBackend::addPage(const Request<AddPageRequestModel>& request) {
    auto* doc = Document::instance();
    auto requestModel = request.payload();
    auto newPage = new Page(requestModel.pageIdx, requestModel.size, requestModel.theme);
    if (!doc->pageExists(pageIdx)) {
        QString msg("page " + QString(QChar(pageIdx)) + " already exists");
        ErrorResponse response(request.pendingOpId(), -1, msg);
        emit sendErrorResponse(response);
        return;
    }
    doc->history.push(new AddPageCmd(request.pendingOpId(), newPage));
}
void LocalBackend::removeElement(const Request<RemoveItemRequestModel> &request) {
    auto* doc = Document::instance();
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto elementId = requestModel.elementId;
    if (!doc->pageExists(pageIdx)) {
        QString msg("page " + QString(QChar(pageIdx)) + " doesn't exist");
        ErrorResponse response(request.pendingOpId(), -1, msg);
        emit sendErrorResponse(response);
        return;
    }

    if (auto el = doc->getElement(pageIdx, elementId)) {
        doc->history.push(new RemoveElementCmd(request.pendingOpId(), pageIdx, el.value()));
    }
    else {
        QString msg("element " + element.id.toString( )+ " on page " + QString(QChar(pageIdx)) + " doesn't exist");
        ErrorResponse response(request.pendingOpId(), pageIdx, msg);
        emit sendErrorResponse(response);
        return;
    }
}
void LocalBackend::removePage(const Request<RemovePageRequestModel> &request) {
    auto* doc = Document::instance();
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    if (!doc->pageExists(pageIdx)) {
        QString msg("page " + QString(QChar(pageIdx)) + " doesn't exist");
        ErrorResponse response(request.pendingOpId(), -1, msg);
        emit sendErrorResponse(response);
        return;
    }
    auto page = doc->getPage(pageIdx);
    doc->history.push(new RemovePageCmd(request.pendingOpId(), page));
}

void LocalBackend::editElement(const Request<EditItemRequestModel>& request) {
    auto* doc = Document::instance();
    auto requestModel = request.payload();
    auto pageIdx = requestModel.pageIdx;
    auto elementId = requestModel.elementId;
    auto newElement = requestModel.newElement;
    if (!doc->pageExists(pageIdx)) {
        QString msg("page " + QString(QChar(pageIdx)) + " doesn't exist");
        ErrorResponse response(request.pendingOpId() -1, msg);
        emit sendErrorResponse(response);
        return;
    }

    if (auto el = doc->getElement(pageIdx, elementId)) {
        doc->history.push(
            new EditElementCmd(request.pendingOpId(), pageIdx, el.value(), newElement));
    }
    else {
        QString msg("element " + element.id.toString( )+ " on page " + QString(QChar(pageIdx)) + " doesn't exist");
        ErrorResponse response(request.pendingOpId(), pageIdx, msg);
        emit sendErrorResponse(response);
        return;
    }
}

void LocalBackend::undo() {
    Document::instance()->history.undo();
}
void LocalBackend::redo() {
    Document::instance()->history.redo();
}
