#include <stdio.h> //add include gaurd??
#include <string.h>
#include "buildBREP.h"
#ifndef _STRUCTS_
#include "structs.h"
#endif

// void makeBREP_1(CorrospondingGraph_set proj){
// // This function uses 2 projections, where all point correspondences are given
//     if (!(proj.projections[0].vertexNum==proj.projections[1].vertexNum && proj.projections[2].vertexNum==proj.projections[1].vertexNum)){
//         printf("Incomplete point descriptions given.");
//         return;
//     }

//     int vertices=proj.projections[0].vertexNum;
//     //for now assuming that all points given in each view

//     Vertex_2d* deltx_set=proj.projections[0].vertexList;
//     Vertex_2d* deltx_set1=proj.projections[1].vertexList;
//     Vertex_2d* deltx_set2=proj.projections[2].vertexList;

//     float eset[3][3][2]; //view, e, e coord
//     for (int i=0;i<3;i++){ //i corresponds to the view
//         for (int j=0;j<2;j++){
//         eset[i][0][j]=proj.X1[i].coords[j]-proj.X0[i].coords[j];
//         eset[i][1][j]=proj.X2[i].coords[j]-proj.X0[i].coords[j];
//         eset[i][2][j]=proj.X3[i].coords[j]-proj.X0[i].coords[j];
//         }
//     }
//     // there is a cleaner way of writing this 
//     float scalar_set[vertices][3];
//     // wait all point correspondences are needed.... brub
//     Vertex_3d deltX_3d[vertices];
//     for (int i=0;i<vertices;i++){//has correspondeces in deltx_set[i],deltx_setd[i],deltx_setdd[i]
//         float a=eset[0][2][0]-(eset[0][2][1]*eset[0][1][0])/eset[0][1][1];
//         float b=deltx_set[i].coords[1]*eset[0][1][0]/eset[0][1][1]-deltx_set[i].coords[0];
//         float c=eset[0][0][0]-eset[0][0][1]*eset[0][1][0]/eset[0][1][1];
//         float d=deltx_set1[i].coords[1]*eset[1][1][0]/eset[1][1][1]-deltx_set1[i].coords[0];
//         float e=eset[1][0][0]-eset[1][0][1]*eset[1][1][0]/eset[1][1][1];

// // alpha i (3d x coordinate)
//         deltX_3d[i].coords[0]=-(b-a*d)/(c-e*a); //alpha i
// // gamma i (3d z coordinate)
//         deltX_3d[i].coords[2]=(-c*deltX_3d[i].coords[0]-b)/a; //gamma i
// // beta i (3d y coordinate)
//         deltX_3d[i].coords[1]=(deltx_set[i].coords[0]-deltX_3d[i].coords[0]*eset[0][0][0]-deltX_3d[i].coords[2]*eset[0][2][0])/eset[0][1][0]; //beta i    
//     }   

//     brepObj object;
//     object.vertexNum=vertices;
//     object.vertexList=deltX_3d;

//     // ADD EDGES AND FACES LATER
    
// }

Vertex_2d *ortho_vertexes(Orthograpic_set proj,brepObj object){//takes empty brep object and filles vertex info
    //assume first view is the front (xy) plane
    Vertex_2d *xy=proj.projections[0].vertexList;
    Vertex_2d *yz=proj.projections[1].vertexList;
    Vertex_2d *xz=proj.projections[2].vertexList;

    int viewed_xy[proj.projections[0].vertexNum];
    memset(viewed_xy, -1, proj.projections[0].vertexNum * sizeof(int));
    int viewed_yz[proj.projections[1].vertexNum];
    memset(viewed_yz, -1, proj.projections[1].vertexNum * sizeof(int));
    int viewed_xz[proj.projections[2].vertexNum];
    memset(viewed_xz, -1, proj.projections[2].vertexNum * sizeof(int));
//the viewed_ will hold bools which keep track of whether the corresponding 2d verted
//(same index in 2d graph) has been accounted for or not.
    Vertex_3d list[proj.projections[0].vertexNum*proj.projections[1].vertexNum];// how large should this be?
    Vertex_2d* reference[proj.projections[0].vertexNum*proj.projections[1].vertexNum][3];
    
    int temp1[100];
    int temp2[100];
    int vertNum3d=0;
    for (int i=0;i<proj.projections[0].vertexNum;i++){//loop through 
        viewed_xy[i]=1;//make a pointer to the 2d verted?? how will this work
        int n=0;
        int m=0;
        int x=xy[i].coords[0];//x
        int y=xy[i].coords[1];//y
        for (int j=0;j<proj.projections[1].vertexNum,viewed_yz[j]==-1;j++){//loop through yz elements
            if (yz[j].coords[0]==y){
                temp1[n]=j; //temp1[n] stores the index of the vertex of interest
                n+=1;
            }
        }
        for (int j=0;j<proj.projections[2].vertexNum,viewed_xz[j]==-1;j++){//loop though xz elements
            if (xz[j].coords[0]==x){
                temp2[m]=j; //temp2[m] stores the index of the vertex of interest
                m+=1;
            }
        }
        for (int j=0;j<n;j++){
            for(int k=0;k<m;k++){
                if (yz[temp1[j]].coords[1]==xz[temp2[k]].coords[1]){
                    viewed_yz[temp1[j]]=1; //mark the vertex of interest as viewed
                    viewed_xz[temp2[k]]=1; //mark the vertex of interest as viewed
                    list[vertNum3d].coords[0]=x;
                    list[vertNum3d].coords[1]=y;
                    list[vertNum3d].coords[2]=yz[temp1[j]].coords[1];
    // store corresponding graph points for future reference when creating 3d edges
                    reference[vertNum3d][0]=&xy[i]; 
                    reference[vertNum3d][1]=&yz[j];
                    reference[vertNum3d][2]=&xz[k];
                    vertNum3d+=1;
                }
            }
        }
    }
    object.vertexList=list;
    object.vertexNum=vertNum3d;

    return reference;
}

