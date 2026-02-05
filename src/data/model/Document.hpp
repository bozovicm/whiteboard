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
#include "EditItemResponse.hpp"
#include "EditPageResponse.hpp"
#include "ErrorResponse.hpp"

#include <QUndoStack>
#include "DrawableData.hpp"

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
    static void destroy();
    Page& operator[](int idx);
    const Page& operator[](int idx) const;
    qint32 size() const;

    QUndoStack history;

    void addPage(QUuid pendingOpId, Page* page);
    void addElement(QUuid pendingOpId, qint32 pageIdx, DrawableElement element);
    void removeElement(QUuid pendingOpId, qint32 pageIdx, QUuid elementId);
    std::optional<DrawableElement> getElement(qint32 pageIdx, QUuid elementId) const;
    Page* getPage(qint32 pageIdx) const;
    void removePage(QUuid pendingOpId, qint32 pageIdx);
    void editPage(QUuid pendingOpId, qint32 pageIdx, PageSize size, PageTheme theme);
    void moveElement(QUuid requestId, qint32 pageIdx, QUuid elementId, QPointF delta);
    void editElement(QUuid pendingOpId, qint32 pageIdx, QUuid elementId, DrawableElement modified);

    bool pageExists(qint32 pageIdx);
    bool elementExists(qint32 pageIdx, QUuid elementId);

signals:
    void sendAddPageResponse(const AddPageResponse& response);
    void sendRemovePageResponse(const RemovePageResponse& response);
    void sendEditPageResponse(const EditPageResponse& response);

    void sendAddItemResponse(const AddItemResponse& response);
    void sendRemoveItemResponse(const RemoveItemResponse& response);
    void sendEditItemResponse(const EditItemResponse& response);
    void sendErrorResponse(const ErrorResponse& response);
};
