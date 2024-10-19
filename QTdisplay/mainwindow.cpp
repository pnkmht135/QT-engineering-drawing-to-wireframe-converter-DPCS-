#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "../Cfiles/structs.h"
#include "../Cfiles/buildBREP.h"
#include "../Cfiles/jsonify.h"
#include "../Cfiles/WriteObj.h"
#include <QPainter>
#include <qpoint.h>
#include <QPaintEvent>
#include <stdlib.h>
#include <QRegularExpression>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    paintWindow = new PaintWindow(); // Create the paint window
}

void MainWindow::on_submitGraphs_clicked() {
    // Clear previous data
    this->object.vertexList = nullptr;
    this->object.edgeList = nullptr;


    // Create three graphs
    Graph graphs[3];

    // Function to parse input and create a graph
    auto createGraph = [&](QPlainTextEdit* vertexInput, QPlainTextEdit* edgeInput,Graph& graph) {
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
            graph.vertexList[i].coords[0] = 100*coords[0].toDouble();
            graph.vertexList[i].coords[1] = 100*coords[1].toDouble();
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
                if (graph.vertexList[j].coords[0] == vertices[0].toDouble()*100 &&
                    graph.vertexList[j].coords[1] == vertices[1].toDouble()*100) {
                    vIndex1 = j;
                }
                if (graph.vertexList[j].coords[0] == vertices[2].toDouble()*100 &&
                    graph.vertexList[j].coords[1] == vertices[3].toDouble()*100) {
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
    Loop *loops=potential_loops(&(this->object),orthoset);
    face_Maker(&(this->object),orthoset,loops);

    for (int i=0;i<object.loopNum;i++){
        for (int j=0;j<object.loopList[i].size;j++){
            qDebug() << "("
                     << object.loopList[i].edgeList[j].vertices[0]->coords[0] << ", "
                     << object.loopList[i].edgeList[j].vertices[0]->coords[1] << ", "
                     << object.loopList[i].edgeList[j].vertices[0]->coords[2] << ")";
        }
    }

    QString filename = ui->fileName->text();
    if (!filename.endsWith(".obj", Qt::CaseInsensitive)) {
        filename += ".obj"; // Append .obj if not already present
    }

    // if (!filename.isEmpty()) {
    //     saveBrepObj(&this->object, filename.toStdString().c_str());
    // } else {
    //     qDebug() << "Filename is empty.";
    // }

    // Refresh the display
    this->update();
    // After creating the graphs, open the paint window and set the graph data
    paintWindow->setObjectData(this->object); // Pass the created graphs
    paintWindow->show(); // Show the new window
}

MainWindow::~MainWindow()
{
    delete ui;
}
