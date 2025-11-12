#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "graphs.h"

#define INF 255;

typedef struct map {
  node from_node;
  uint8_t min_distance;
} map;

typedef map **dijkstra_table;

dijkstra_table initialize_dijkstra_table(graph *g);
dijkstra_table dijkstra(graph *g, node start_vertex);
graph *shortest_path_graph(dijkstra_table table, graph *g);
void print_dijkstra_table(dijkstra_table table, graph *g);
#endif
