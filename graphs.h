#ifndef GRAPHS_H
#define GRAPHS_H

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef int8_t node;

typedef struct graph {
  uint8_t num_vertices;
  node **adj_matrix;
} graph;

graph *create_graph(uint8_t num_vertices);
int add_edge(graph *g, uint8_t src, uint8_t dst, node dist);
int remove_edge(graph *g, uint8_t src, uint8_t dst);
node has_edge(graph *g, uint8_t src, uint8_t dst);
void destroy_graph(graph *g);
void print_graph(graph *g);

#endif
