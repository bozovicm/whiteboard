#pragma once

#include <QtTypes>
#include <QVector>
#include <QHash>
#include <QUuid>
#include <QPointF>
#include "DrawableData.hpp"

class DrawableElement;


class Page {
private:
    qint32 _id;
    QHash<QUuid, DrawableElement> _elements;

public:
    Page() = default;
    ~Page() = default;

    Page(const Page& other) = delete;
    Page& operator =(const Page& other) = delete;

    qint32 id() const;
    void id(qint32 id);

    qint32 size() const;

    QHash<QUuid, DrawableElement>& elements();
    void addElement(DrawableElement element);
    void removeElements(QVector<QUuid> listIds);
    void moveElement(QUuid elementId, QPointF delta);
    void editElement(QUuid elementId, DrawableData newData);

    void moveElements(const QHash<QUuid, QPointF>& elementsDelta);
    void editElements(const QHash<QUuid, DrawableData>& elementsNewData);

    DrawableElement* findById(const QUuid& id);
//const DrawableElement& operator[](int idx);//ostavila
};
