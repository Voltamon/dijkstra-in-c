#include "dijkstra.h"
#include "graphs.h"

#define MAX_VERTICES 5

typedef enum { A, B, C, D, E } Vertex;

#define START B

int main(void) {
  graph *g = create_graph(MAX_VERTICES);

  add_edge(g, A, B, 1);
  add_edge(g, A, C, 2);
  add_edge(g, A, E, 4);
  add_edge(g, B, C, 4);
  add_edge(g, B, D, 1);
  add_edge(g, C, D, 5);
  add_edge(g, C, E, 1);

  print_graph(g);
  printf("\n");

  dijkstra_table table = dijkstra(g, START);

  print_graph(shortest_path_graph(table, g));
  printf("\n");

  for (int i = 0; i < g->num_vertices; i++) {
    if (i == START)
      continue;

    char path[MAX_VERTICES];
    int current = i;
    int index = 0;

    while (current != START) {
      path[index++] = current;
      current = table[current]->from_node;
    }

    printf("%d | %d to %d: %d ", table[i]->min_distance, START, i, START);
    for (int j = index - 1; j >= 0; j--)
      printf("-> %d ", path[j]);
    printf("\n");
  }

  destroy_graph(g);
  return 0;
}
