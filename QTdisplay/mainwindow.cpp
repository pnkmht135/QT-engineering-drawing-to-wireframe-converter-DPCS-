#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "../Cfiles/structs.h"
#include "../Cfiles/buildBREP.h"
// #include "../Cfiles/jsonify.h"
#include "../Cfiles/WriteObj.h"
#include <QPainter>
#include <qpoint.h>
#include <QPaintEvent>
#include <stdlib.h>
#include <QRegularExpression>
#include <cmath>
#include <iostream>
using namespace std;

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
            if (coords.size()!=2){
                cout<<"Input Valid edge.";
                continue;
            }
            graph.vertexList[i].coords[0] = 100*coords[0].toDouble();
            graph.vertexList[i].coords[1] = 100*coords[1].toDouble();
            graph.vertexList[i].edgesNum = 0; // Initialize edges
            graph.vertexList[i].edgeList= ((Edge_2d*)malloc(sizeof(Edge_2d) * MAX_EDGES_PER_VERTEX));
        }

        // Handle edges
        QStringList edgeList = edgeText.split("\n", Qt::SkipEmptyParts);
        graph.edgeNum = edgeList.size();
        graph.edgeList = (Edge_2d*)malloc(sizeof(Edge_2d) * graph.edgeNum*2);

        // Edge_2d *dots=(Edge_2d*)malloc(sizeof(Edge_2d) * graph.edgeNum);
        // Vertex_2d** refdots=(Vertex_2d**)malloc(sizeof(Vertex_2d*)* graph.edgeNum *2);
        // int numdots=0;

        // Fill the edge list
        for (int i = 0; i < graph.edgeNum; ++i) {
            // Remove parentheses and split by comma
            QString edgeLine = edgeList[i].remove(QRegularExpression("[()]"));
            QStringList vertices = edgeLine.split(",", Qt::SkipEmptyParts);
            int vIndex1 = -1, vIndex2 = -1;
            if (vertices.size()!=4){
                cout<<"Input Valid edge.";
                continue;
            }
            // Find the correspoinding vertices of the edge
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
                graph.edgeList[i] = {{graph.vertexList[vIndex1], graph.vertexList[vIndex2]},0, &graph};
                graph.vertexList[vIndex1].edgeList[graph.vertexList[vIndex1].edgesNum++] = graph.edgeList[i];
                graph.vertexList[vIndex2].edgeList[graph.vertexList[vIndex2].edgesNum++] = graph.edgeList[i];
            }
            // if (vertices[4].toInt()==1){
            //     // store dotted edge for handling later incase line got split into dotted and undotted segment
            //     dots[numdots].dotted=1;
            //     dots[numdots]={{graph.vertexList[vIndex1], graph.vertexList[vIndex2]}, vertices[4].toInt(), &graph};
            //     refdots[2*numdots]=&graph.vertexList[vIndex1];
            //     refdots[2*numdots+1]=&graph.vertexList[vIndex2];
            //     numdots+=1;
            // }
            else {
                qDebug() << "Edge vertices not found:" << vertices;
                cout<< "Input valid Edges Please";
            }      
        };
        // for (int i=0;i<numdots;i++){
        //     //loop though all conncted edges ot find colinear edges
        //     for (int j=0;j<refdots[2*numdots]->edgesNum;j++){
        //         if (areEdgesCollinear(&dots[numdots],&refdots[2*numdots]->edgeList[j])){
        //             if (!vertexEqual(*refdots[2*numdots],refdots[2*numdots]->edgeList[j].vertices[0])){
        //                 graph.edgeList[graph.edgeNum]={{*refdots[2*numdots+1], graph.vertexList[0]},1, &graph};
        //             }
        //             else{graph.edgeList[graph.edgeNum]={{*refdots[2*numdots+1], graph.vertexList[1]},1, &graph};}
        //         }
        //     }
        // }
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
    // Loop *loops=potential_loops(&(this->object),orthoset);
    // face_Maker(&(this->object),orthoset,loops);

    // for (int i=0;i<object.loopNum;i++){
    //     for (int j=0;j<object.loopList[i].size;j++){
    //         qDebug() << i << j
    //                  << "("
    //                  << object.loopList[i].edgeList[j].vertices[0]->coords[0] << ", "
    //                  << object.loopList[i].edgeList[j].vertices[0]->coords[1] << ", "
    //                  << object.loopList[i].edgeList[j].vertices[0]->coords[2] << ")"
    //                  << "("
    //                  << object.loopList[i].edgeList[j].vertices[1]->coords[0] << ", "
    //                  << object.loopList[i].edgeList[j].vertices[1]->coords[1] << ", "
    //                  << object.loopList[i].edgeList[j].vertices[1]->coords[2] << ")";
    //     }
    // }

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
            if (instructions[0] == 'S' && instructions.size() == 2){
                double s=instructions[1].toDouble();
                for (int j = 0; j < object->vertexNum; j++) {
                    object->vertexList[j].coords[0]= s*object->vertexList[j].coords[0];
                    object->vertexList[j].coords[1]= s*object->vertexList[j].coords[1];
                    object->vertexList[j].coords[2]= s*object->vertexList[j].coords[2];
                }
            }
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

                    if(1-(ux*ux+uy*uy+uz*uz)>0.01 || 1-(ux*ux+uy*uy+uz*uz)<-0.01 ){ //check that a unit vector is entered
                        qDebug() << "Please submit a valid transformation.";
                        break;
                    }
                    double deg=instructions[4].toDouble()* (M_PI / 180.0);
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

