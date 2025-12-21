#pragma once

#include <QObject>
#include <QGraphicsSceneMouseEvent>

class PageScene;
class DrawableItem;
class Controller;

//Enkapsulacija tool-ova 

class Tool {
public:
    explicit Tool() = default;
    virtual ~Tool() = default;

    virtual void onMousePress(
        QGraphicsSceneMouseEvent* event,
        PageScene* scene) = 0;
    virtual void onMouseMove(
        QGraphicsSceneMouseEvent* event,
        PageScene* scene) = 0;
    virtual void onMouseRelease(
        QGraphicsSceneMouseEvent* event,
        PageScene* scene) = 0;
};