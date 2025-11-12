#include "graphs.h"

graph *create_graph(uint8_t num_vertices) {
  graph *g = (graph *)malloc(sizeof(*g));
  assert(g);

  g->num_vertices = num_vertices;
  g->adj_matrix = calloc(g->num_vertices, sizeof(node *));

  assert(g->adj_matrix);

  for (int i = 0; i < g->num_vertices; i++) {
    g->adj_matrix[i] = calloc(g->num_vertices, sizeof(node));
    assert(g->adj_matrix[i]);
  }

  return g;
}

int add_edge(graph *g, uint8_t src, uint8_t dst, node dist) {
  if (has_edge(g, src, dst))
    return 0;

  g->adj_matrix[src][dst] = dist;
  g->adj_matrix[dst][src] = dist;

  return 1;
}

int remove_edge(graph *g, uint8_t src, uint8_t dst) {
  if (!has_edge(g, src, dst))
    return 0;

  g->adj_matrix[src][dst] = 0;
  g->adj_matrix[dst][src] = 0;

  return 1;
}

node has_edge(graph *g, uint8_t src, uint8_t dst) {
  assert(g);
  assert(src >= 0 && src < g->num_vertices);
  assert(dst >= 0 && dst < g->num_vertices);

  return g->adj_matrix[src][dst];
}

void destroy_graph(graph *g) {
  if (!g)
    return;

  for (int i = 0; i < g->num_vertices; i++)
    free(g->adj_matrix[i]);
  free(g->adj_matrix);
  free(g);
}

void print_graph(graph *g) {
  assert(g);

  for (int i = 0; i < g->num_vertices; i++) {
    for (int j = 0; j < g->num_vertices; j++)
      printf("%d ", g->adj_matrix[i][j]);

    printf("\n");
  }
}