void MainWindow::on_Project_clicked() {
    if (!this->object.vertexList){
        qDebug() << "Please submit an object.";
        return;
    }
    auto project = [&](QPlainTextEdit* plane, brepObj* object) {
        QString projText = plane->toPlainText();

        // Split the vertex input by new line for multiple vertices
        QStringList projList = projText.split("\n", Qt::SkipEmptyParts);

        // Fill the vertex list
        for (int i = 0; i < projList.size(); ++i) {
            QStringList specs = projList[i].split(",");
            double a=specs[0].toDouble();
            double b=specs[1].toDouble();
            double c=specs[2].toDouble();
            double d=specs[3].toDouble();
            if(projList[i].size()==4){
                for(int j=0; j<object->vertexNum;j++){
                    object->vertexList[j] = *projectVertexOntoPlane(&object->vertexList[j], a, b, c, d);
                }
            }
            else{
                qDebug() << "Please submit a valid transformation.";
            }
        }
    };

    project(ui->plane,&this->object);
    this->update();
    // After creating the graphs, open the paint window and set the graph data
    paintWindow->setObjectData(this->object); // Pass the created graphs
    paintWindow->show();
}

void MainWindow::on_Save_clicked(){
    paintWindow->savePng(ui->fileName->text());
}

void MainWindow::on_Slice_clicked() {
    if (!this->object.vertexList){
        qDebug() << "Please submit an object.";
        return;
    }
    auto transformation = [&](QPlainTextEdit* plane, brepObj* object) {
        QString sliceText = plane->toPlainText();
        Vertex_3d* newList=(Vertex_3d*)malloc(sizeof(Vertex_3d)*object->vertexNum*object->vertexNum);
        int newVnum=0;

        // Split the vertex input by new line for multiple vertices
        QStringList sliceList = sliceText.split("\n", Qt::SkipEmptyParts);

        // Fill the vertex list
        for (int i = 0; i < sliceList.size(); ++i) {
            QStringList specs = sliceList[i].split(",");
            double a=specs[0].toDouble();
            double b=specs[0].toDouble();
            double c=specs[0].toDouble();
            double d=specs[0].toDouble();
            bool kept = (specs[0].toInt() == 1);
            if(sliceList[i].size()==5){
                for(int j=0; j<object->vertexNum;j++){
                    double x=object->vertexList[j].coords[0];
                    double y=object->vertexList[j].coords[1];
                    double z=object->vertexList[j].coords[2];

                    if (kept==a*x+b*y+c*z<d){//vertex is to be discarded
                        for (int k=0;k<object->vertexList[j].edgesNum;k++){
                            Vertex_3d* other;
                            int oth;
                            if (vertexEqual3d(object->vertexList[j],*object->vertexList[j].edgeList[k]->vertices[0])){
                                other=object->vertexList[j].edgeList[k]->vertices[1];
                                oth=1;
                            }else{ other=object->vertexList[j].edgeList[k]->vertices[0];
                                oth=0;
                            }
                            double x1=object->vertexList[j].edgeList[k]->vertices[0]->coords[0];
                            double y1=object->vertexList[j].edgeList[k]->vertices[0]->coords[1];
                            double z1=object->vertexList[j].edgeList[k]->vertices[0]->coords[2];

                            if(kept==a*x1+b*y1+c*z1<d){
                                continue;
                            }
                            double dx=x1-x;
                            double dy=y1-y;
                            double dz=z1-z;
                            double denominator = a * dx + b * dy + c * dz;

                            if (denominator == 0) {
                                // The line is parallel to the plane, no intersection. should not happed
                                continue;
                            }
                            double t = (d - (a * x + b *y + c *z)) / denominator;
                            Vertex_3d* New=(Vertex_3d*)malloc(sizeof(Vertex_3d));
                            New->coords[0]=x+t*dx;
                            New->coords[1]=y+t*dy;
                            New->coords[2]=z+t*dz;
                            // New->edgesNum=0;
                            // New->edgeList=(Edge_3d**)malloc(sizeof(Edge_3d*)*object->vertexList[j].edgesNum*object->vertexList[j].edgesNum);

                            New->edgesNum=object->vertexList[j].edgesNum;
                            New->edgeList=object->vertexList[j].edgeList;
                            // for (int n=0;n<New->edgesNum;n++){//Basically move point onto the slicing plane.
                                // if(vertexEqual3d(object->vertexList[j],*object->vertexList[j].edgeList[n]->vertices[0])){
                                    // object->vertexList[j].edgeList[n]->vertices[0]=New;
                                    // oth=0;
                                // }else{
                                    // object->vertexList[j].edgeList[n]->vertices[1]=New;
                                    // oth=1;
                                // }//see if edge should be deleted or not
                                // double x1=object->vertexList[j].edgeList[k]->vertices[0]->coords[0];
                                // double y1=object->vertexList[j].edgeList[k]->vertices[0]->coords[1];
                                // double z1=object->vertexList[j].edgeList[k]->vertices[0]->coords[2];
                            // }
                            newList[newVnum]=*New;
                            newVnum++;

                        }
                    }else{
                        newList[newVnum]=object->vertexList[j];
                        newVnum++;
                    }
                }
                free(object->vertexList);
                object->vertexList=newList;
                object->vertexNum=newVnum;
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
