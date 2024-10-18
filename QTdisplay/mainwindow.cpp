#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "../Cfiles/structs.h"
#include "../Cfiles/buildBREP.h"
#include "../Cfiles/jsonify.h"
#include <QPainter>
#include <qpoint.h>
#include <QPaintEvent>
#include <stdlib.h>
#include <QRegularExpression>

// QLocale::setDefault(QLocale(QLocale::C));
// QLocale::setDefault(QLocale::c()); // Use the default "C" locale which uses '.' as the decimal separator

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    paintWindow = new PaintWindow(); // Create the paint window

// //example BREP object maker:
//     Graph G1;
//     G1.vertexNum=4;
//     Vertex_2d v1;
//     v1.coords[0]=0;
//     v1.coords[1]=0;
//     v1.edgesNum=2;
//     Vertex_2d v2;
//     v2.coords[0]=0;
//     v2.coords[1]=1;
//     v2.edgesNum=2;
//     Vertex_2d v3;
//     v3.coords[0]=1;
//     v3.coords[1]=0;
//     v3.edgesNum=2;
//     Vertex_2d v4;
//     v4.coords[0]=1;
//     v4.coords[1]=1;
//     v4.edgesNum=2;

//     v1.edgeList = (Edge_2d*)malloc(sizeof(Edge_2d) * 2); // Assuming max 2 edges for simplicity
//     v2.edgeList = (Edge_2d*)malloc(sizeof(Edge_2d) * 2);
//     v3.edgeList = (Edge_2d*)malloc(sizeof(Edge_2d) * 2);
//     v4.edgeList = (Edge_2d*)malloc(sizeof(Edge_2d) * 2);

//     Edge_2d e1={{v1,v2},0,&G1};
//     Edge_2d e1_copy=e1;
//     v1.edgeList[0]=e1;
//     v2.edgeList[0]=e1_copy;
//     Edge_2d e2={{v1,v3},0,&G1};
//     v1.edgeList[1]=e2;
//     v3.edgeList[0]=e2;
//     Edge_2d e3={{v2,v4},0,&G1};
//     v2.edgeList[1]=e3;
//     v4.edgeList[0]=e3;
//     Edge_2d e4={{v3,v4},0,&G1};
//     v4.edgeList[0]=e4;
//     v3.edgeList[1]=e4;

//     Vertex_2d vlist[4]={v1,v2,v3,v4};
//     Edge_2d elist[4]={e1,e2,e3,e4};
//     G1.vertexList = (Vertex_2d*)malloc(sizeof(Vertex_2d) * 4);
//     memcpy(G1.vertexList, vlist, sizeof(Vertex_2d) * 4);

//     G1.edgeList = (Edge_2d*)malloc(sizeof(Edge_2d) * 4);
//     memcpy(G1.edgeList, elist, sizeof(Edge_2d) * 4);
//     Orthograpic_set set={{G1,G1,G1}};

//     // save_orthographic_set_as_json("cube",&set);

//     this->object.vertexList = nullptr; // or initialize to a valid list
//     this->object.edgeList = nullptr; // or initialize to a valid list
//     this->object.vertexNum = 0; // Initialize to zero
//     this->object.edgeNum = 0; // Initialize to zero

//     Vertex_2d*** ref=ortho_vertexes(set,&(this->object));
//     for (int i = 0; i < object.vertexNum; i++) {
//         qDebug() << "Vertex" << i << ":" << object.vertexList[i].coords[0] << object.vertexList[i].coords[1] << object.vertexList[i].coords[2];
//     }
//     qDebug() << "Object vertex count:" << this->object.vertexNum;
//     ortho_edges(&(this->object),set,ref);
//     for (int i = 0; i < object.edgeNum; i++) {
//         qDebug() << "Edge" << i << ": (" << object.edgeList[i].vertices[0]->coords[0] << object.edgeList[i].vertices[0]->coords[1] << object.edgeList[i].vertices[0]->coords[2] << ") (" << object.edgeList[i].vertices[1]->coords[0] << object.edgeList[i].vertices[1]->coords[1] << object.edgeList[i].vertices[1]->coords[2] ;
//     }
//     qDebug() << "Object edge count:" << this->object.edgeNum;
//     this->update();
}

