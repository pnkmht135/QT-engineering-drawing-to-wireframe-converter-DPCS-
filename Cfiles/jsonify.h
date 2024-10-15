#include "structs.h"
#include "../cJSON/cJSON.h" // Include cJSON header
// the above does not work on vscode, may work in qt
#ifndef _JSONIFY_
#define _JSONIFY_

#ifdef __cplusplus
extern "C" {
#endif

// Function to serialize a Vertex_2d
cJSON *serialize_vertex_2d(Vertex_2d *vertex);

// Function to serialize an Edge_2d
cJSON *serialize_edge_2d(Edge_2d *edge);

// Function to serialize a Graph
cJSON *serialize_graph(Graph *graph);

// Function to serialize an Orthographic_set
cJSON *serialize_orthographic_set(Orthograpic_set *ortho_set);

// Function to save Orthographic_set as JSON
void save_orthographic_set_as_json(const char *filename, Orthograpic_set *ortho_set);

#ifdef __cplusplus
}
#endif

#endif
