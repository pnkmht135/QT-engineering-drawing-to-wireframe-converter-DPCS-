#include "PaintWindow.h"
#include "../Cfiles/structs.h"
#include <cmath>

PaintWindow::PaintWindow(QWidget *parent)
    : QMainWindow(parent) {}

void PaintWindow::setObjectData(const brepObj& obj) {
    // Store a copy or reference to the object
    this->object = obj; // Assuming m_object is defined in the class
    this->update(); // Request a repaint
}

void PaintWindow::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    painter.setPen(QPen(Qt::black, 3)); // Set pen color and width

    qDebug() << "Paint event triggered";
    qDebug() << "Number of edges:" << object.edgeNum;
    qDebug() << "Number of vertices:" << object.vertexNum;
    for (int i = 0; i < object.edgeNum; i++) {
        Edge_3d edge = object.edgeList[i];
        Vertex_3d* vStart = edge.vertices[0];
        Vertex_3d* vEnd = edge.vertices[1];
//change the method for displaying it, look into weak projection
        QPoint startPoint(-1 * (vStart->coords[0]+vStart->coords[2]*0.5)+500, 1 * (vStart->coords[1]+vStart->coords[2]*0.25)+300);
        QPoint endPoint(-1 * (vEnd->coords[0]+vEnd->coords[2]*0.5)+500, 1 * (vEnd->coords[1]+vEnd->coords[2]*0.25)+300);

        qDebug() << "Drawing line from" << startPoint << "to" << endPoint; // Debug line

        painter.drawLine(startPoint, endPoint);
    }

    // painter.drawLine(10, 10, 100, 100); // Test line
}
