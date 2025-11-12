#include "dijkstra.h"

dijkstra_table initialize_dijkstra_table(graph *g) {
  dijkstra_table table = malloc(sizeof(map *) * g->num_vertices);
  assert(table);

  for (int i = 0; i < g->num_vertices; i++) {
    table[i] = malloc(sizeof(map));
    assert(table[i]);

    table[i]->from_node = -1;
    table[i]->min_distance = INF;
  }

  return table;
}

dijkstra_table dijkstra(graph *g, node start_vertex) {
  dijkstra_table table = initialize_dijkstra_table(g);

  int *visited = calloc(g->num_vertices, sizeof(int));
  assert(visited);

  table[start_vertex]->from_node = start_vertex;
  table[start_vertex]->min_distance = 0;

  for (int i = 0; i < g->num_vertices; i++) {
    unsigned int min_distance = INF;
    node current_vertex = -1;

    for (int j = 0; j < g->num_vertices; j++) {
      if (!visited[j] && table[j]->min_distance < min_distance) {
        min_distance = table[j]->min_distance;
        current_vertex = j;
      }
    }

    if (current_vertex == -1)
      break;
    visited[current_vertex] = 1;

    for (int k = 0; k < g->num_vertices; k++) {
      if (has_edge(g, current_vertex, k) && !visited[k]) {
        unsigned int new_distance = table[current_vertex]->min_distance +
                                    has_edge(g, current_vertex, k);

        if (new_distance < table[k]->min_distance) {
          table[k]->min_distance = new_distance;
          table[k]->from_node = current_vertex;
        }
      }
    }
  }

  return table;
}

graph *shortest_path_graph(dijkstra_table table, graph *g) {
  graph *spg = create_graph(g->num_vertices);

  for (int i = 0; i < g->num_vertices; i++) {
    node from_node = table[i]->from_node;

    if (from_node != -1 && from_node != i)
      add_edge(spg, i, from_node, has_edge(g, i, from_node));
  }

  return spg;
}

void print_dijkstra_table(dijkstra_table table, graph *g) {
  printf("Vertex\tFrom Node\tMin Distance\n");
  for (int i = 0; i < g->num_vertices; i++)
    printf("%d\t%d\t\t%d\n", i, table[i]->from_node, table[i]->min_distance);
}
