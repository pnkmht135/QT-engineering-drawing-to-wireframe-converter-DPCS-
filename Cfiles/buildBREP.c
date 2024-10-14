#include <stdio.h> //add include gaurd??
#include <stdlib.h>//for malloc
#include <string.h>
#include "structs.h"
#include "buildBREP.h"
#ifndef _STRUCTS_
#endif

Vertex_2d*** ortho_vertexes(Orthograpic_set proj,brepObj *object){//takes empty brep object and filles vertex info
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
    Vertex_3d *list = (Vertex_3d*)malloc(sizeof(Vertex_3d) * (proj.projections[0].vertexNum * proj.projections[1].vertexNum));// how large should this be?
    // Vertex_2d* reference[proj.projections[0].vertexNum*proj.projections[1].vertexNum][3];
    Vertex_2d*** reference = (Vertex_2d***)malloc(sizeof(Vertex_2d**) * (proj.projections[0].vertexNum * proj.projections[1].vertexNum));

    for (int i = 0; i < proj.projections[0].vertexNum * proj.projections[1].vertexNum; i++) {
        reference[i] = (Vertex_2d**)malloc(sizeof(Vertex_2d*) * 3); // Allocate space for 3 pointers
    }



    int temp1[100];
    int temp2[100];
    int vertNum3d=0;
    for (int i=0;i<proj.projections[0].vertexNum;i++){//loop through vertexes of xy view (front)
        viewed_xy[i]=1;//mark this index as viewed
        int n=0;
        int m=0;
        int x=xy[i].coords[0];//x coords of the point
        int y=xy[i].coords[1];//y coords of the point
        for (int j=0;j<proj.projections[1].vertexNum && viewed_yz[j]==-1;j++){//loop through yz elements
            if (yz[j].coords[0]==y){ //If it has same y coord as the point in xy, we add it as an interest point
                temp1[n]=j; //temp1[n] stores the index of the vertex of interest
                n+=1;
            }
        }
        for (int j=0;j<proj.projections[2].vertexNum && viewed_xz[j]==-1;j++){//loop though xz elements
            if (xz[j].coords[0]==x){ //Ig it has the same x coord as the point in xy, we add it as a point of interest
                temp2[m]=j; //temp2[m] stores the index of the vertex of interest
                m+=1;
            }
        }
        for (int j=0;j<n;j++){ //loop though points of interest in the yz plane
            for(int k=0;k<m;k++){ //loop though points of interest in the xz plane
                if (yz[temp1[j]].coords[1]==xz[temp2[k]].coords[1]){ //If the z coordinate is the same
    //store the coordinates into list
                    list[vertNum3d].coords[0]=x;
                    list[vertNum3d].coords[1]=y;
                    list[vertNum3d].coords[2]=yz[temp1[j]].coords[1];
    // store corresponding graph points for future reference when creating 3d edges
                     if (vertNum3d < proj.projections[0].vertexNum * proj.projections[1].vertexNum) {
                    reference[vertNum3d][0]=&xy[i]; 
                    reference[vertNum3d][1]=&yz[temp1[j]];//hmmmmm
                    reference[vertNum3d][2]=&xz[temp2[k]];//hmmmmm
                    vertNum3d+=1;}
                     else {printf("error");}
                }
            }
        }
    }
    object->vertexList=list;
    object->vertexNum=vertNum3d;

    return reference;
}

int vertexEqual (Vertex_2d v1,Vertex_2d v2){
    if (v1.coords[0] == v2.coords[0] && v1.coords[1] == v2.coords[1]){
        return 1;
    }
    return 0;
}

int edgeExists(Vertex_2d v1,Vertex_2d v2) {
    for (int i=0;i<v1.edgesNum;i++){
        printf("v1: edgesNum=%d, edgeList=%p\n, i=%d", v1.edgesNum, v1.edgeList,i);
        if (v1.edgeList && i < v1.edgesNum){
        if (vertexEqual(v2,*(v1.edgeList[i].vertices[0]))||vertexEqual(v2,*(v1.edgeList[i].vertices[1]))){//seg fault
            return 1;
        }}
    }
    return 0;
}//edit, this needs to take in ortho set and use that?

void ortho_edges (brepObj *object,Orthograpic_set proj,Vertex_2d*** reference){
    int edgeNum=0;
    int maxEdges=(object->vertexNum * object->vertexNum);
    Edge_3d *list = (Edge_3d *)malloc(sizeof(Edge_3d) * (maxEdges));
    for (int i=0;i<object->vertexNum;i++){
        for (int j=i;j<object->vertexNum;j++){
            int exists0;
            int exists1;
            int exists2;
            if (reference[i][0] && reference[j][0] &&
                reference[i][1] && reference[j][1] &&
                reference[i][2] && reference[j][2]) {
                exists0 = edgeExists(*reference[i][0], *reference[j][0]);
                exists1 = edgeExists(*reference[i][1], *reference[j][1]);
                exists2 = edgeExists(*reference[i][2], *reference[j][2]);

                printf("e1 %d, e2 %d, e3 %d \n",exists0, exists1,exists2);

                if (exists0==1 && exists1==1 && exists2==1){
                    Edge_3d edge;
                    edge.loops[0]=NULL;
                    edge.loops[1]=NULL;
                    edge.vertices[0]=&(object->vertexList[i]);
                    edge.vertices[1]=&(object->vertexList[j]);
                    if (edgeNum < maxEdges) {
                        list[edgeNum] = edge;
                        edgeNum++;
                    } else {
                    printf("Warning: Max edges exceeded\n");}
                }
    //create 3d edge iff they have all orthographic projections have edge
            }
        }
     }
     object->edgeNum=edgeNum;

     object->edgeList=list;
     free(reference);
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

