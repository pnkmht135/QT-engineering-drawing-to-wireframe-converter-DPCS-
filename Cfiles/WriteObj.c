#include <stdio.h>
#include "structs.h"
#include "Writeobj.h"

void saveBrepObj(const brepObj *brep, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Error opening file");
        return;
    }

    // Write vertices
    for (int i = 0; i < brep->vertexNum; i++) {
        Vertex_3d *vertex = &brep->vertexList[i];
        fprintf(file, "v %f %f %f\n", vertex->coords[0], vertex->coords[1], vertex->coords[2]);
    }

    // Write faces
    for (int i = 0; i < brep->faceNum; i++) {
        Face *face = &brep->faceList[i];
        for (int j = 0; j < face->size; j++) {
            Loop *loop = &face->list[j];
            fprintf(file, "f");
            for (int k = 0; k < loop->size; k++) {
                // Assuming loop->edgeList[k] holds the edge and vertices are indexed
                Edge_3d *edge = &loop->edgeList[k];
                // Write the index of the vertex (1-based index for OBJ format)
                for (int v = 0; v < 2; v++) {
                    fprintf(file, " %d", (edge->vertices[v] - brep->vertexList) + 1);
                }
            }
            fprintf(file, "\n");
        }
    }

    fclose(file);
}

