#include "TextItem.hpp"
#include <QTextOption>
#include <QTextDocument>

TextItem::TextItem(const TextData& data) : _data(data) {}

QRectF TextItem::boundingRect() const {
    return _data.rect.adjusted(-2,-2,2,2); // padding
}

DrawableData TextItem::getData() const {
    return _data;
}

void TextItem::sync(const DrawableData& data) {
    if (auto* textData = std::get_if<TextData>(&data)) {
        prepareGeometryChange();
        _data = *textData;

        QTextDocument doc;
        doc.setDefaultFont(_data.font);
        doc.setPlainText(_data.text);
        doc.setTextWidth(500); // wrap width
        QSizeF newSize(doc.idealWidth(), doc.size().height());
        newSize += QSizeF(4,4);
        _data.rect.setSize(newSize);

        update();
    }
}

void TextItem::paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) {
    painter->setFont(_data.font);
    painter->setPen(_data.color);
    QTextOption option;
    option.setWrapMode(QTextOption::WordWrap);
    painter->drawText(_data.rect, _data.text, option);
}
