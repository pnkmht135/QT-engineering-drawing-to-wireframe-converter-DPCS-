#ifndef MY_STRUCTS_H //INCLUDE GUARD
#define MY_STRUCTS_H

#ifdef __cplusplus
extern "C" { //SO THAT C++ CAN ALSO USE THE STRUCTS
#endif
    

// Forward declarations
typedef struct Edge_3d Edge_3d;
typedef struct Loop Loop;
typedef struct Face Face;
typedef struct Edge_2d Edge_2d;
typedef struct Graph Graph;
typedef struct brepObj brepObj;

typedef struct {
    float coords[3];

    int edgesNum; //how many edges is the vertex associated with
    Edge_3d **edgeList; //list of associated edges
    
    brepObj *object;
}Vertex_3d;

typedef struct Edge_3d{
    Vertex_3d *vertices[2]; //list of 2 vertex pointers

    Loop *loops[2]; //Every edge will be associaged with 2 loops/faces
    int loopNum; //Used to check edge validity 

    brepObj *object;
}Edge_3d; //error structs.h:33:2: Typedef redefinition with different types ('struct Edge_3d' vs 'struct Edge_3d')


typedef struct Loop{
    int counterclock; //boolean identifer, will either be 1 or 0
    int size;
    Edge_3d *edgeList;
    // int *signList; // holds boolean 0/1 corresponding to the direction of the edge in edgeList
    Face *face;
//May have many associated edges (size), thus it will have a list of edges

    struct brepObj* object;
}Loop;

typedef struct Face{
    int size;
    struct Loop *list;

    struct brepObj *object;
}Face;

typedef struct brepObj{
    int vertexNum;
    Vertex_3d *vertexList;

    int edgeNum;
    Edge_3d *edgeList;

    int loopNum;
    Loop *loopList;

    int faceNum;
    Face *faceList;
}brepObj;

typedef struct {
    float coords[2];

    int edgesNum; //how many edges is the vertex associated with
    Edge_2d *edgeList; //list of associated edges
    
    struct Graph *graph;
}Vertex_2d;

typedef struct Edge_2d{
    Vertex_2d vertices[2]; //list of 2 vertex pointers

    int dotted; //is the edge/segment dotted or not
// change so that it has dotted segment info so that it can store
// info even if only afew parts are dotted??

    struct Graph *graph;
}Edge_2d ;

typedef struct Graph{
    int vertexNum;
    Vertex_2d *vertexList;

    int edgeNum;
    Edge_2d *edgeList;
}Graph;

typedef struct {
    Graph projections[3];
// Assume that the index number of vertex in each graph corresponds to the point label.
// ok so here the third view is needed for the edges? 

    Vertex_2d X0[3]; //point x0 in all projections
    Vertex_2d X1[3]; //point x1 in all projections
    Vertex_2d X2[3]; //point x2 in all projections
    Vertex_2d X3[3]; //point x3 in all projections
//each point correspondence is a list of 3 vertexes, one in each projection
}CorrospondingGraph_set;

typedef struct {
    Graph projections[3];
// Assure that the index number of vertex in each graph corresponds to the point label.

    // struct Vertex_2d X0[3]; //point x0 in all projections
    // struct Vertex_2d X1[3]; //point x1 in all projections
    // struct Vertex_2d X2[3]; //point x2 in all projections
    // struct Vertex_2d X3[3]; //point x3 in all projections
//each point correspondence is a list of 3 vertexes, one in each projection
}Orthograpic_set;

typedef struct 
{
    float x;
    float y;
    float z;
}Translation_vector;

typedef struct {
    float x;
    float y;
    float z;
}Unit_vector;

typedef struct{
    int Kept_side;

    float x;
    float y;
    float z;
    float RHS;
}Slicing_plane;

#ifdef __cplusplus
}
#endif

#endif
