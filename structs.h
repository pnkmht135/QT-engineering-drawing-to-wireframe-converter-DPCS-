
struct Vertex_3d {
    float coords[3];

    int edgesNum; //how many edges is the vertex associated with
    struct Edge_3d* edgeList; //list of associated edges
    
    struct brepObj* object;
};

struct Edge_3d {
    struct Vertex_3d* vertices[2]; //list of 2 vertex pointers

    struct Loop* loops[2]; //Every edge will be associaged with 2 loops/faces
    
    struct brepObj* object;
};

struct Loop {
    int counterclock; //boolean identifer, will either be 1 or 0
    int size;
    struct Edge_3d* edgeList;
    int* signList; // holds boolean 0/1 corresponding to the direction of the edge in edgeList
    struct Face* face;
//May have many associated edges (size), thus it will have a list of edges

    struct brepObj* object;
};

struct Face
{
    int size;
    struct Loop* list;

    struct brepObj* object;
};

struct brepObj {
    int vertexNum;
    struct Vertex_3d* vertexList;

    int edgeNum;
    struct Edge_3d* edgeList;

    int loopNum;
    struct Loop* loopList;

    int faceNum;
    struct Face* faceList;
};

struct Vertex_2d {
    float coords[2];

    int edgesNum; //how many edges is the vertex associated with
    struct Edge_2d* edgeList; //list of associated edges
    
    struct Graph* graph;
};

struct Edge_2d {
    struct Vertex_2d* vertices[2]; //list of 2 vertex pointers

    int dotted; //is the edge/segment dotted or not
// change so that it has dotted segment info so that it can store
// info even if only afew parts are dotted??

    struct Graph* graph;
};

struct Graph {
    int vertexNum;
    struct Vertex_2d* vertexList;

    int edgeNum;
    struct Edge_2d* edgeList;
};

struct CorrospondingGraph_set {
    struct Graph projections[3];
// Assume that the index number of vertex in each graph corresponds to the point label.
// ok so here the third view is needed for the edges? 

    struct Vertex_2d X0[3]; //point x0 in all projections
    struct Vertex_2d X1[3]; //point x1 in all projections
    struct Vertex_2d X2[3]; //point x2 in all projections
    struct Vertex_2d X3[3]; //point x3 in all projections
//each point correspondence is a list of 3 vertexes, one in each projection
};

struct Orthograpic_set {
    struct Graph projections[3];
// Assure that the index number of vertex in each graph corresponds to the point label.

    // struct Vertex_2d X0[3]; //point x0 in all projections
    // struct Vertex_2d X1[3]; //point x1 in all projections
    // struct Vertex_2d X2[3]; //point x2 in all projections
    // struct Vertex_2d X3[3]; //point x3 in all projections
//each point correspondence is a list of 3 vertexes, one in each projection
};

struct Translation_vector {
    float x;
    float y;
    float z;
};

struct Unit_vector {
    float x;
    float y;
    float z;
};

struct Slicing_plane {
    int Kept_side;

    float x;
    float y;
    float z;
    float RHS;
};