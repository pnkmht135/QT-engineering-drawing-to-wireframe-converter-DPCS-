#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "../Cfiles/structs.h"
#include "../Cfiles/buildBREP.h"
#include <QPainter>
#include <qpoint.h>
#include <QPaintEvent>
#include <stdlib.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
//example BREP object maker:
    Graph G1;
    G1.vertexNum=4;
    Vertex_2d v1;
    v1.coords[0]=0;
    v1.coords[1]=0;
    v1.edgesNum=2;
    Vertex_2d v2;
    v2.coords[0]=0;
    v2.coords[1]=1;
    v2.edgesNum=2;
    Vertex_2d v3;
    v3.coords[0]=1;
    v3.coords[1]=0;
    v3.edgesNum=2;
    Vertex_2d v4;
    v4.coords[0]=1;
    v4.coords[1]=1;
    v4.edgesNum=2;

    v1.edgeList = (Edge_2d*)malloc(sizeof(Edge_2d) * 2); // Assuming max 2 edges for simplicity
    v2.edgeList = (Edge_2d*)malloc(sizeof(Edge_2d) * 2);
    v3.edgeList = (Edge_2d*)malloc(sizeof(Edge_2d) * 2);
    v4.edgeList = (Edge_2d*)malloc(sizeof(Edge_2d) * 2);

    Edge_2d e1={{&v1,&v2},0,&G1};
    Edge_2d e1_copy=e1;
    v1.edgeList[0]=e1;
    v2.edgeList[0]=e1_copy;
    Edge_2d e2={{&v1,&v3},0,&G1};
    v1.edgeList[1]=e2;
    v3.edgeList[0]=e1;
    Edge_2d e3={{&v2,&v4},0,&G1};
    v2.edgeList[1]=e3;
    v4.edgeList[0]=e1;
    Edge_2d e4={{&v3,&v4},0,&G1};
    v4.edgeList[0]=e4;
    v3.edgeList[1]=e4;

    Vertex_2d vlist[4]={v1,v2,v3,v4};
    Edge_2d elist[4]={e1,e2,e3,e4};
    G1.vertexList = (Vertex_2d*)malloc(sizeof(Vertex_2d) * 4);
    memcpy(G1.vertexList, vlist, sizeof(Vertex_2d) * 4);

    G1.edgeList = (Edge_2d*)malloc(sizeof(Edge_2d) * 4);
    memcpy(G1.edgeList, elist, sizeof(Edge_2d) * 4);
    Orthograpic_set set={{G1,G1,G1}};

    this->object.vertexList = nullptr; // or initialize to a valid list
    this->object.edgeList = nullptr; // or initialize to a valid list
    this->object.vertexNum = 0; // Initialize to zero
    this->object.edgeNum = 0; // Initialize to zero

    for (int i = 0; i < this->object.vertexNum; i++) {
        qDebug() << "Vertex" << i << ":" << object.vertexList[i].coords[0] << object.vertexList[i].coords[1] << object.vertexList[i].coords[2];
    }
    Vertex_2d*** ref=ortho_vertexes(set,&(this->object));
    for (int i = 0; i < object.vertexNum; i++) {
        qDebug() << "Vertex" << i << ":" << object.vertexList[i].coords[0] << object.vertexList[i].coords[1] << object.vertexList[i].coords[2];
    }
    qDebug() << "Object vertex count:" << this->object.vertexNum;
    ortho_edges(&(this->object),set,ref);
    for (int i = 0; i < object.edgeNum; i++) {
        qDebug() << "Edge" << i << ": (" << object.edgeList[i].vertices[0]->coords[0] << object.edgeList[i].vertices[0]->coords[1] << object.edgeList[i].vertices[0]->coords[2] << ") (" << object.edgeList[i].vertices[1]->coords[0] << object.edgeList[i].vertices[1]->coords[1] << object.edgeList[i].vertices[1]->coords[2] ;
    }
    qDebug() << "Object edge count:" << this->object.edgeNum;
    this->update();
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setPen(QPen(Qt::black, 3)); // Set pen color and width

    qDebug() << "Paint event triggered";
    qDebug() << "Number of edges:" << object.edgeNum;
    for (int i = 0; i < object.edgeNum; i++) {
        Edge_3d edge = object.edgeList[i];
        Vertex_3d* vStart = edge.vertices[0];
        Vertex_3d* vEnd = edge.vertices[1];

        QPoint startPoint(400 * (vStart->coords[0]+vStart->coords[2]*0.5), 400 * (vStart->coords[1]+vStart->coords[2]*0.5));
        QPoint endPoint(400 * (vEnd->coords[0]+vEnd->coords[2]*0.5), 400 * (vEnd->coords[1]+vEnd->coords[2]*0.5));

        qDebug() << "Drawing line from" << startPoint << "to" << endPoint; // Debug line

        painter.drawLine(startPoint, endPoint);
    }

    painter.drawLine(10, 10, 100, 100); // Test line
}



MainWindow::~MainWindow()
{
    delete ui;
}
