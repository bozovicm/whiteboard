#pragma once

#include "Operation.hpp"
#include "View.hpp"
#include "PageScene.hpp"

class RemovePageOperation: public Operation<View> {
public:
    PageScene* scene;

    RemovePageOperation(QUuid pendingOpId, PageScene* scene)
        : Operation(pendingOpId), scene(scene) {}

    void update(QUuid elementId, const DrawableData &data) override {}

    void commit(View* view) override {
        if (scene->pageIdx() - 1 >= 0) {
            view->setCurrentPage(scene->pageIdx() - 1);
            view->removePage(scene->pageIdx());
        }
        else {
            /* TODO */
        }
    }
    void rollback(View* view) override {
        view->addPage(scene);
        view->setCurrentPage(scene->pageIdx());
    }
};
