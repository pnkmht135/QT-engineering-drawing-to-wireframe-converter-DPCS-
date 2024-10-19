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
#include <cmath>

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

void MainWindow::on_Transform_clicked() {
    if (!this->object.vertexList){
        qDebug() << "Please submit an object.";
        return;
    }
    auto transformation = [&](QPlainTextEdit* transformations, brepObj* object) {
        QString transText = transformations->toPlainText();


        // Split the vertex input by new line for multiple vertices
        QStringList transList = transText.split("\n", Qt::SkipEmptyParts);
        transList.size();

        // Fill the vertex list
        for (int i = 0; i < transList.size(); ++i) {
            QStringList instructions = transList[i].split(",");
                if (instructions[0] == 'T' && instructions.size() == 4) {
                    double dx = 100 * instructions[1].toDouble();
                    double dy = 100 * instructions[2].toDouble();
                    double dz = 100 * instructions[3].toDouble();

                    // Apply translation to each vertex
                    for (int j = 0; j < object->vertexNum; j++) {
                        object->vertexList[j].coords[0] += dx;
                        object->vertexList[j].coords[1] += dy;
                        object->vertexList[j].coords[2] += dz;
                    }
                }
                if (instructions[0]=='R' && instructions.size()==5){
                    //add rotation matrix stuff
                    double ux= instructions[1].toDouble();
                    double uy= instructions[2].toDouble();
                    double uz= instructions[3].toDouble();
                    double deg=instructions[4].toDouble();
                    double cos0=cos(deg);
                    double sin0=sin(deg);
                    for (int j = 0; j < object->vertexNum; j++) {
                        double x=object->vertexList[j].coords[0];
                        double y=object->vertexList[j].coords[1];
                        double z=object->vertexList[j].coords[2];

                        object->vertexList[j].coords[0]=x*(ux*ux*(1-cos0)+cos0)+y*(ux*uy*(1-cos0)-uz*sin0)+z*(ux*uz*(1-cos0)+uy*sin0);
                        object->vertexList[j].coords[1]=x*(ux*uy*(1-cos0)+uz*sin0)+y*(uy*uy*(1-cos0)+cos0)+z*(uy*uz*(1-cos0)-ux*sin0);
                        object->vertexList[j].coords[2]=x*(ux*uz*(1-cos0)-uy*sin0)+y*(uy*uz*(1-cos0)+ux*sin0)+z*(uz*uz*(1-cos0)+cos0);
                    }
                }
                else{
                    qDebug() << "Please submit a valid transformation.";
                }
            }
        };

    transformation(ui->transformations,&this->object);
    this->update();
    // After creating the graphs, open the paint window and set the graph data
    paintWindow->setObjectData(this->object); // Pass the created graphs
    paintWindow->show();
}

MainWindow::~MainWindow()
{
    delete ui;
}
