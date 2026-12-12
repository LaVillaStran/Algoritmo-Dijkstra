#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <limits.h>
#include <stdbool.h>

#define INF LLONG_MAX

typedef struct Grafo Grafo;

Grafo *criar_grafo(int vertices);
bool inserir_aresta(Grafo *g, int u, int v, int peso);
bool dijkstra(const Grafo *g, int origem, long long dist[], int pai[]);
void liberar_grafo(Grafo *g);

#endif
