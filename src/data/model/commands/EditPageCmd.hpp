#pragma once

#include <QUndoCommand>
#include "Document.hpp"
#include "PageSize.hpp"
#include "PageTheme.hpp"

class EditPageCmd: public QUndoCommand {
public:
    QUuid pendingOpId;
    qint32 pageIdx;
    PageSize oldSize;
    PageSize newSize;
    PageTheme oldTheme;
    PageTheme newTheme;

    EditPageCmd(QUuid pendingOpId, qint32 pageIdx,
        PageSize oldSize, PageSize newSize,
        PageTheme oldTheme, PageTheme newTheme)
        : pendingOpId(pendingOpId), pageIdx(pageIdx),
          oldSize(oldSize), newSize(newSize),
          oldTheme(oldTheme), newTheme(newTheme) {}

    void redo() override {
        Document::instance()->editPage(pendingOpId, pageIdx, newSize, newTheme);
    }

    void undo() override {
        Document::instance()->editPage(QUuid(), pageIdx, oldSize, oldTheme);
    }
};
