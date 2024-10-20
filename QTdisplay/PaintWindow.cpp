#include "PaintWindow.h"
#include "../Cfiles/structs.h"
#include "../Cfiles/buildBREP.h"
#include <cmath>
#include <QPainterPath>
#include <QFileDialog>

PaintWindow::PaintWindow(QWidget *parent)
    : QMainWindow(parent) {}

void PaintWindow::setObjectData(const brepObj& obj) {
    // Store a copy or reference to the object
    this->object = obj; // Assuming m_object is defined in the class
    this->update(); // Request a repaint
}

void PaintWindow::savePng(QString name)
{
    QString path = QFileDialog::getSaveFileName(this, name, "", tr("PNG file (*.png)"));

    if (path.isEmpty())
        return;

    QImage img(this->size(), QImage::Format_ARGB32);
    img.fill(Qt::transparent);
    QPainter painter(&img);
    this->update();
    // Render the entire window content into the image
    this->render(&painter, QPoint(), QRegion(this->rect()));

    img.save(path);
}

void PaintWindow::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setPen(QPen(Qt::blue, 4));
    QPoint origin(500,500);
    QPoint x(500+100,500);
    QPoint y(500,500-100);
    QPoint z(500+50,500+25);
    painter.drawLine(origin, x);
    painter.drawLine(origin, y);
    painter.drawLine(origin, z);

    painter.setPen(QPen(Qt::black, 3)); // Set pen color and width

    // qDebug() << "Paint event triggered";
    // qDebug() << "Number of edges:" << object.edgeNum;
    // qDebug() << "Number of vertices:" << object.vertexNum;
    for (int i = 0; i < object.edgeNum; i++) {
        Edge_3d edge = object.edgeList[i];
        Vertex_3d* vStart = edge.vertices[0];
        Vertex_3d* vEnd = edge.vertices[1];
//change the method for displaying it, look into weak projection
        QPoint startPoint(1 * (vStart->coords[0]+vStart->coords[2]*0.5)+500, -1 * (vStart->coords[1]-vStart->coords[2]*0.25)+500);
        QPoint endPoint(1 * (vEnd->coords[0]+vEnd->coords[2]*0.5)+500, -1 * (vEnd->coords[1]-vEnd->coords[2]*0.25)+500);

        // qDebug() << "Drawing line from" << startPoint << "to" << endPoint; // Debug line

        painter.drawLine(startPoint, endPoint);
    }


    // // Loop through faces and create RenderAreas
    // for (int f = 0; f < object.faceNum; f++) {
    //     Face face = object.faceList[f]; // Assuming your face structure has the necessary data
    //     Edge_3d lastedge;
    //     QPainterPath facePath;
    //     int s;
    //     int t;
    //     QPoint endPoint;
    //     for (int l = 0; l < face.size; l++) {
    //         Loop loop = face.list[l];
    //         for (int e = 0; e < loop.size; e++) {
    //             Edge_3d edge = loop.edgeList[e];
    //             // Convert vertices to screen coordinates
    //             if (e>0){
    //                 if (vertexEqual3d(*edge.vertices[0],*lastedge.vertices[t])){
    //                     int s=0;
    //                     int t=1;
    //                 }
    //                 else{int s=1; int t=0;}
    //             // QPoint startPoint(-1 * (edge.vertices[s]->coords[0] - edge.vertices[s]->coords[2] * 0.5) + 500,
    //             //                   -1 * (edge.vertices[s]->coords[1] + edge.vertices[s]->coords[2] * 0.25) + 500);
    //             QPoint endPoint(-1 * (edge.vertices[t]->coords[0] - edge.vertices[t]->coords[2] * 0.5) + 500,
    //                             -1 * (edge.vertices[t]->coords[1] + edge.vertices[t]->coords[2] * 0.25) + 500);
    //             }
    //             else {
    //                 QPoint startPoint(-1 * (edge.vertices[0]->coords[0] - edge.vertices[0]->coords[2] * 0.5) + 500,
    //                                   -1 * (edge.vertices[0]->coords[1] + edge.vertices[0]->coords[2] * 0.25) + 500);
    //                 QPoint endPoint(-1 * (edge.vertices[1]->coords[0] - edge.vertices[1]->coords[2] * 0.5) + 500,
    //                                 -1 * (edge.vertices[1]->coords[1] + edge.vertices[1]->coords[2] * 0.25) + 500);
    //                 facePath.moveTo(startPoint);
    //             }

    //             // if (e == 0) {
    //             //     facePath.moveTo(startPoint); // Start the path at the first point
    //             // }
    //             facePath.lineTo(endPoint); // Draw lines to each vertex

    //             Edge_3d lastedge = loop.edgeList[e];
    //         }
    //         facePath.closeSubpath(); // Close the loop
    //     }

    //     // Create a RenderArea for this face
    //     RenderArea* renderArea = new RenderArea(facePath, this);

        // // Optionally, manage layout for renderArea if using layouts
        // renderArea->setParent(this); // Set parent
        // renderArea->resize(300, 300); // Resize as needed
        // renderArea->show(); // Show the widget
    // }
}

