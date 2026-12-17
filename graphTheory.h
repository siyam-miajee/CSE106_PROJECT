#ifndef GRAPHTHEORY_H
#define GRAPHTHEORY_H

/*
 * NOTE: call srand() ONCE in your own program (for example
 * srand((unsigned) time(NULL)); at the start of main) before using the
 * create functions. The library never seeds the generator itself.
 */

/*
 * createGraph
 * Purpose : Builds a random simple graph as an edge list.
 *           Nodes are 0 .. N-1. No self-loops, no repeated edges
 *           ((u,v) and (v,u) count as the same edge).
 * Params  : N - number of nodes, 1 <= N <= 100.
 *           E - number of edges, 0 <= E <= N(N-1)/2.
 * Returns : an E x 2 int array (E row pointers, 2 ints each);
 *           row i holds the two end nodes of edge i.
 *           Returns NULL if N or E is outside its limits.
 *           When E = 0 a valid (non-NULL) array with no rows is returned.
 *           Free with: for i in 0..E-1 free(edges[i]); then free(edges);
 */
int **createGraph(int N, int E);

/*
 * createAdjacencyMatrix
 * Purpose : Builds a random simple graph as an N x N adjacency matrix.
 *           Entry [u][v] is 1 if there is an edge from u to v, else 0.
 *           No self-loops, no repeated edges. An undirected matrix is
 *           symmetric.
 * Params  : N        - number of nodes, 1 <= N <= 100.
 *           E        - number of edges, 0 <= E <= N(N-1)/2 if undirected,
 *                      0 <= E <= N(N-1) if directed.
 *           Directed - 1 for directed, 0 for undirected (nothing else).
 * Returns : an N x N int matrix, or NULL if any input is outside its limits.
 *           Free with: for i in 0..N-1 free(m[i]); then free(m);
 */
int **createAdjacencyMatrix(int N, int E, int Directed);

/*
 * printDegree
 * Purpose : Prints the degree of every node, one line per node, in node order.
 *           Undirected: "Node 0: degree = 2"
 *           Directed  : "Node 0: in-degree = 1, out-degree = 2"
 * Params  : N         - number of nodes, 1 <= N <= 100.
 *           adjMatrix - an N x N adjacency matrix (from createAdjacencyMatrix).
 *           Directed  - 0 or 1.
 * Returns : nothing. Prints an error message if N or Directed is invalid
 *           or adjMatrix is NULL. It never crashes.
 */
void printDegree(int N, int **adjMatrix, int Directed);

#endif /* GRAPHTHEORY_H */
