#include <stdio.h> //add include gaurd??
#include "buildBREP.h"
#ifndef _STRUCTS_
#include "structs.h"
#endif

void makeBREP(struct Orthograpic_set proj){
    int vertices=0;
    for (int i=0;i<3;i++){
        if (proj.projections[i].vertexNum>vertices){
            vertices=proj.projections[i].vertexNum;
        }//for now assuming that all p0ints visible from at least one view
    struct Vertex_2d* deltx_set=proj.projections[0].vertexList;
    float e1[2]=proj.correspoence1[0].coords-proj.correspoence0[0].coords;
    float e2[2]=proj.correspoence2[0].coords-proj.correspoence0[0].coords;
    float e3[2]=proj.correspoence3[0].coords-proj.correspoence0[0].coords;
    
    struct Vertex_2d* deltx_setd=proj.projections[1].vertexList;
    float e1d[2]=proj.correspoence1[1].coords-proj.correspoence0[1].coords;
    float e2d[2]=proj.correspoence2[1].coords-proj.correspoence0[1].coords;
    float e3d[2]=proj.correspoence3[1].coords-proj.correspoence0[1].coords;

    struct Vertex_2d* deltx_setdd=proj.projections[2].vertexList;
    float e1dd[2]=proj.correspoence1[2].coords-proj.correspoence0[2].coords;
    float e2dd[2]=proj.correspoence2[2].coords-proj.correspoence0[2].coords;
    float e3dd[2]=proj.correspoence3[2].coords-proj.correspoence0[2].coords;
    // there is a cleaner way of writing this 
    float scalar_set[vertices][3];
    // wait all point correspondences are needed.... brub


    }

}