#pragma once

#include <QtTypes>
#include <QVector>
#include <QUuid>
#include <QObject>
#include <QDebug>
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
    Page& operator[](int idx);
    const Page& operator[](int idx) const;
    qint32 size() const;

    void addPage(QUuid requestId, Page* page);
    void addElement(QUuid requestId, qint32 pageIdx, DrawableElement element);
    void removeElements(QUuid requestId, qint32 pageIdx, QVector<QUuid> listIds);
    void moveElement(QUuid requestId, qint32 pageIdx, QUuid elementId, QPointF delta);
    void editElement(QUuid requestId, qint32 pageIdx, QUuid elementId, DrawableData newData);
    void moveElements(QUuid requestId, qint32 pageIdx, const QHash<QUuid, QPointF>& elementsDelta);
    void editElements(QUuid requestId, qint32 pageIdx, const QHash<QUuid, DrawableData>& elementsNewData);

    void initialize();

signals:
    void sendSceneResponse(const Response& response);
    void sendViewResponse(const Response& response);
};
