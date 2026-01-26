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
void Controller::removeElement(const Request<RemoveItemRequestModel>& request) {
    auto& backend = BackendManager::instance()->backend();
    backend.removeElement(request);
}
void Controller::removePage(const Request<RemovePageRequestModel>& request) {
    auto& backend = BackendManager::instance()->backend();
    backend.removePage(request);
}
void Controller::moveElement(const Request<MoveItemRequestModel>& request) {
    auto& backend = BackendManager::instance()->backend();
    backend.moveElement(request);
}
void Controller::editElement(const Request<EditItemRequestModel>& request) {
    auto& backend = BackendManager::instance()->backend();
    backend.editElement(request);
}

void Controller::undo() {
    auto& backend = BackendManager::instance()->backend();
    backend.undo();
}
void Controller::redo() {
    auto& backend = BackendManager::instance()->backend();
    backend.redo();
}
