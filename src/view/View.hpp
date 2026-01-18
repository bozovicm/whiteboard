#pragma once

#include <QGraphicsView>
#include <QGraphicsSceneMouseEvent>
#include <QMouseEvent>
#include <QResizeEvent>
#include "AddPageResponse.hpp"
#include "RemovePageResponse.hpp"

class PageScene;

class View: public QGraphicsView {
    Q_OBJECT
private:
    qint32 _currentPageIdx;

    //dodato
    qreal _currentZoom = 1.0;
    const qreal _zoomStep = 1.15;
    const qreal _minZoom = 0.2;
    const qreal _maxZoom = 5.0;
    //kraj

    void refitScene();

public:
    // temp
    QVector<PageScene *> _pageScenes;
    explicit View(QWidget* parent = nullptr);
    ~View();

    qint32 currentPageIdx() const;
    void currentPageIdx(qint32 pageIdx);
    PageScene* currentPageScene() const;
    void nextPage();
    void previousPage();

    void exportCurrentPageAsImage(const QString& filePath);//export

protected:
    void resizeEvent(QResizeEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

public slots:
    void receiveAddPageResponse(const AddPageResponse& response);
    void receiveRemovePageResponse(const RemovePageResponse& response);
};
