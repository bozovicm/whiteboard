#include "TextItem.hpp"
#include <QTextOption>
#include <QTextDocument>
#include <QPainter>
#include <QFontMetricsF>

TextItem::TextItem(const TextData& data) : _data(data) {}

QRectF TextItem::boundingRect() const {
    return _data.rect.adjusted(-2,-2,2,2); // padding
}

DrawableData TextItem::getData() const {
    return _data;
}

// void TextItem::sync(const DrawableData& data) {
//     if (auto* textData = std::get_if<TextData>(&data)) {
//         prepareGeometryChange();
//         _data = *textData;
//         update();
//     }
// }
void TextItem::sync(const DrawableData& data) {
    if (auto* textData = std::get_if<TextData>(&data)) {
        prepareGeometryChange();
        _data = *textData;

        // kursor uvek na kraju teksta (ili koristi _caretPos iz TextDraft)
        _caretPos = _data.text.size();

        QTextDocument doc;
        doc.setDefaultFont(_data.font);
        doc.setPlainText(_data.text);
        doc.setTextWidth(_data.rect.width()); // wrap
        _data.rect.setHeight(doc.size().height());

        update();
    }
}



void TextItem::paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) {
    painter->setFont(_data.font);
    painter->setPen(_data.color);

    QTextOption option;
    option.setWrapMode(QTextOption::WordWrap);
    painter->drawText(_data.rect, _data.text, option);

    // crtanje caret-a na kraju teksta
    QFontMetricsF fm(_data.font);
    QStringList lines = _data.text.split('\n');
    QString lastLine = lines.isEmpty() ? "" : lines.last();
    qreal x = _data.rect.left() + fm.horizontalAdvance(lastLine);
    qreal y = _data.rect.top() + fm.height() * lines.size();
    painter->drawLine(QPointF(x, y - fm.height()), QPointF(x, y));
}




void TextItem::appendText(const QString& text) {
    _data.text += text;
    QFontMetricsF fm(_data.font);
    _data.rect.setSize(fm.boundingRect(_data.text).size() + QSizeF(4,4));
    update();
}

void TextItem::backspace() {
    if (!_data.text.isEmpty()) _data.text.chop(1);
    QFontMetricsF fm(_data.font);
    _data.rect.setSize(fm.boundingRect(_data.text).size() + QSizeF(4,4));
    update();
}

void TextItem::insertNewLine() {
    _data.text += '\n';
    QFontMetricsF fm(_data.font);
    _data.rect.setSize(fm.boundingRect(_data.text).size() + QSizeF(4,4));
    update();
}
