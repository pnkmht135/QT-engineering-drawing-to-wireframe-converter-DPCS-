#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "../Cfiles/structs.h"
#include "../Cfiles/buildBREP.h"
#include <QPainter>
#include <QPaintEvent>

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

    Edge_2d e1={{&v1,&v2},0,&G1};
    v1.edgeList[0]=e1;
    v2.edgeList[0]=e1;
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
    G1.vertexList=vlist;
    G1.edgeList=elist;
    Orthograpic_set set={{G1,G1,G1}};
    brepObj object;

    Vertex_2d*** ref=ortho_vertexes(set,object);
    ortho_edges(object,set,ref);
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    painter.setPen(QPen(Qt::black, 3)); // Set pen color and width
    painter.drawLine(m_point1, m_point2); // Draw the line between the two points
}

MainWindow::~MainWindow()
{
    delete ui;
}
