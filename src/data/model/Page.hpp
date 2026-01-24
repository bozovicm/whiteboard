#pragma once

#include <QtTypes>
#include <QVector>
#include <QHash>
#include <QUuid>
#include "PageSize.hpp"
#include "PageTheme.hpp"

class DrawableElement;

class Page {
private:
    qint32 _id;
    PageSize _size;
    PageTheme _theme;
    QHash<QUuid, DrawableElement> _elements;

public:
    Page(qint32 id, PageSize size, PageTheme theme);
    ~Page() = default;

    Page(const Page& other) = delete;
    Page& operator =(const Page& other) = delete;

    qint32 id() const;
    void id(qint32 id);

    PageSize size() const;
    void size(PageSize size);
    PageTheme theme() const;
    void theme(PageTheme theme);

    QHash<QUuid, DrawableElement>& elements();
    void addElement(DrawableElement element);
    std::optional<DrawableElement> getElement(QUuid id) const;
    void removeElements(QVector<QUuid> listIds);
    void removeElement(QUuid id);
//const DrawableElement& operator[](int idx);//ostavila
};
