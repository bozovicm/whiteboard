#pragma once

#include <QtTypes>
#include <QVector>
#include <QUuid>
#include <QObject>
#include <QDebug>
#include "AddItemResponse.hpp"
#include "RemoveItemResponse.hpp"
#include "AddPageResponse.hpp"
#include "RemovePageResponse.hpp"

#include <QUndoStack>

class Page;
class Response;
class DrawableElement;

class Document: public QObject {
    Q_OBJECT
private:
    static Document* _instance;
    Document() = default;
    ~Document();

    Document(const Document& other) = delete;
    Document& operator=(const Document& other) = delete;
    Document(Document&& other) = delete;
    Document& operator =(Document&& other) = delete;

    QVector<Page *> _pages;

public:
    static Document* instance();
    Page& operator[](int idx);
    const Page& operator[](int idx) const;
    qint32 size() const;

    QUndoStack history;

    void addPage(QUuid pendingOpId, Page* page);
    void addElement(QUuid pendingOpId, qint32 pageIdx, DrawableElement element);
    void removeElement(QUuid pendingOpId, qint32 pageIdx, QUuid elementId);
    std::optional<DrawableElement> getElement(qint32 pageIdx, QUuid elementId) const;
    void removeElements(QUuid requestId, qint32 pageIdx, QVector<QUuid> listIds);
    void removePage(QUuid pendingOpId, qint32 pageIdx);

    void initialize();

signals:
    void sendAddPageResponse(const AddPageResponse& response);
    void sendRemovePageResponse(const RemovePageResponse& response);

    void sendAddItemResponse(const AddItemResponse& response);
    void sendRemoveItemResponse(const RemoveItemResponse& response);
};
