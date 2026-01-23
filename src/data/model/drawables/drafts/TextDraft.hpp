#pragma once

#include "DrawableDraft.hpp"
#include <QFont>
#include <QColor>
#include <QRectF>
#include <QString>

class TextDraft final : public DrawableDraft {
public:
    TextDraft(const QPointF& pos, const QFont& font, const QColor& color);

    void update(const QPointF&) override {}
    DrawableElement toElement() const override;

    void append(const QString& str);
    void backspace();

    const TextData& data() const { return _data; }

    void insertNewLine();
    void setCaretPos(int pos);// postavlja caret
    int getCaretPos() const { return _caretPos; }

private:
    TextData _data;
    void updateRect();
     int _caretPos = 0;
};







