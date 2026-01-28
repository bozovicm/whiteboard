#pragma once

#include <QUndoCommand>
#include "DrawableElement.hpp"
#include "Document.hpp"

class AddElementCmd: public QUndoCommand {
private:
    QUuid _pendingOpId;
    qint32 _pageIdx;
    DrawableElement _element;

public:
    AddElementCmd(QUuid pendingOpId, qint32 pageIdx, DrawableElement element)
        : _pendingOpId(pendingOpId), _pageIdx(pageIdx), _element(element) {}

    void redo() override {
        Document::instance()->addElement(_pendingOpId, _pageIdx, _element);
    }

    void undo() override {
        Document::instance()->removeElement(QUuid(), _pageIdx, _element.id);
    }
};
