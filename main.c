#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "numberTheory.h"
#include "graphTheory.h"

#define STUDENT_ID "2026-2-60-081"

static void freeMatrix(int **m, int rows)
{
    if (m == NULL)
        return;
    for (int i = 0; i < rows; i++)
        free(m[i]);
    free(m);
}

static void printMatrix(int **m, int N)
{
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf("%d ", m[i][j]);
        printf("\n");
    }
}

static void checkLL(const char *label, long long expected, long long got)
{
    printf("%-30s expected = %-20lld got = %-20lld %s\n",
           label, expected, got, expected == got ? "PASS" : "FAIL");
}

static void checkBool(const char *label, bool expected, bool got)
{
    printf("%-30s expected = %-20s got = %-20s %s\n", label,
           expected ? "true" : "false", got ? "true" : "false",
           expected == got ? "PASS" : "FAIL");
}
static void testNumberTheory(void)
{
    printf("\nNAME: Md. Siyam Miajee\nSTUDENT_ID 2026-2-60-081\n");
    printf("\n=== GCD ===\n");
    checkLL("GCD(48, 18)", 6, GCD(48, 18));
    checkLL("GCD(0, 25)", 25, GCD(0, 25));
    checkLL("GCD(0, 0)", 0, GCD(0, 0));

    checkLL("GCD(10^18, 998*10^15)", 2000000000000000LL,
            GCD(1000000000000000000LL, 998000000000000000LL));
    checkLL("GCD(999999999999999989,977)", 1,
            GCD(999999999999999989LL, 999999999999999977LL));

    printf("\nNAME: Md. Siyam Miajee\nSTUDENT_ID 2026-2-60-081\n");
    printf("\n=== isPrime ===\n");
    checkBool("isPrime(0)", false, isPrime(0));
    checkBool("isPrime(1)", false, isPrime(1));
    checkBool("isPrime(97)", true, isPrime(97));
    checkBool("isPrime(100)", false, isPrime(100));
    checkBool("isPrime(999999999989)", true, isPrime(999999999989LL));
    checkBool("isPrime(-7)", false, isPrime(-7));

    printf("\nNAME: Md. Siyam Miajee\nSTUDENT_ID 2026-2-60-081\n");
    printf("\n=== nPr ===\n");
    checkLL("nPr(5, 0)", 1, nPr(5, 0));
    checkLL("nPr(5, 2)", 20, nPr(5, 2));
    checkLL("nPr(20, 20)", 2432902008176640000LL, nPr(20, 20));
    checkLL("nPr(3, 5)  r > n", 0, nPr(3, 5));
    checkLL("nPr(-1, 2) invalid", -1, nPr(-1, 2));
    checkLL("nPr(21, 2) n > 20", -1, nPr(21, 2));

    printf("\nNAME: Md. Siyam Miajee\nSTUDENT_ID 2026-2-60-081\n");
    printf("\n=== nCr ===\n");
    checkLL("nCr(10, 0)", 1, nCr(10, 0));
    checkLL("nCr(10, 10)", 1, nCr(10, 10));
    checkLL("nCr(10, 3)", 120, nCr(10, 3));
    checkLL("nCr(60, 30)", 118264581564861424LL, nCr(60, 30));
    checkLL("nCr(3, 5)  r > n", 0, nCr(3, 5));
    checkLL("nCr(61, 2) n > 60", -1, nCr(61, 2));
    checkLL("nCr(5, -1) invalid", -1, nCr(5, -1));
}
static void testGraphTheory(void)
{
    printf("\nNAME: Md. Siyam Miajee\nSTUDENT_ID 2026-2-60-081\n");
    printf("\n=== Test 1: createGraph(N=5, E=4) ===\n");
    int **edges = createGraph(5, 4);
    if (edges == NULL) {
        printf("createGraph returned NULL\n");
    } else {
        for (int i = 0; i < 4; i++)
            printf("Edge %d: (%d, %d)\n", i, edges[i][0], edges[i][1]);
        freeMatrix(edges, 4);
    }

    for (int run = 1; run <= 2; run++) {
        printf("\nSTUDENT_ID 2026-2-60-081\n");
        printf("\n=== Test 2 (run %d): undirected N=5, E=6 ===\n", run);
        int **g = createAdjacencyMatrix(5, 6, 0);
        if (g == NULL) {
            printf("returned NULL\n");
            continue;
        }
        printMatrix(g, 5);
        printDegree(5, g, 0);
        int sum = 0;
        for (int i = 0; i < 5; i++)
            for (int j = 0; j < 5; j++)
                sum += g[i][j];
        printf("Check: sum of degrees = %d, 2E = %d -> %s\n", sum, 2 * 6,
               sum == 12 ? "OK" : "WRONG");
        freeMatrix(g, 5);
    }

    for (int run = 1; run <= 2; run++) {
        printf("\nSTUDENT_ID 2026-2-60-081\n");
        printf("\n=== Test 3 (run %d): directed N=5, E=6 ===\n", run);
        int **g = createAdjacencyMatrix(5, 6, 1);
        if (g == NULL) {
            printf("returned NULL\n");
            continue;
        }
        printMatrix(g, 5);
        printDegree(5, g, 1);
        int sumIn = 0, sumOut = 0;
        for (int i = 0; i < 5; i++)
            for (int j = 0; j < 5; j++) {
                sumOut += g[i][j];
                sumIn += g[j][i];
            }
        printf("Check: sum in = %d, sum out = %d, E = 6 -> %s\n", sumIn, sumOut,
               (sumIn == 6 && sumOut == 6) ? "OK" : "WRONG");
        freeMatrix(g, 5);
    }

    printf("\nSTUDENT_ID 2026-2-60-081\n");
    printf("\n=== Test 4: invalid call, undirected N=5, E=11 (max is 10) ===\n");
    int **bad = createAdjacencyMatrix(5, 11, 0);
    printf("createAdjacencyMatrix returned %s\n", bad == NULL ? "NULL (handled)" : "a matrix (WRONG)");
    printDegree(5, bad, 0);
    freeMatrix(bad, 5);
    int **bad2 = createGraph(5, 11);
    printf("createGraph(5, 11) returned %s\n", bad2 == NULL ? "NULL (handled)" : "an array (WRONG)");
}
int main(void)
{
    printf("Student ID: %s\n", STUDENT_ID);
    srand((unsigned) time(NULL));

    testNumberTheory();
    testGraphTheory();
    return 0;
}
