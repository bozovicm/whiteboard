#pragma once

#include <QPair>
#include <QtTypes>

#include "Request.hpp"
#include "DrawableItem.hpp"
#include "BackendManager.hpp"
#include "Backend.hpp"
#include "AddItemRequestModel.hpp"
#include "AddPageRequestModel.hpp"
#include "RemoveItemRequestModel.hpp"
#include "RemovePageRequestModel.hpp"
#include "MoveItemRequestModel.hpp"
#include "EditItemRequestModel.hpp"

class AddItemRequestModel;
class AddPageRequestModel;
/**
 * @brief The Controller class
 * kontroler klasa prenosi zahteve od UI do Backend-a.
 * u svojoj najosnovnijoj formi, metode koje postoje
 * u Backend-u moraju da postoje i ovde, preferabilno istog
 * imena da bi se znalo tacno koja kojoj odgovara.
 * naravno, ako LocalBackend ima neke svoje privatne metode,
 * one ne treba da postoje ovde i obrnuto.
 * ja ocekujem da ce ovde da bude samo jednostavno prenosenje
 * podataka; logika se radi u LocalBackend.
 */
class Controller {
public:
    Controller() = default;
    ~Controller() = default;

    void undo();
    void redo();

    void addElement(const Request<AddItemRequestModel>& request);
    void removeElement(const Request<RemoveItemRequestModel>& request);
    void addPage(const Request<AddPageRequestModel>& request);
    void removePage(const Request<RemovePageRequestModel>& request);
    void moveElement(const Request<MoveItemRequestModel>& request);
    void editElement(const Request<EditItemRequestModel>& request);
};
