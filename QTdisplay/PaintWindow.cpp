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

void PaintWindow::savePng()
{
    QString path = QFileDialog::getSaveFileName(this,tr("object"), "", tr("PNG file (*.png)"));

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

    QPalette palette = this->palette();
    palette.setColor(QPalette::Window, Qt::lightGray);
    this->setPalette(palette);
    this->setAutoFillBackground(true);
    //fill in the background colour

    painter.setPen(QPen(Qt::blue, 4));
    QPoint origin(500,500);
    QPoint x(500+100,500);
    QPoint y(500,500-100);
    QPoint z(500+50,500+25);
    painter.drawLine(origin, x);
    painter.drawLine(origin, y);
    painter.drawLine(origin, z);//draw axises

    painter.setPen(QPen(Qt::black, 2)); // Set pen color and width

    // qDebug() << "Paint event triggered";
    // qDebug() << "Number of edges:" << object.edgeNum;
    // qDebug() << "Number of vertices:" << object.vertexNum;
    for (int i = 0; i < object.edgeNum; i++) {
        Edge_3d edge = object.edgeList[i];
        Vertex_3d* vStart = edge.vertices[0];
        Vertex_3d* vEnd = edge.vertices[1];
        QPoint startPoint(1 * (vStart->coords[0]+vStart->coords[2]*0.5)+500, -1 * (vStart->coords[1]-vStart->coords[2]*0.25)+500);
        QPoint endPoint(1 * (vEnd->coords[0]+vEnd->coords[2]*0.5)+500, -1 * (vEnd->coords[1]-vEnd->coords[2]*0.25)+500);

        // qDebug() << "Drawing line from" << startPoint << "to" << endPoint; // Debug line

        painter.drawLine(startPoint, endPoint);
    }
}

