#include <stdio.h>
#include <stdlib.h>
#include "graphTheory.h"

#define MAX_NODES 100

/*NAME: Md. Siyam Miajee
STUDENT_ID "2026-2-60-081"*/

static int (*pickPairs(int N, int E, int directed))[2]
{
    int total = directed ? N * (N - 1) : N * (N - 1) / 2;
    int (*all)[2] = malloc((size_t)(total > 0 ? total : 1) * sizeof *all);
    if (all == NULL)
        return NULL;

    int k = 0;
    for (int u = 0; u < N; u++) {
        for (int v = directed ? 0 : u + 1; v < N; v++) {
            if (u == v)
                continue;
            all[k][0] = u;
            all[k][1] = v;
            k++;
        }
    }

    for (int i = 0; i < E; i++) {
        int j = i + rand() % (total - i);
        int t0 = all[i][0], t1 = all[i][1];
        all[i][0] = all[j][0];
        all[i][1] = all[j][1];
        all[j][0] = t0;
        all[j][1] = t1;
    }
    return all;
}
/*NAME: Md. Siyam Miajee
STUDENT_ID "2026-2-60-081"*/

int **createGraph(int N, int E)
{
    if (N < 1 || N > MAX_NODES || E < 0 || E > N * (N - 1) / 2)
        return NULL;

    int (*pairs)[2] = pickPairs(N, E, 0);
    if (pairs == NULL)
        return NULL;

    int **edges = malloc((size_t)(E > 0 ? E : 1) * sizeof *edges);
    if (edges == NULL) {
        free(pairs);
        return NULL;
    }

    for (int i = 0; i < E; i++) {
        edges[i] = malloc(2 * sizeof **edges);
        if (edges[i] == NULL) {
            for (int j = 0; j < i; j++)
                free(edges[j]);
            free(edges);
            free(pairs);
            return NULL;
        }

        if (rand() % 2) {
            edges[i][0] = pairs[i][0];
            edges[i][1] = pairs[i][1];
        } else {
            edges[i][0] = pairs[i][1];
            edges[i][1] = pairs[i][0];
        }
    }
    free(pairs);
    return edges;
}
/*NAME: Md. Siyam Miajee
STUDENT_ID "2026-2-60-081"*/

int **createAdjacencyMatrix(int N, int E, int Directed)
{
    if (N < 1 || N > MAX_NODES || (Directed != 0 && Directed != 1))
        return NULL;
    int maxE = Directed ? N * (N - 1) : N * (N - 1) / 2;
    if (E < 0 || E > maxE)
        return NULL;

    int (*pairs)[2] = pickPairs(N, E, Directed);
    if (pairs == NULL)
        return NULL;

    int **m = malloc((size_t)N * sizeof *m);
    if (m == NULL) {
        free(pairs);
        return NULL;
    }
    for (int i = 0; i < N; i++) {
        m[i] = calloc((size_t)N, sizeof **m);
        if (m[i] == NULL) {
            for (int j = 0; j < i; j++)
                free(m[j]);
            free(m);
            free(pairs);
            return NULL;
        }
    }

    for (int i = 0; i < E; i++) {
        int u = pairs[i][0], v = pairs[i][1];
        m[u][v] = 1;
        if (!Directed)
            m[v][u] = 1;
    }
    free(pairs);
    return m;
}
/*NAME: Md. Siyam Miajee
STUDENT_ID "2026-2-60-081"*/

void printDegree(int N, int **adjMatrix, int Directed)
{
    if (N < 1 || N > MAX_NODES) {
        printf("Error: N must be between 1 and %d.\n", MAX_NODES);
        return;
    }
    if (Directed != 0 && Directed != 1) {
        printf("Error: Directed must be 0 or 1.\n");
        return;
    }
    if (adjMatrix == NULL) {
        printf("Error: adjacency matrix is NULL.\n");
        return;
    }
    for (int i = 0; i < N; i++) {
        if (adjMatrix[i] == NULL) {
            printf("Error: adjacency matrix row %d is NULL.\n", i);
            return;
        }
    }

    for (int u = 0; u < N; u++) {
        int out = 0, in = 0;
        for (int v = 0; v < N; v++) {
            out += adjMatrix[u][v];
            in += adjMatrix[v][u];
        }
        if (Directed)
            printf("Node %d: in-degree = %d, out-degree = %d\n", u, in, out);
        else
            printf("Node %d: degree = %d\n", u, out);
    }
}
