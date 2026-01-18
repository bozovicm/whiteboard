#pragma once

#include <QObject>
#include <QGraphicsScene>

class Export : public QObject {
    Q_OBJECT

public:
    explicit Export(QObject* parent = nullptr);

    void exportPdf(QGraphicsScene* scene);
    void exportSvg(QGraphicsScene* scene);
};
