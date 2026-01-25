#pragma once

#include "RemoveItemsRequestModel.hpp"
#include <QtTypes>
#include <QPair>
#include "Request.hpp"
#include "AddItemRequestModel.hpp"
#include "AddPageRequestModel.hpp"
#include "MoveItemRequestModel.hpp"
#include "EditItemRequestModel.hpp"

class DrawableElement;
class DrawableItem;

class Backend {
public:
    virtual ~Backend() = default;

    virtual void addElement(const Request<AddItemRequestModel>& request) = 0;
    virtual void addPage(const Request<AddPageRequestModel>& request) = 0;
    virtual void removeElements(const Request<RemoveItemsRequestModel>& request) = 0;
    virtual void moveElement(const Request<MoveItemRequestModel>& request) = 0;
    virtual void editElement(const Request<EditItemRequestModel>& request) = 0;

};
