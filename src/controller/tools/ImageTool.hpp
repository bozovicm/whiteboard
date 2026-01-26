#pragma once

#include <memory>
#include "Tool.hpp"
#include "ImageDraft.hpp"


class ImageItem;
class ImageTool final : public Tool {
private:
    std::unique_ptr<ImageDraft> _draft=nullptr;
    ImageItem* _item = nullptr;
    QUuid _pendingOpId;
public:
    ~ImageTool()override=default;
    void onMousePress(
        QGraphicsSceneMouseEvent *event,
        PageScene *scene ) override;

    void onMouseMove(
        QGraphicsSceneMouseEvent *event,
        PageScene *scene) override;

    void onMouseRelease(
        QGraphicsSceneMouseEvent *event,
        PageScene *scene) override;

    void setImagePath(const QString& path);
    void resetImagePlaced() { _imagePlaced = false; }//dodato
private:
    QString _imagePath;
    QPointF _startPos;
     bool _imagePlaced = false; // da li je trenutna slika već ubačena
};
