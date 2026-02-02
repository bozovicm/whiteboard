#pragma once

#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QHash>
#include <QUuid>
#include "Operation.hpp"
#include "PageSize.hpp"
#include "PageTheme.hpp"
#include "AddItemResponse.hpp"
#include "RemoveItemResponse.hpp"
#include "EditItemResponse.hpp"
#include "ErrorResponse.hpp"
#include "Logger.hpp"
#include "OperationManager.hpp"

class DrawableItem;
class ToolManager;
class Controller;
class Document;
class Tool;
/**
 * @brief The PageScene class
 * ovde se radi renderovanje.
 *
 * sadrzi mapu operacija koje su izvrsene ali ih dokument jos nije
 * potvrdio.
 *
 * prosledjuje mouse eventove aktivnoj alatki.
 */
class PageScene: public QGraphicsScene {
    Q_OBJECT
private:
    // temp
    qreal _margin = 10.;

    qint32 _pageIdx;
    /**
     * @brief _pageSize
     * opisuje format stranice
     */
    PageSize _pageSize;
    PageTheme _pageTheme;
    /**
     * @brief _stash
     * kolekcija koja sadrzi operacije za optimisticno crtanje
     */
    QHash<QUuid, DrawableItem *> _items;
    /**
     * @brief _controller
     * kontroler vezan za stranicu. PageScene own-uje ovo i mora da ga
     * obrise u destruktoru.
     */
    Controller* _controller;
    Logger* _logger;
    OperationManager<PageScene>* _operationManager;
    /**
     * @brief initialize
     * pravi kontroler (koji destruktor mora da obrise) i
     * povezuje slot sa signalom iz dokumenta (koji destruktor razvezuje)
     */
    void initialize();
    /**
     * @brief configureScene
     * postavlja scene rectangle
     */
    void configureScene();
    bool isInsidePage(const QPointF& point);
    bool itemExists(QUuid itemId);

    bool filterMouseMoveEvents(QObject *object, QEvent *event);
    bool filterMouseReleaseEvents(QObject *object, QEvent *event);

public:
    explicit PageScene(QObject* parent = nullptr);
    explicit PageScene(PageSize pageSize, PageTheme theme, qint32 pageIdx, QObject* parent = nullptr);
    ~PageScene();

    qint32 pageIdx() const;
    void pageIdx(qint32 id) { _pageIdx = id; }
    /**
     * @brief addOperation
     * @param op
     * operacija koju aktivan tool napravi.
     * prilikom dodavanja operacije u stash, odmah se radi i commit
     * (to ce da promeni scenu u skladu sa operacijom).
     */

    Controller& controller() const;
    OperationManager<PageScene>& operationManager();

    void removeItem(DrawableItem* item);
    void addItem(DrawableItem* item);
    QRectF pageRect() const;
    PageTheme theme() const;
    void theme(PageTheme theme);
    PageSize size() const;
    void size(PageSize size);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* e) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* e) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* e) override;

public slots:
    void receiveAddItemResponse(const AddItemResponse& response);
    void receiveRemoveItemResponse(const RemoveItemResponse& response);
    void receiveEditItemResponse(const EditItemResponse& response);
    void receiveErrorResponse(const ErrorResponse& response);
};