int edgeExists(Vertex_2d v1,Vertex_2d v2) {
    if (v1.coords[0] == v2.coords[0] && v1.coords[1] == v2.coords[1]){
        return 1;
    }
    for (int i=0;i<v1.edgesNum;i++){
        if (v1.edgeList[i].vertices[0]==&v2 || v1.edgeList[i].vertices[1]==&v2){
            return 1;
        }
    }
    return 0;
}

void ortho_edges (brepObj object,Orthograpic_set proj,Vertex_2d** reference){
    //issue: how to refer back to 2d points once we have the 2d set? make a list and return in 
    //make a list L such that L[i] countaions 3 pointers corresponding to 2d points of 3d point i? 
    int edgeNum=0;
    Edge_3d list[object.vertexNum*object.vertexNum];
    for (int i=0;i<object.vertexNum;i++){
        for (int j=i;j<object.vertexNum;j++){
            if (edgeExists(reference[i][0],reference[j][0]) && edgeExists(reference[i][1],reference[j][1]) && edgeExists(reference[i][2],reference[j][2])){
                Edge_3d edge;
                edge.loops[0]=NULL;
                edge.loops[1]=NULL;
                edge.vertices[0]=&(object.vertexList[i]);
                edge.vertices[1]=&(object.vertexList[j]);
                list[edgeNum]=edge;
                edgeNum+=1;
    //create 3d edge iff they have all orthographic projections have edge
            }
        }
     }
     object.edgeNum=edgeNum;
     object.edgeList=list;
     free(reference);//is this the working?
     return;
}//Need to account for the edge cases where a continous edge appears to 
// be non-continous when an vertex projects on top of it

int areEdgesCoplanar(Edge_3d line1, Edge_3d line2, Edge_3d line3) {
    // Calculate direction vectors
    float d1[] = {line1.vertices[1]->coords[0] - line1.vertices[0]->coords[0], line1.vertices[1]->coords[1] - line1.vertices[0]->coords[1], line1.vertices[1]->coords[0] - line1.vertices[2]->coords[2]};
    float d2[] = {line2.vertices[1]->coords[0] - line2.vertices[0]->coords[0], line2.vertices[1]->coords[1] - line2.vertices[0]->coords[1], line2.vertices[1]->coords[0] - line2.vertices[2]->coords[2]};
    float d3[] = {line3.vertices[1]->coords[0] - line3.vertices[0]->coords[0], line3.vertices[1]->coords[1] - line3.vertices[0]->coords[1], line1.vertices[1]->coords[0] - line3.vertices[2]->coords[2]};
    // Point d2 = {line2.end.x - line2.start.x, line2.end.y - line2.start.y, line2.end.z - line2.start.z};
    // Point d3 = {line3.end.x - line3.start.x, line3.end.y - line3.start.y, line3.end.z - line3.start.z};

    // Vector from line1.start to line2.start
    // float vAC[] = {line2.start.x - line1.start.x, line2.start.y - line1.start.y, line2.start.z - line1.start.z};
    float vAC[] = {line2.vertices[0]->coords[0] - line1.vertices[0]->coords[0], line2.vertices[0]->coords[1] - line1.vertices[0]->coords[1], line2.vertices[0]->coords[0] - line1.vertices[2]->coords[2]};

    // Calculate the scalar triple product (determinant)
    float volume = d1[0] * (d2[1] * vAC[2] - d2[2] * vAC[1]) -
                   d1[1] * (d2[0] * vAC[2] - d2[2] * vAC[0]) +
                   d1[2] * (d2[0] * vAC[1] - d2[1] * vAC[0]);

    return volume == 0; // 1 if coplanar, 0 otherwise
}

// Loop *potential_loops(brepObj object,Orthograpic_set proj){ //Do BFS to find loops, only take coplanar loops, use loopnum to see which edgea already explored
//     for (int i=0;i<object.edgeNum;i++){
        
//     }
// }

// Loop *real_loops(brepObj object,Orthograpic_set proj){
//     for (int i=0;i<object.edgeNum;i++){
//         if (object.edgeList[i].loops[1]!=NULL){
            
//         }
//     }
// }

