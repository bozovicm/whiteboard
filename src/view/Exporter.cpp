#include "Exporter.hpp"
#include <QPdfWriter>
#include <QPainter>
//SVGGGGGGGGGGGGGGGG  .TXT
//#include <QSvgGenerator>

void Exporter::exportToPdf(QGraphicsScene* scene, const QString& filePath) {
    if (!scene) return;

    QPdfWriter writer(filePath);
    writer.setPageSize(QPageSize(QPageSize::A4));
    writer.setResolution(300); // visoka rezolucija

    QPainter painter(&writer);
    scene->render(&painter);
    painter.end();
}

 void Exporter::exportToSvg(QGraphicsScene* scene, const QString& filePath) {
//     if (!scene) return;

//     QSvgGenerator generator;
//     generator.setFileName(filePath);
//     generator.setSize(scene->sceneRect().size().toSize());
//     generator.setViewBox(scene->sceneRect());
//     generator.setTitle("Whiteboard Export");
//     generator.setDescription("Exported from Whiteboard App");

//     QPainter painter(&generator);
//     scene->render(&painter);
//     painter.end();
 }

