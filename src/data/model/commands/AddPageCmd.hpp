#include <QUndoCommand>
#include "Document.hpp"

class AddPageCmd: public QUndoCommand {
    Q_OBJECT
private:
    QUuid _pendingOpId;
    Page* _page;

public:
    AddElementCmd(QUuid pendingOpId, Page* page)
        : _pendingOpId(pendingOpId), _page(page) {}

    void redo() override {
        Document::instance()->addPage(_pendingOpId, _page);
    }

    void undo() override {
        Document::instance()->removePage(nullptr, _pageIdx);
    }
};
