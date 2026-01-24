#pragma once

#include "Operation.hpp"

class DrawableItem;

class EditItemOperation: public Operation<PageScene> {
public:
    DrawableItem* original;
    DrawableItem* modified;

};
