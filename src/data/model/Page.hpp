#pragma once

#include <QtTypes>
#include <QVector>
#include <QHash>
#include <QUuid>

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
    std::optional<DrawableElement> getElement(QUuid id) const;
    void removeElements(QVector<QUuid> listIds);
    void removeElement(QUuid id);
//const DrawableElement& operator[](int idx);//ostavila
};
