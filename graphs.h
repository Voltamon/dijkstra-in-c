#ifndef GRAPHS_H
#define GRAPHS_H

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

typedef unsigned int node;

typedef struct graph {
  unsigned int num_vertices;
  node **adj_matrix;
} graph;

graph *create_graph(unsigned int num_vertices);
int add_edge(graph *g, unsigned int src, unsigned int dst, node dist);
int remove_edge(graph *g, unsigned int src, unsigned int dst);
node has_edge(graph *g, unsigned int src, unsigned int dst);
void destroy_graph(graph *g);
void print_graph(graph *g);

#endif
