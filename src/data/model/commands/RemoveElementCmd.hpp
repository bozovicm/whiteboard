#include <QUndoCommand>
#include "DrawableElement.hpp"
#include "Document.hpp"

class RemoveElementCmd: public QUndoCommand {
private:
    QUuid _pendingOpId;
    qint32 _pageIdx;
    DrawableElement _element;

public:
    RemoveElementCmd(QUuid pendingOpId, qint32 pageIdx, DrawableElement element)
        : _pendingOpId(pendingOpId), _pageIdx(pageIdx), _element(element) {}

    void redo() override {
        Document::instance()->removeElement(_pendingOpId, _pageIdx, _element.id);
    }
    void undo() override {
        Document::instance()->addElement(QUuid(), _pageIdx, _element);
    }
};
