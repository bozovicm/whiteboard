#include "Tool.hpp"
#include "LineDraft.hpp"
#include "PageScene.hpp"

class LineItem;

class LineTool final: public Tool {
private:

    //LineDraft* _draft = nullptr;
    LineItem* _item = nullptr;
    QUuid _pendingOpId = QUuid::createUuid();
    QUuid _currentId;
    bool _drawing = false;
    std::unique_ptr<LineDraft> _draft = nullptr;

public:
    ~LineTool() override;

    void onMousePress(
        QGraphicsSceneMouseEvent *event,
        PageScene *scene) override;

    void onMouseMove(
        QGraphicsSceneMouseEvent *event,
        PageScene *scene) override;

    void onMouseRelease(
        QGraphicsSceneMouseEvent *event,
        PageScene *scene) override;
};
