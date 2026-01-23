#include "TextDraft.hpp"
#include <QTextDocument>

TextDraft::TextDraft(const QPointF& pos, const QFont& font, const QColor& color) {
    _data.rect.moveTopLeft(pos);
    _data.text = "";
    _data.font = font;
    _data.color = color;
    _caretPos = 0;
    updateRect();
}


void TextDraft::append(const QString& str) {
    _data.text += str;
    _caretPos += str.size();
    updateRect();
}

void TextDraft::backspace() {

    if (_caretPos > 0) {
        _data.text.remove(_caretPos - 1, 1);
        --_caretPos;
        updateRect();
    }
}

void TextDraft::updateRect() {
    // izračunava veličinu bounding box-a prema tekstu
    QFontMetrics fm(_data.font);
    int width = 0;
    int height = 0;
    QStringList lines = _data.text.split('\n');
    for (const QString& line : lines) {
        width = qMax(width, fm.horizontalAdvance(line));
    }
    height = fm.lineSpacing() * lines.size();
    _data.rect.setSize(QSizeF(width + 4, height + 4)); // malo padding-a
}

DrawableElement TextDraft::toElement() const {
    return DrawableElement{ _data };
}



void TextDraft::insertNewLine() {
    _data.text.insert(_caretPos, "\n");
    ++_caretPos;
    updateRect();
}

void TextDraft::setCaretPos(int pos) {
    if (pos < 0) pos = 0;
    if (pos > _data.text.size()) pos = _data.text.size();
    _caretPos = pos;
}



