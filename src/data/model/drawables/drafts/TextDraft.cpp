#include "TextDraft.hpp"
#include <QTextDocument>

TextDraft::TextDraft(const QPointF& pos, const QFont& font, const QColor& color) {
    _data.text = "";
    _data.font = font;
    _data.color = color;
    _data.rect = QRectF(pos, QSizeF(1,1));
}


void TextDraft::append(const QString& str) {
    _data.text += str;
    updateRect();
}

void TextDraft::backspace() {
    if (!_data.text.isEmpty()) {
        _data.text.chop(1);
        updateRect();
    }
}

void TextDraft::updateRect() {
    QTextDocument doc;
    doc.setDefaultFont(_data.font);
    doc.setPlainText(_data.text);
    doc.setTextWidth(500); // max širina za wrap
    QSizeF size(doc.idealWidth(), doc.size().height());
    size += QSizeF(4,4); // padding
    _data.rect.setSize(size);
}

DrawableElement TextDraft::toElement() const {
    return DrawableElement{ _data };
}
