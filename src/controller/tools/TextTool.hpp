#pragma once

#include <memory>
#include "Tool.hpp"
#include "TextDraft.hpp"

class TextItem;

class TextTool final : public Tool {
private:
    std::unique_ptr<TextDraft> _draft = nullptr;
    TextItem* _item = nullptr;
    QUuid _pendingOpId;

    // podesavanja (dolaze iz UI)
    QFont _font;
    QColor _color;

public:
    ~TextTool() override = default;

    void onMousePress(
        QGraphicsSceneMouseEvent* event,
        PageScene* scene) override;

    void onMouseMove(
        QGraphicsSceneMouseEvent* event,
        PageScene* scene) override;

    void onMouseRelease(
        QGraphicsSceneMouseEvent* event,
        PageScene* scene) override;

    // UI hook
    void setFont(const QFont& font) { _font = font; }
    void setColor(const QColor& color) { _color = color; }

    // text input
    void onTextInput(const QString& text);
    void onBackspace();
};
