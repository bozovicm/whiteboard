#pragma once

#include <QString>
#include <QObject>
#include <QGraphicsScene>

class Export : public QObject {
    Q_OBJECT

public:
    explicit Export(QObject* parent = nullptr);

    void exportPdf(QGraphicsScene* scene);
   // void exportSvg(QGraphicsScene* scene);

    // Export scene to PDF
    static void exportToPdf(QGraphicsScene* scene, const QString& filePath);

    // Export scene to SVG
  //  static void exportToSvg(QGraphicsScene* scene, const QString& filePath);


};