void MainWindow::on_submitGraphs_clicked() {
    // Clear previous data
    this->object.vertexList = nullptr;
    this->object.edgeList = nullptr;

    // Create three graphs
    Graph graphs[3];

    // Function to parse input and create a graph
    auto createGraph = [&](QPlainTextEdit* vertexInput, QPlainTextEdit* edgeInput, Graph& graph) {
        QString vertexText = vertexInput->toPlainText();
        QString edgeText = edgeInput->toPlainText();

        // Split the vertex input by new line for multiple vertices
        QStringList vertexList = vertexText.split("\n", Qt::SkipEmptyParts);
        graph.vertexNum = vertexList.size();
        graph.vertexList = (Vertex_2d*)malloc(sizeof(Vertex_2d) * graph.vertexNum);

        int MAX_EDGES_PER_VERTEX=graph.vertexNum*graph.vertexNum;

        // Fill the vertex list
        for (int i = 0; i < graph.vertexNum; ++i) {
            QStringList coords = vertexList[i].split(",");
            graph.vertexList[i].coords[0] = coords[0].toDouble();
            graph.vertexList[i].coords[1] = coords[1].toDouble();
            graph.vertexList[i].edgesNum = 0; // Initialize edges
            graph.vertexList[i].edgeList= ((Edge_2d*)malloc(sizeof(Edge_2d) * MAX_EDGES_PER_VERTEX));
        }

        // Handle edges
        QStringList edgeList = edgeText.split("\n", Qt::SkipEmptyParts);
        graph.edgeNum = edgeList.size();
        graph.edgeList = (Edge_2d*)malloc(sizeof(Edge_2d) * graph.edgeNum);

        // Fill the edge list
        for (int i = 0; i < graph.edgeNum; ++i) {
            // Remove parentheses and split by comma
            QString edgeLine = edgeList[i].remove(QRegularExpression("[()]"));
            QStringList vertices = edgeLine.split(",", Qt::SkipEmptyParts);
            int vIndex1 = -1, vIndex2 = -1;

            // Find the indices of the vertices
            for (int j = 0; j < graph.vertexNum; ++j) {
                if (QString::number(graph.vertexList[j].coords[0]) == vertices[0] &&
                    QString::number(graph.vertexList[j].coords[1]) == vertices[1]) {
                    vIndex1 = j;
                }
                if (QString::number(graph.vertexList[j].coords[0]) == vertices[2] &&
                    QString::number(graph.vertexList[j].coords[1]) == vertices[3]) {
                    vIndex2 = j;
                }
            }

            if (vIndex1 >= 0 && vIndex2 >= 0) {
                graph.edgeList[i] = {{graph.vertexList[vIndex1], graph.vertexList[vIndex2]}, 0, &graph};
                graph.vertexList[vIndex1].edgeList[graph.vertexList[vIndex1].edgesNum++] = graph.edgeList[i];
                graph.vertexList[vIndex2].edgeList[graph.vertexList[vIndex2].edgesNum++] = graph.edgeList[i];
            } else {
                qDebug() << "Edge vertices not found:" << vertices;
            }
        };
    };

    // Create each graph from input
    createGraph(ui->xyVertexInput, ui->xyEdgeInput, graphs[0]);
    createGraph(ui->yzVertexInput, ui->yzEdgeInput, graphs[1]);
    createGraph(ui->xzVertexInput, ui->xzEdgeInput, graphs[2]);

    // Process the graphs to create the 3D object...
    Orthograpic_set orthoset;

    // Copy each graph into the projections array
    for (int i = 0; i < 3; ++i) {
        orthoset.projections[i] = graphs[i]; // Copy each graph
    }

    this->object.vertexList = nullptr; // or initialize to a valid list
    this->object.edgeList = nullptr; // or initialize to a valid list
    this->object.vertexNum = 0; // Initialize to zero
    this->object.edgeNum = 0; // Initialize to zero

    Vertex_2d*** ref=ortho_vertexes(orthoset,&(this->object));
    ortho_edges(&(this->object),orthoset,ref);
    // Refresh the display
    this->update();
    // After creating the graphs, open the paint window and set the graph data
    paintWindow->setObjectData(this->object); // Pass the created graphs
    paintWindow->show(); // Show the new window
}

// void MainWindow::paintEvent(QPaintEvent *event)
// {
//     QPainter painter(this);
//     painter.setPen(QPen(Qt::black, 3)); // Set pen color and width

//     qDebug() << "Paint event triggered";
//     qDebug() << "Number of edges:" << object.edgeNum;
//     for (int i = 0; i < object.edgeNum; i++) {
//         Edge_3d edge = object.edgeList[i];
//         Vertex_3d* vStart = edge.vertices[0];
//         Vertex_3d* vEnd = edge.vertices[1];

//         QPoint startPoint(100 * (vStart->coords[0]-vStart->coords[2]*0.5)+300, 100 * (vStart->coords[1]+vStart->coords[2]*0.25)+300);
//         QPoint endPoint(100 * (vEnd->coords[0]-vEnd->coords[2]*0.5)+300, 100 * (vEnd->coords[1]+vEnd->coords[2]*0.25)+300);

//         qDebug() << "Drawing line from" << startPoint << "to" << endPoint; // Debug line

//         painter.drawLine(startPoint, endPoint);
//     }

//     painter.drawLine(10, 10, 100, 100); // Test line
// }



MainWindow::~MainWindow()
{
    delete ui;
}
