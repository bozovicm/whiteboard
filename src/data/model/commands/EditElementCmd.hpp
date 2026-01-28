#pragma once

#include <QUndoCommand>
#include "DrawableElement.hpp"
#include "Document.hpp"

class EditElementCmd: public QUndoCommand {
private:
    QUuid _pendingOpId;
    qint32 _pageIdx;
    DrawableElement _original;
    DrawableElement _modified;

public:
    EditElementCmd(QUuid pendingOpId, qint32 pageIdx,
        DrawableElement original, DrawableElement modified)
        : _pendingOpId(pendingOpId), _pageIdx(pageIdx),
          _original(original), _modified(modified) {}

    void redo() override {
        Document::instance()->editElement(_pendingOpId, _pageIdx, _original.id, _modified);
    }

    void undo() override {
        Document::instance()->editElement(QUuid(), _pageIdx, _original.id, _original);
    }
};
