#pragma once

#include "RemoveItemRequestModel.hpp"
#include <QtTypes>
#include <QPair>
#include "Logger.hpp"
#include "Request.hpp"
#include "AddItemRequestModel.hpp"
#include "AddPageRequestModel.hpp"
#include "RemovePageRequestModel.hpp"
#include "EditPageRequestModel.hpp"
#include "MoveItemRequestModel.hpp"
#include "EditItemRequestModel.hpp"

class DrawableElement;
class DrawableItem;

class Backend {
protected:
    Logger _logger;
public:
    Backend(): _logger() {}
    virtual ~Backend() = default;

    virtual void undo() = 0;
    virtual void redo() = 0;

    virtual void addElement(const Request<AddItemRequestModel>& request) = 0;
    virtual void addPage(const Request<AddPageRequestModel>& request) = 0;
    virtual void removeElement(const Request<RemoveItemRequestModel>& request) = 0;
    virtual void removePage(const Request<RemovePageRequestModel>& request) = 0;
    virtual void editPage(const Request<EditPageRequestModel>& request) = 0;
    virtual void editElement(const Request<EditItemRequestModel>& request) = 0;
};
