#ifndef BUILD_BREP_H
#define BUILD_BREP_H
#include "structs.h"
#ifdef __cplusplus
extern "C" {
#endif
//update this
Vertex_2d*** ortho_vertexes(Orthograpic_set proj,brepObj *object);//takes empty brep object and filles vertex info

float edgeExists(Vertex_2d v1,Vertex_2d v2);

void ortho_edges (brepObj *object,Orthograpic_set proj,Vertex_2d*** reference);

int areEdgesCoplanar(Edge_3d line1, Edge_3d line2, Edge_3d line3);

Loop *potential_loops(brepObj *object,Orthograpic_set proj);

bool vertexEqual3d (Vertex_3d v1,Vertex_3d v2);

bool vertexEqual (Vertex_2d v1,Vertex_2d v2);

void face_Maker(brepObj *object,Orthograpic_set proj, Loop *loops);

int areEdgesCollinear(const Edge_2d *edge1, const Edge_2d *edge2);

Vertex_3d* projectVertexOntoPlane(Vertex_3d* vertex, float a, float b, float c, float d);

#ifdef __cplusplus
}
#endif

#endif // MY_FUNCTIONS_H
