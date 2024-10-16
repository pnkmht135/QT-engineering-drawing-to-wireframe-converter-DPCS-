#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs.h"
#include "../cJSON/cJSON.h" // Include cJSON header

#ifdef __cplusplus
extern "C" {
#endif

// Function to serialize a Vertex_2d
cJSON *serialize_vertex_2d(Vertex_2d *vertex) {
    if (!vertex) {
        printf("Vertex_2d is NULL\n");
        return NULL; // Early return if vertex is NULL
    }
    cJSON *json_vertex = cJSON_CreateObject();
    if (!json_vertex) {return NULL;}

    cJSON_AddItemToObject(json_vertex, "coords", cJSON_CreateFloatArray(vertex->coords, 2));
    cJSON_AddNumberToObject(json_vertex, "edgesNum", vertex->edgesNum);

    // maybe serialize edgeList?
    return json_vertex;
}

// Function to serialize an Edge_2d
cJSON *serialize_edge_2d(Edge_2d *edge) {
    if (!edge) {
        printf("Edge_2d is NULL\n");
        return NULL; // Early return if edge is NULL
    }
    cJSON *json_edge = cJSON_CreateObject();
    if (!json_edge) return NULL;

    cJSON *json_vertex = serialize_vertex_2d(&edge->vertices[0]);
    cJSON_AddItemToObject(json_edge, "v1", json_vertex);
    cJSON *json_vertex1 = serialize_vertex_2d(&edge->vertices[1]);
    cJSON_AddItemToObject(json_edge, "v2", json_vertex1);

    cJSON_AddNumberToObject(json_edge, "dotted", edge->dotted);
    return json_edge;
}

// Function to serialize a Graph
cJSON *serialize_graph(Graph *graph) {
    cJSON *json_graph = cJSON_CreateObject();
    if (!json_graph) {
        printf("Graph is NULL\n");
        return NULL;
    }

    cJSON_AddNumberToObject(json_graph, "vertexNum", graph->vertexNum);

    cJSON *json_vertex_list = cJSON_CreateArray();
    for (int i = 0; i < graph->vertexNum; i++) {
        cJSON *json_vertex = serialize_vertex_2d(&graph->vertexList[i]);
        cJSON_AddItemToArray(json_vertex_list, json_vertex);
    }
    cJSON_AddItemToObject(json_graph, "vertexList", json_vertex_list);

    cJSON_AddNumberToObject(json_graph, "edgeNum", graph->edgeNum);

    cJSON *json_edge_list = cJSON_CreateArray();
    for (int i = 0; i < graph->edgeNum; i++) {
        cJSON *json_edge = serialize_edge_2d(&graph->edgeList[i]);
        cJSON_AddItemToArray(json_edge_list, json_edge);
    }
    cJSON_AddItemToObject(json_graph, "edgeList", json_edge_list);

    return json_graph;
}

// Function to serialize an Orthographic_set
cJSON *serialize_orthographic_set(Orthograpic_set *ortho_set) {
    if (!ortho_set) {
        printf("Orthographic_set is NULL\n");
        return NULL;
    }
    cJSON *json_ortho = cJSON_CreateObject();
    if (!json_ortho) {
        printf("Failed to serialize Orthographic_set\n");
        return NULL;
    }

    cJSON *json_projections = cJSON_CreateArray();
    for (int i = 0; i < 3; i++) {
        cJSON *json_graph = serialize_graph(&ortho_set->projections[i]);
        cJSON_AddItemToArray(json_projections, json_graph);
    }
    cJSON_AddItemToObject(json_ortho, "projections", json_projections);

    return json_ortho;
}

// Function to save Orthographic_set as JSON
void save_orthographic_set_as_json(const char *filename, Orthograpic_set *ortho_set) {
    if (!ortho_set) {
        printf("Orthographic_set is NULL\n");
        return;
    }
    cJSON *json_ortho = serialize_orthographic_set(ortho_set);
    if (!json_ortho) {
        printf("Failed to serialize Orthographic_set\n");
        return;
    }

    char *json_string = cJSON_Print(json_ortho);
    if (!json_string) {
        printf("Failed to print JSON\n");
        cJSON_Delete(json_ortho);
        return;
    }

    FILE *file = fopen(filename, "w");
    if (file) {
        fprintf(file, "%s", json_string);
        fclose(file);
    } else {
        printf("Failed to open file for writing\n");
    }

    cJSON_Delete(json_ortho);
    free(json_string);
}

#ifdef __cplusplus
}
#endif

