
struct Vertex_3d {
    float x;
    float y;
    float z;

    int edgesNum; //how many edges is the vertex associated with
    struct Edge_3d* edgeList; //list of associated edges
    
    struct brepObj* object;
};

struct Edge_3d {
    struct Vertex_3d* V1;
    struct Vertex_3d* V2;
    struct Loop* loops; //Every edge will be associaged with 2 loops/faces
    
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
    float x;
    float y;

    int edgesNum; //how many edges is the vertex associated with
    struct Edge_2d* edgeList; //list of associated edges
    
    struct Graph* graph;
};

struct Edge_2d {
    struct Vertex_2d* V1;
    struct Vertex_2d* V2;
    int dotted; //is the edge/segment dotted or not

    struct Graph* graph;
};

struct Graph {
    int vertexNum;
    struct Vertex_2d* vertexList;

    int edgeNum;
    struct Edge_2d* edgeList;
};

struct Orthograpic_set {
    struct Graph* projections;

    struct Vertex_2d* correspoence0;
    struct Vertex_2d* correspoence1;
    struct Vertex_2d* correspoence2;
    struct Vertex_2d* correspoence3;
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