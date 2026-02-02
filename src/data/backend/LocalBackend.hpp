#pragma once

#include "Backend.hpp"
#include "Document.hpp"
#include "AddItemRequestModel.hpp"
#include "AddPageRequestModel.hpp"
#include "Request.hpp"

class LocalBackend: public Backend {
public:
    LocalBackend() = default;
    ~LocalBackend() = default;

    void undo() override;
    void redo() override;

    void addElement(const Request<AddItemRequestModel>& request) override;
    void editElement(const Request<EditItemRequestModel>& request) override;
    void removeElement(const Request<RemoveItemRequestModel>& request) override;
    void addPage(const Request<AddPageRequestModel>& request) override;
    void removePage(const Request<RemovePageRequestModel>& request) override;
    void editPage(const Request<EditPageRequestModel> &request) override;
};
