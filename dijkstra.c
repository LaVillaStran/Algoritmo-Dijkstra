#include "dijkstra.h"
#include <stdlib.h>

typedef struct Aresta {
    int destino, peso;
    struct Aresta *prox;
} Aresta;

struct Grafo {
    int n;
    Aresta **adj;
};

Grafo *criar_grafo(int vertices) {
    if (vertices <= 0) return NULL;

    Grafo *g = malloc(sizeof *g);
    if (!g) return NULL;

    g->n = vertices;
    g->adj = calloc(vertices, sizeof *g->adj);
    if (!g->adj) {
        free(g);
        return NULL;
    }
    return g;
}

bool inserir_aresta(Grafo *g, int u, int v, int peso) {
    if (!g || u < 0 || v < 0 || u >= g->n || v >= g->n || peso < 0)
        return false;

    Aresta *ida = malloc(sizeof *ida);
    Aresta *volta = malloc(sizeof *volta);
    if (!ida || !volta) {
        free(ida);
        free(volta);
        return false;
    }

    *ida = (Aresta){v, peso, g->adj[u]};
    g->adj[u] = ida;
    *volta = (Aresta){u, peso, g->adj[v]};
    g->adj[v] = volta;
    return true;
}

bool dijkstra(const Grafo *g, int origem, long long dist[], int pai[]) {
    if (!g || !dist || !pai || origem < 0 || origem >= g->n) return false;

    bool *visitado = calloc(g->n, sizeof *visitado);
    if (!visitado) return false;

    for (int i = 0; i < g->n; i++) {
        dist[i] = INF;
        pai[i] = -1;
    }
    dist[origem] = 0;

    for (int passo = 0; passo < g->n; passo++) {
        int u = -1;
        for (int i = 0; i < g->n; i++) {
            if (!visitado[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        }

        if (u == -1 || dist[u] == INF) break;
        visitado[u] = true;

        for (Aresta *a = g->adj[u]; a; a = a->prox) {
            int v = a->destino;
            long long custo = dist[u] + a->peso;
            if (!visitado[v] && custo < dist[v]) {
                dist[v] = custo;
                pai[v] = u;
            }
        }
    }

    free(visitado);
    return true;
}

void liberar_grafo(Grafo *g) {
    if (!g) return;
    for (int i = 0; i < g->n; i++) {
        Aresta *a = g->adj[i];
        while (a) {
            Aresta *prox = a->prox;
            free(a);
            a = prox;
        }
    }
    free(g->adj);
    free(g);
}
