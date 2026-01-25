#include "Controller.hpp"
#include "BackendManager.hpp"
#include "Backend.hpp"

void Controller::addElement(const Request<AddItemRequestModel>& request) {
    auto& backend = BackendManager::instance()->backend();
    backend.addElement(request);
}
void Controller::addPage(const Request<AddPageRequestModel>& request) {
    auto& backend = BackendManager::instance()->backend();
    backend.addPage(request);
}
void Controller::removeElements(const Request<RemoveItemsRequestModel>& request) {
    auto& backend = BackendManager::instance()->backend();
    backend.removeElements(request);
}
void Controller::moveElement(const Request<MoveItemRequestModel>& request) {
    auto& backend = BackendManager::instance()->backend();
    backend.moveElement(request);
}
void Controller::editElement(const Request<EditItemRequestModel>& request) {
    auto& backend = BackendManager::instance()->backend();
    backend.editElement(request);
}

