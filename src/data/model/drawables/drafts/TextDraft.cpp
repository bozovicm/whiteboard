#include "TextDraft.hpp"
#include <QFontMetricsF>

TextDraft::TextDraft(
    const QPointF& pos,
    const QFont& font,
    const QColor& color
    ) {
    _data.text = "";
    _data.font = font;
    _data.color = color;
    _data.rect = QRectF(pos, QSizeF(1, 1));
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
    QFontMetricsF fm(_data.font);
    QSizeF size = fm.size(Qt::TextSingleLine, _data.text);
    _data.rect.setSize(size);
}

DrawableElement TextDraft::toElement() const {
    return DrawableElement{ _data };
}
