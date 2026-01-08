#include <QUndoCommand>
#include "DrawableElement.hpp"
#include "Document.hpp"

class AddItemCmd: public QUndoCommand {
    Q_OBJECT
private:
    QUuid _pendingOpId;
    qint32 _pageIdx;
    DrawableElement _element;

public:
    void redo() override {
        Document::instance()->addElement(_pendingOpId, _pageIdx, _element);
    }

    void undo() override {
        Document::instance()->removeElement(nullptr, _pageIdx, _element.id);
    }
};
