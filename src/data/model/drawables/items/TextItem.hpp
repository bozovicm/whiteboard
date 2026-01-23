#pragma once

#include "DrawableItem.hpp"
#include "DrawableData.hpp"
#include <QPainter>
#include <QTextOption>
#include <QTextDocument>

class TextItem final : public DrawableItem {
public:
    explicit TextItem(const TextData& data);

    QRectF boundingRect() const override;
    void sync(const DrawableData& data)override;
    DrawableData getData() const override;
    void paint(QPainter* painter,
               const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;


    // funkcije za unos teksta
    void appendText(const QString& text);
    void backspace();
    void insertNewLine();

private:
    TextData _data;
    int _caretPos = 0;

};

