#pragma once

#include <QString>
#include <QGraphicsScene>

class Exporter {
public:
    // Export scene to PDF
    static void exportToPdf(QGraphicsScene* scene, const QString& filePath);

    // Export scene to SVG
    static void exportToSvg(QGraphicsScene* scene, const QString& filePath);
};
