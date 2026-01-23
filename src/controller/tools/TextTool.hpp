#pragma once
#include "Tool.hpp"
#include "TextDraft.hpp"
#include <memory>

class TextItem;
class PageScene;

class TextTool final : public Tool {
private:
    std::unique_ptr<TextDraft> _draft = nullptr;
    TextItem* _item = nullptr;
    QUuid _pendingOpId;

    QFont _font;
    QColor _color;

public:
    ~TextTool() override = default;

    void onMousePress(QGraphicsSceneMouseEvent* event, PageScene* scene) override;
    void onMouseMove(QGraphicsSceneMouseEvent* event, PageScene* scene) override;
    void onMouseRelease(QGraphicsSceneMouseEvent* event, PageScene* scene) override;

    void commit(PageScene* scene);
    void onTextInput(const QString& text, PageScene* scene);
    void onBackspace();
    void onEnter(PageScene* scene);

    void setFont(const QFont& font) { _font = font; }
    void setColor(const QColor& color) { _color = color; }
};



