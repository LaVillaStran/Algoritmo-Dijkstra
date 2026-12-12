#include "dijkstra.h"
#include <stdio.h>
#include <stdlib.h>

enum { BELEM, BRASILIA, PALMAS, GOIANIA, SAO_PAULO, N };

static const char *const cidades[N] = {
    "Belem", "Brasilia", "Palmas", "Goiania", "Sao Paulo"
};

static void imprimir_rota(int v, const int pai[]) {
    if (pai[v] != -1) {
        imprimir_rota(pai[v], pai);
        printf(" -> ");
    }
    printf("%s", cidades[v]);
}

int main(void) {
    const int trechos[][3] = {
        {BELEM, BRASILIA, 4},
        {BELEM, PALMAS, 1},
        {PALMAS, BRASILIA, 2},
        {BRASILIA, GOIANIA, 1},
        {PALMAS, GOIANIA, 5},
        {GOIANIA, SAO_PAULO, 3}
    };
    const int custos_esperados[N] = {0, 3, 1, 4, 7};
    const int pais_esperados[N] = {-1, PALMAS, BELEM, BRASILIA, GOIANIA};
    long long dist[N];
    int pai[N];

    Grafo *g = criar_grafo(N);
    if (!g) return EXIT_FAILURE;

    for (size_t i = 0; i < sizeof trechos / sizeof trechos[0]; i++) {
        if (!inserir_aresta(g, trechos[i][0], trechos[i][1], trechos[i][2])) {
            liberar_grafo(g);
            return EXIT_FAILURE;
        }
    }

    bool sucesso = dijkstra(g, BELEM, dist, pai);
    liberar_grafo(g);
    if (!sucesso) return EXIT_FAILURE;

    puts("Fretes a partir de Belem (em milhares de reais)");
    for (int v = 0; v < N; v++) {
        if (dist[v] != custos_esperados[v] || pai[v] != pais_esperados[v]) {
            fprintf(stderr, "Resultado inesperado para %s\n", cidades[v]);
            return EXIT_FAILURE;
        }
        printf("%lld | ", dist[v]);
        imprimir_rota(v, pai);
        putchar('\n');
    }
    printf("\nFrete minimo ate Sao Paulo: R$ %lld.000\n", dist[SAO_PAULO]);
    return EXIT_SUCCESS;
}
