#pragma once

#include "Operation.hpp"
#include "View.hpp"
#include "PageScene.hpp"

class EditPageOperation: public Operation<View> {
public:
    qint32 pageIdx;
    PageSize oldSize;
    PageSize newSize;
    PageTheme oldTheme;
    PageTheme newTheme;

    EditPageOperation(QUuid pendingOpId, qint32 pageIdx,
        PageSize oldSize, PageSize newSize,
        PageTheme oldTheme, PageTheme newTheme)
        : Operation(pendingOpId), pageIdx(pageIdx),
          oldSize(oldSize), newSize(newSize),
          oldTheme(oldTheme), newTheme(newTheme) {}

    void commit(View* view) override {
        view->currentPageScene()->theme(newTheme);
        view->currentPageScene()->size(newSize);
        view->viewport()->update();
    }

    void rollback(View* view) override {
        view->pages()[pageIdx]->theme(oldTheme);
        view->pages()[pageIdx]->size(oldSize);
        view->viewport()->update();
    }

    void update(QUuid elementId, const DrawableData &data) {}
};
