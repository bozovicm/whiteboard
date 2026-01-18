#include <QUndoCommand>
#include "DrawableElement.hpp"
#include "Document.hpp"

class RemoveElementsCmd: public QUndoCommand {
private:
    QUuid _pendingOpId;
    qint32 _pageIdx;
    QVector<DrawableElement> _elements;

public:
    RemoveElementsCmd(QUuid pendingOpId, qint32 pageIdx, QVector<DrawableElement> elements)
        : _pendingOpId(pendingOpId), _pageIdx(pageIdx), _elements(elements) {}

    void redo() override {
        QVector<QUuid> ids;
        for (auto el: _elements)
            ids.push_back(el.id);
        Document::instance()->removeElements(_pendingOpId, _pageIdx, ids);
    }
    /**
     * @brief redo
     * pitanje: da li napraviti batch add i poslati sve elemente, ili slati jedan po jedan?
     */
    void undo() override {
        for (auto el: _elements)
            Document::instance()->addElement(QUuid(), _pageIdx, el);
    }
};
