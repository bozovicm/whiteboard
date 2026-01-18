#pragma once

#include <QUndoCommand>
#include "Document.hpp"

class RemovePageCmd: public QUndoCommand {
private:
    QUuid _pendingOpId;
    Page* _page;

public:
    RemovePageCmd(QUuid pendingOpId, Page* page)
        : _pendingOpId(pendingOpId), _page(page) {}

    void redo() override {
        Document::instance()->removePage(_pendingOpId, _page->id());
    }

    void undo() override {
        Document::instance()->addPage(QUuid(), _page);
    }
};
