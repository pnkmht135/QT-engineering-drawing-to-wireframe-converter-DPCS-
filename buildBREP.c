#include <stdio.h> //add include gaurd??
#include <string.h>
#include "buildBREP.h"
#ifndef _STRUCTS_
#include "structs.h"
#endif

void makeBREP(struct Orthograpic_set proj){
    if (!(proj.projections[0].vertexNum==proj.projections[1].vertexNum && proj.projections[2].vertexNum==proj.projections[1].vertexNum)){
        printf("Incomplete point descriptions given.");
        return;
    }

    int vertices=proj.projections[0].vertexNum;
    //for now assuming that all points given in each view

    struct Vertex_2d* deltx_set=proj.projections[0].vertexList;
    struct Vertex_2d* deltx_set1=proj.projections[1].vertexList;
    struct Vertex_2d* deltx_set2=proj.projections[2].vertexList;

    float eset[3][3][2]; //view, e, e coord
    for (int i=0;i<3;i++){ //i corresponds to the view
        for (int j=0;j<2;j++){
        eset[i][0][j]=proj.X1[i].coords[j]-proj.X0[i].coords[j];
        eset[i][1][j]=proj.X2[i].coords[j]-proj.X0[i].coords[j];
        eset[i][2][j]=proj.X3[i].coords[j]-proj.X0[i].coords[j];
        }
    }
    // there is a cleaner way of writing this 
    float scalar_set[vertices][3];
    // wait all point correspondences are needed.... brub
    struct Vertex_3d deltX_3d[vertices];
    for (int i=0;i<vertices;i++){//has correspondeces in deltx_set[i],deltx_setd[i],deltx_setdd[i]
        float a=eset[0][2][0]-(eset[0][2][1]*eset[0][1][0])/eset[0][1][1];
        float b=deltx_set[i].coords[1]*eset[0][1][0]/eset[0][1][1]-deltx_set[i].coords[0];
        float c=eset[0][0][0]-eset[0][0][1]*eset[0][1][0]/eset[0][1][1];
        float d=deltx_set1[i].coords[1]*eset[1][1][0]/eset[1][1][1]-deltx_set1[i].coords[0];
        float e=eset[1][0][0]-eset[1][0][1]*eset[1][1][0]/eset[1][1][1];

        deltX_3d[i].coords[0]=-(b-a*d)/(c-e*a); //alpha i
        deltX_3d[i].coords[2]=(c*deltX_3d[i].coords[0]-b)/a; //gamma i
        deltX_3d[i].coords[1]=(deltX_3d[i].coords[0]*eset[0][0][0]); //beta i
        
    }   
}
