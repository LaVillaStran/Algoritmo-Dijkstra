## Henrique Jales Teixeira | Matricula: 20250019376 | Algoritmo escolhido: Dijkstra.
# Algoritmo-Dijkstra

Terceira avaliação de  Estrutura de Dados I (2026.2). Implementação do algoritmo de Dijkstra em C, com o grafo organizado como um TAD (tipo abstrato de dados) e um exemplo de fretes entre cidades brasileiras.

## O que o programa faz

Dado um grafo com pesos **não negativos** e uma cidade de origem, o programa calcula o menor custo da origem até todas as outras cidades e reconstrói a rota de cada uma.

O `main.c` usa um exemplo pequeno: preços fictícios de frete (em milhares de reais) a partir de Belém.

```
Belém ──4── Brasília ──1── Goiânia ──3── São Paulo
  │            │              │
  1            2              5
  │            │              │
  └─ Palmas ───┘──────────────┘
```

| Trecho                | Preço (R$ mil) |
|-----------------------|----------------|
| Belém – Brasília      | 4              |
| Belém – Palmas        | 1              |
| Palmas – Brasília     | 2              |
| Brasília – Goiânia    | 1              |
| Palmas – Goiânia      | 5              |
| Goiânia – São Paulo   | 3              |

## Estrutura do projeto

| Arquivo      | Conteúdo |
|--------------|----------|
| `dijkstra.h` | Interface pública do TAD: `Grafo` (tipo opaco), `criar_grafo`, `inserir_aresta`, `dijkstra`, `liberar_grafo` e a constante `INF`. |
| `dijkstra.c` | Implementação: structs `Aresta` e `Grafo`, lista de adjacência e o algoritmo. |
| `main.c`     | Programa de demonstração: monta o grafo do exemplo, executa o algoritmo, confere o resultado e imprime as rotas. |

## Estruturas de dados

- **Lista de adjacência**: `Grafo` guarda o número de vértices `n` e um vetor `adj`, em que `adj[u]` aponta para uma lista encadeada de `Aresta` (`destino`, `peso`, `prox`) com os vizinhos de `u`.
- **`dist[]`**: menor custo conhecido da origem até cada vértice (`INF` = ainda inalcançado).
- **`pai[]`**: predecessor de cada vértice no melhor caminho (`-1` = sem predecessor). Serve para reconstruir a rota.
- **`visitado[]`** (interno à função): indica se o custo do vértice já é definitivo.

O tipo `Grafo` é opaco: o `.h` só declara `typedef struct Grafo Grafo;`, então quem usa o TAD não acessa os campos diretamente.

## Como o algoritmo funciona

A função `dijkstra` repete, até acabarem os vértices alcançáveis:

1. **Seleção** (`dijkstra.c`, linhas 60 a 65): escolhe o vértice `u` ainda não visitado com a menor `dist`. Se não houver ou se a menor `dist` for `INF`, para.
2. **Fixação**: marca `u` como visitado; o custo dele passa a ser definitivo.
3. **Relaxamento** (linhas 70 a 77): para cada vizinho `v` de `u`, se `dist[u] + peso < dist[v]`, atualiza `dist[v]` e `pai[v] = u`.

A escolha gulosa é correta porque, com pesos não negativos, nenhum caminho alternativo passando por vértices ainda abertos pode ficar mais barato que o menor custo já encontrado. Por isso `inserir_aresta` rejeita pesos negativos.

## Complexidade

| Parte                                   | Tempo   |
|-----------------------------------------|---------|
| Inicialização de `dist` e `pai`         | O(V)    |
| Seleção do mínimo (V rodadas × V posições) | O(V²) |
| Relaxamento (cada aresta, nos dois sentidos) | O(E) |
| **Total**                               | **O(V² + E)**, ou O(V²) em grafos simples |

Espaço: O(V + E). Uma versão com heap binário reduziria o tempo para O((V + E) log V), mas esta implementação usa busca linear do mínimo para manter o código simples.

## Compilação e execução

Requer um compilador C com suporte a C11 (por exemplo, `gcc`).

```bash
gcc -std=c11 -Wall -Wextra main.c dijkstra.c -o dijkstra
./dijkstra          # no Windows (PowerShell): .\dijkstra.exe
```

## Formato da entrada

O grafo é informado no código, no vetor `trechos` do `main.c`.
Cada linha é `{vértice_a, vértice_b, peso}`; os vértices são numerados
de 0 a N-1 e os pesos são inteiros não negativos. O grafo é não direcionado.

Exemplo (o usado no vídeo):

    const int trechos[][3] = {
        {BELEM, BRASILIA, 4},   /* 0 - 1, peso 4 */
        {BELEM, PALMAS, 1},     /* 0 - 2, peso 1 */
        {PALMAS, BRASILIA, 2},  /* 2 - 1, peso 2 */
        {BRASILIA, GOIANIA, 1}, /* 1 - 3, peso 1 */
        {PALMAS, GOIANIA, 5},   /* 2 - 3, peso 5 */
        {GOIANIA, SAO_PAULO, 3} /* 3 - 4, peso 3 */
    };

A origem é `BELEM` (vértice 0). Para usar outro grafo, altere `trechos`,
o `enum` de cidades, `cidades[]` e os vetores `custos_esperados` e `pais_esperados`.

### Saída esperada

```
Fretes a partir de Belem (em milhares de reais)
0 | Belem
3 | Belem -> Palmas -> Brasilia
1 | Belem -> Palmas
4 | Belem -> Palmas -> Brasilia -> Goiania
7 | Belem -> Palmas -> Brasilia -> Goiania -> Sao Paulo

Frete minimo ate Sao Paulo: R$ 7.000
```

O `main.c` também compara os custos e predecessores obtidos com os valores calculados à mão. Se houver divergência, imprime uma mensagem em `stderr` e termina com código de erro. Em caso de sucesso, o código de saída é `0`.

## Observações

- O grafo é **não direcionado**: `inserir_aresta` cria a aresta nos dois sentidos.
- Os pesos são inteiros não negativos; os custos acumulados usam `long long`.
- Cidades inalcançáveis ficam com `dist = INF` e `pai = -1`.
- Os nomes das cidades no `main.c` não têm acento (exceto no cabeçalho) para evitar problemas de codificação no terminal do Windows.


## Link do vídeo:
[video](https://youtu.be/TJ2BQwGaKYY)
