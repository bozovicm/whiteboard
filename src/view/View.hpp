#pragma once

#include <QGraphicsView>
#include <QGraphicsSceneMouseEvent>
#include <QMouseEvent>
#include <QResizeEvent>
#include <QHash>
#include "AddPageResponse.hpp"
#include "RemovePageResponse.hpp"
#include "ErrorResponse.hpp"
#include "Controller.hpp"
#include "Operation.hpp"
#include "Logger.hpp"

class PageScene;

class View: public QGraphicsView {
    Q_OBJECT
private:
    qint32 _currentPageIdx;
    QVector<PageScene *> _pageScenes;

    qreal _currentZoom = 3.;
    const qreal _zoomStep = 1.15;
    const qreal _minZoom = 1.;
    const qreal _maxZoom = 8.;

    QHash<QUuid, Operation<View> *> _stash;

    Controller* _controller;
    Logger* _logger;

    bool resolveOperation(const Response& response);

public:
    explicit View(QWidget* parent = nullptr);
    ~View();

    const QVector<PageScene *>& pages();

    qint32 currentPageIdx() const;
    void setCurrentPage(qint32 pageIdx);
    PageScene* currentPageScene();
    void nextPage();
    void previousPage();
    void addPage(PageScene* page);
    void removePage(qint32 pageIdx);

    void addOperation(Operation<View>* op);
    Operation<View>* getOperation(QUuid pendingOpId) const;

    void exportCurrentPageAsImage(const QString& filePath);//export

protected:
    void resizeEvent(QResizeEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void drawBackground(QPainter* painter, const QRectF& rect) override;

public slots:
    void receiveUndoRequest();
    void receiveRedoRequest();

    void receiveAddPageRequest();
    void receiveRemovePageRequest();

    void receiveAddPageResponse(const AddPageResponse& response);
    void receiveRemovePageResponse(const RemovePageResponse& response);
    void receiveErrorResponse(const ErrorResponse& response);
};
