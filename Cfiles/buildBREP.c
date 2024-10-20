#include <stdio.h> //add include gaurd??
#include <stdlib.h>//for malloc
#include <string.h>
#include <stdbool.h>
#include "structs.h"
#include "buildBREP.h"
#include <math.h>
// #include "jsonify.h"

Vertex_2d*** ortho_vertexes(Orthograpic_set proj,brepObj *object){//takes empty brep object and filles vertex info
    //assume first view is the front (xy) plane
    Vertex_2d *xy=proj.projections[0].vertexList;
    Vertex_2d *yz=proj.projections[1].vertexList;
    Vertex_2d *xz=proj.projections[2].vertexList;
    int maxEdges=(proj.projections[0].vertexNum * proj.projections[1].vertexNum * proj.projections[2].vertexNum);

//the viewed_ will hold bools which keep track of whether the corresponding 2d verted
//(same index in 2d graph) has been accounted for or not.
    Vertex_3d *list = (Vertex_3d*)malloc(sizeof(Vertex_3d) * (proj.projections[0].vertexNum * proj.projections[1].vertexNum));// how large should this be?
    // Vertex_2d* reference[proj.projections[0].vertexNum*proj.projections[1].vertexNum][3];
    Vertex_2d*** reference = (Vertex_2d***)malloc(sizeof(Vertex_2d**) * (proj.projections[0].vertexNum * proj.projections[1].vertexNum));

    for (int i = 0; i < proj.projections[0].vertexNum * proj.projections[1].vertexNum; i++) {
        reference[i] = (Vertex_2d**)malloc(sizeof(Vertex_2d*) * 3); // Allocate space for 3 pointers
    }
    int *temp1 = (int *)malloc(sizeof(int) * 100);
    int *temp2 = (int *)malloc(sizeof(int) * 100);
    int vertNum3d=0;
    for (int i=0;i<proj.projections[0].vertexNum;i++){//loop through vertexes of xy view (front)
        int n=0;
        int m=0;
        int x=xy[i].coords[0];//x coords of the point
        int y=xy[i].coords[1];//y coords of the point
        for (int j=0;j<proj.projections[1].vertexNum;j++){//loop through yz elements
            if (yz[j].coords[0]==y){ //If it has same y coord as the point in xy, we add it as an interest point
                temp1[n]=j; //temp1[n] stores the index of the vertex of interest
                // printf("i %d",j);
                n+=1;
            }
        }
        for (int j=0;j<proj.projections[2].vertexNum;j++){//loop though xz elements
            if (xz[j].coords[0]==x){ //Ig it has the same x coord as the point in xy, we add it as a point of interest
                temp2[m]=j; //temp2[m] stores the index of the vertex of interest
                // printf("j %d",j);
                m+=1;
            }
        }
        for (int j=0;j<n;j++){ //loop though points of interest in the yz plane
            for(int k=0;k<m;k++){ //loop though points of interest in the xz plane
                if (yz[temp1[j]].coords[1]==xz[temp2[k]].coords[1]){ //If the z coordinate is the same
    //store the coordinates into list
                    list[vertNum3d].edgeList = (Edge_3d**)malloc(sizeof(Edge_3d*) * maxEdges);
                    list[vertNum3d].edgesNum=0;
                    list[vertNum3d].coords[0]=x;//Malloc the edgelist?
                    list[vertNum3d].coords[1]=y;
                    list[vertNum3d].coords[2]=yz[temp1[j]].coords[1];
    // store corresponding graph points for future reference when creating 3d edges
                     if (vertNum3d < proj.projections[0].vertexNum * proj.projections[1].vertexNum) {
                    // printf("v1:%d %d v2:%d %d v3%d %d",xy[i].coords[0],xy[i].coords[1],yz[temp1[j]].coords[0],yz[temp1[j]].coords[1],xz[temp2[k]].coords[0],xz[temp1[k]].coords[1]);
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
    free(temp1);
    free(temp2);
    return reference;
}

bool vertexEqual (Vertex_2d v1,Vertex_2d v2){
    if (v1.coords[0] == v2.coords[0] && v1.coords[1] == v2.coords[1]){
        return 1;
    }
    return 0;
}

bool vertexEqual3d (Vertex_3d v1,Vertex_3d v2){
    if (v1.coords[0] == v2.coords[0] && v1.coords[1] == v2.coords[1] && v1.coords[2] == v2.coords[2]){
        return 1;
    }
    return 0;
}

int edgeExists(Vertex_2d v1,Vertex_2d v2) {
    if (vertexEqual(v1,v2)==1){
        return 1;
    }
    for (int i=0;i<v1.edgesNum;i++){
        // printf("v1: edgesNum=%d, edgeList[i]=%d %d, i=%d\n", v1.edgesNum, v1.edgeList[i].vertices[1].coords[0],v1.edgeList[i].vertices[1].coords[1],i);
        if (v1.edgeList && i < v1.edgesNum){
        if (vertexEqual(v2,(v1.edgeList[i].vertices[0]))||vertexEqual(v2,(v1.edgeList[i].vertices[1]))){//seg fault
            return 1;
        }}//make sure edgelist.vertices is malloced to get rid of
    }
    return 0;
}//edit, this needs to take in ortho set and use that?

Vertex_2d* find_Projections(Orthograpic_set proj,Vertex_3d point){
    Vertex_2d xy;
    Vertex_2d yz;
    Vertex_2d xz;
    for (int k=0;k<proj.projections[0].vertexNum;k++){//find its vertex in xy plane
        if(proj.projections[0].vertexList[k].coords[0]==point.coords[0] && proj.projections[0].vertexList[k].coords[1]==point.coords[1]){
            xy=proj.projections[0].vertexList[k];
            break;
        }
    }
    for (int k=0;k<proj.projections[1].vertexNum;k++){//find its vertex in yz plane
        if(proj.projections[1].vertexList[k].coords[0]==point.coords[1] && proj.projections[1].vertexList[k].coords[1]==point.coords[2]){
            yz=proj.projections[1].vertexList[k];
            break;
        }
    }
    for (int k=0;k<proj.projections[2].vertexNum;k++){//find tis vertex in xz plane
        if(proj.projections[2].vertexList[k].coords[0]==point.coords[0] && proj.projections[2].vertexList[k].coords[1]==point.coords[2]){
            xz=proj.projections[2].vertexList[k];
            break;
        }
    }
    Vertex_2d* list=(Vertex_2d*)malloc(sizeof(Vertex_2d)*3);
    list[0]=xy;
    list[1]=yz;
    list[2]=xz;
    return list;
}

void ortho_edges (brepObj *object,Orthograpic_set proj,Vertex_2d*** reference){
    //Try do this without use of reference to at least get it working
    int edgeNum=0;
    int maxEdges=(object->vertexNum * object->vertexNum);
    Edge_3d *list = (Edge_3d *)malloc(sizeof(Edge_3d) * (maxEdges));
    Vertex_2d xy;
    Vertex_2d yz;
    Vertex_2d xz;
    Vertex_2d xy1;
    Vertex_2d yz1;
    Vertex_2d xz1;
    Vertex_2d* pList;
    Vertex_2d* compList;
    for (int i=0;i<object->vertexNum;i++){
        //TRY HAVE BREP OBJECT HAVE OTHROSET AS PART OF IT?????
        Vertex_2d* pList=find_Projections(proj,object->vertexList[i]);//find its projection points
        for (int j=i+1;j<object->vertexNum;j++){//check against all other edges
            Vertex_2d* compList=find_Projections(proj,object->vertexList[j]);
            int exists0 = edgeExists(pList[0],compList[0]);
            int exists1 = edgeExists(pList[1],compList[1]);
            int exists2 = edgeExists(pList[2],compList[2]);
            // printf("Checking edges: exists0=%d, exists1=%d, exists2=%d\n", exists0, exists1, exists2);
            if (exists0+exists1+exists2==3){
                Edge_3d edge;
                edge.loops[0]=NULL;
                edge.loops[1]=NULL;
                edge.loopNum=-1;
                edge.vertices[0]=&(object->vertexList[i]);
                edge.vertices[1]=&(object->vertexList[j]);
                // Edge_3d *newEdgeForI = (Edge_3d*)malloc(sizeof(Edge_3d));
                // *newEdgeForI = edge; // Copy the edge to a new instance
                object->vertexList[i].edgeList[object->vertexList[i].edgesNum] = &edge;//should I change vertices to have list of pointers to edge instead?
                object->vertexList[i].edgesNum += 1;

                // Edge_3d *newEdgeForJ = (Edge_3d*)malloc(sizeof(Edge_3d));
                // *newEdgeForJ = edge; // Copy the edge to a new instance
                object->vertexList[j].edgeList[object->vertexList[j].edgesNum] = &edge;
                object->vertexList[j].edgesNum += 1;
                if (edgeNum < maxEdges) {
                    list[edgeNum] = edge;
                    edgeNum++;
                } else {
                printf("Warning: Max edges exceeded\n");}
            }
            free(compList);
            // //create 3d edge iff they have all orthographic projections have edge
        }free(pList);
    }
    // for (int i=0;i<object->vertexNum;i++){//loop throught the 3d vertexes
    //     for (int j=i;j<object->vertexNum;j++){//check against all other edges
    //         int exists0;
    //         int exists1;
    //         int exists2;
    //         if (reference[i][0] && reference[j][0] &&
    //             reference[i][1] && reference[j][1] &&
    //             reference[i][2] && reference[j][2]) {
    //             exists0 = edgeExists(*reference[i][0], *reference[j][0]);
    //             exists1 = edgeExists(*reference[i][1], *reference[j][1]);//SEGMENTATION FAULT!!!! :((((((
    //             exists2 = edgeExists(*reference[i][2], *reference[j][2]);

    //             // printf("e1 %d, e2 %d, e3 %d \n",exists0, exists1,exists2);

    //             if (exists0==1 && exists1==1 && exists2==1){
    //                 Edge_3d edge;
    //                 edge.loops[0]=NULL;
    //                 edge.loops[1]=NULL;
    //                 edge.vertices[0]=&(object->vertexList[i]);
    //                 edge.vertices[1]=&(object->vertexList[j]);
    //                 if (edgeNum < maxEdges) {
    //                     list[edgeNum] = edge;
    //                     edgeNum++;
    //                 } else {
    //                 printf("Warning: Max edges exceeded\n");}
    //             }
    // //create 3d edge iff they have all orthographic projections have edge
    //         }
    //     }
    //  }
     object->edgeNum=edgeNum;

     object->edgeList=list;
     // free(reference);
     return;
}//Need to account for the edge cases where a continous edge appears to
// be non-continous when an vertex projects on top of it

int areEdgesCoplanar(Edge_3d line1, Edge_3d line2, Edge_3d line3) {
    // Calculate direction vectors
    float d1[] = {line1.vertices[1]->coords[0] - line1.vertices[0]->coords[0], line1.vertices[1]->coords[1] - line1.vertices[0]->coords[1], line1.vertices[1]->coords[0] - line1.vertices[0]->coords[2]};
    float d2[] = {line2.vertices[1]->coords[0] - line2.vertices[0]->coords[0], line2.vertices[1]->coords[1] - line2.vertices[0]->coords[1], line2.vertices[1]->coords[0] - line2.vertices[0]->coords[2]};
    float d3[] = {line3.vertices[1]->coords[0] - line3.vertices[0]->coords[0], line3.vertices[1]->coords[1] - line3.vertices[0]->coords[1], line1.vertices[1]->coords[0] - line3.vertices[0]->coords[2]};

    float vAC[] = {line2.vertices[0]->coords[0] - line1.vertices[0]->coords[0], line2.vertices[0]->coords[1] - line1.vertices[0]->coords[1], line2.vertices[0]->coords[0] - line1.vertices[0]->coords[2]};

    // Calculate the scalar triple product (determinant)
    float volume = d1[0] * (d2[1] * vAC[2] - d2[2] * vAC[1]) -
                   d1[1] * (d2[0] * vAC[2] - d2[2] * vAC[0]) +
                   d1[2] * (d2[0] * vAC[1] - d2[1] * vAC[0]);

    return volume == 0; // 1 if coplanar, 0 otherwise
}

Loop *potential_loops(brepObj *object,Orthograpic_set proj){ //Do BFS to find loops, only take coplanar loops, use loopnum to see which edgea already explored
    // Dynamic array to hold potential loops
    Loop* loops = (Loop*)malloc(sizeof(Loop) * object->edgeNum);
    int loopCount = 0;

    // Track visited edges
    bool* visited = (bool*)calloc(object->edgeNum, sizeof(bool));
    Edge_3d** stack = (Edge_3d**)malloc(sizeof(Edge_3d*) * object->edgeNum);
    for (int i = 0; i < object->edgeNum; i++) {
        if (object->edgeList[i].loopNum==0) continue; // Skip already visited edges

        // Start a new loop
        Loop currentLoop;
        currentLoop.edgeList = (Edge_3d*)malloc(sizeof(Edge_3d) * object->edgeNum);
        currentLoop.size = 0;
        currentLoop.counterclock = 1; // Initialize as needed
        // currentLoop.signList = (int*)malloc(sizeof(int) * object.edgeNum); // Allocate signList
        currentLoop.face = NULL; // Placeholder for face association
        currentLoop.object = object; // Reference to the brepObj

        // Stack for DFS
        int stackIndex = 0;

        // Push the initial edge onto the stack
        stack[stackIndex] = &(object->edgeList[i]);
        stackIndex+=1;
        while (stackIndex > 0) {//DFS
            stackIndex-=1;
            Edge_3d* currentEdge = stack[stackIndex];//segment
            // visited[i] = true; // Mark the edge as visited
            object->edgeList[i].loopNum=0; //Mark edge as visited
            currentEdge->loopNum=i; //used to track if visited or not

            // Add the edge to the current loop
            // if (currentLoop.size < object->edgeNum) {
                currentLoop.edgeList[currentLoop.size] = *currentEdge;//seg fault? no?
                currentLoop.size+=1;
            // }else{printf("What in the hell");}//keeps printing this

            // Find all edges connected to the current edge
            for (int j=0;j<currentEdge->vertices[0]->edgesNum;j++){//Segmentation fault! (has to do wuth above ka if statement) currentEdge->vertices are not there??
                if(currentEdge->vertices[0]->edgeList[j]->loopNum!=0){//segmentation fault (not fixed)
                    stack[stackIndex] = (currentEdge->vertices[0]->edgeList[j]); //segmentation fault edgenum of v[0] still coming to be garbage
                    stackIndex+=1;
                }
            }
        }

        // Check if all edges in the current loop are coplanar
        bool coplanar = true;
        for (int k = 1; k < currentLoop.size && coplanar; k++) {
            for (int j=k+1;j<currentLoop.size && coplanar;j++){
            if (!areEdgesCoplanar(currentLoop.edgeList[0], currentLoop.edgeList[k], currentLoop.edgeList[j])) {
                coplanar = false;
            }}
        }

        if (coplanar) {
            // Save the identified loop if it is coplanar
            loops[loopCount++] = currentLoop;
        } else {
            // Free the current loop's edges and signList if not coplanar
            free(currentLoop.edgeList);
        }
    }
    // Clean up
    free(visited);
    free(stack);

    // Resize loops array to actual count of loops found
    if (loopCount==0){
        printf("No Loops Found");
        return NULL;
    }
    loops = (Loop*)realloc(loops, sizeof(Loop) * loopCount);

    // Returning the list of potential loops
    object->loopNum=loopCount;
    object->loopList=loops;
    return loops;
}

// Loop *real_loops(brepObj object,Orthograpic_set proj){
//     for (int i=0;i<object.edgeNum;i++){
//         if (object.edgeList[i].loops[1]!=NULL){
            
//         }
//     }
// }

void face_Maker(brepObj *object,Orthograpic_set proj, Loop *loops){
    Face *list=(Face*)malloc(sizeof(Face)*object->loopNum);
    for (int i=0;i<object->loopNum;i++){
        Face currentFace;
        currentFace.object=object;
        currentFace.size=1;
        currentFace.list=&loops[i];
    }
    object->faceList=list;
    object->faceNum=object->loopNum;
    return;
}

int areEdgesCollinear(const Edge_2d *edge1, const Edge_2d *edge2) {
    // Extract the vertices from the edges
    Vertex_2d v1 = edge1->vertices[0];
    Vertex_2d v2 = edge1->vertices[1];
    Vertex_2d v3 = edge2->vertices[0];
    Vertex_2d v4 = edge2->vertices[1];

    // Calculate the direction vectors for the edges
    float dx1 = v2.coords[0] - v1.coords[0];
    float dy1 = v2.coords[1] - v1.coords[1];
    float dx2 = v4.coords[0] - v3.coords[0];
    float dy2 = v4.coords[1] - v3.coords[1];

    // Check if the vectors are scalar multiples (using cross product)
    return fabs(dx1 * dy2 - dy1 * dx2) < 1e-6; // Use a small threshold for comparison
}


