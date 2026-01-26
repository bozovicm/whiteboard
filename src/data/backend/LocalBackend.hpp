#pragma once

#include "Backend.hpp"
#include "Document.hpp"
#include "AddItemRequestModel.hpp"
#include "AddPageRequestModel.hpp"
#include "Request.hpp"

class LocalBackend: public Backend {
private:
    DrawableElement* convertToElement(DrawableItem *item);
    DrawableItem* convertToItem(DrawableElement *element);
public:
    LocalBackend() = default;
    ~LocalBackend() = default;

    void undo() override;
    void redo() override;

    void addElement(const Request<AddItemRequestModel>& request) override;
    void addPage(const Request<AddPageRequestModel>& request) override;
    void removeElement(const Request<RemoveItemRequestModel>& request) override;
    void removePage(const Request<RemovePageRequestModel>& request) override;
    void moveElement(const Request<MoveItemRequestModel>& request) override;
    void editElement(const Request<EditItemRequestModel>& request) override;
};
