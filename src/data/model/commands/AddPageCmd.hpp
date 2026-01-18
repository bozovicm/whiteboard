#pragma once

#include <QUndoCommand>
#include "Document.hpp"

class AddPageCmd: public QUndoCommand {
private:
    QUuid _pendingOpId;
    Page* _page;

public:
    AddPageCmd(QUuid pendingOpId, Page* page)
        : _pendingOpId(pendingOpId), _page(page) {}

    void redo() override {
        Document::instance()->addPage(_pendingOpId, _page);
    }

    void undo() override {
        Document::instance()->removePage(QUuid(), _page->id());
    }
};
