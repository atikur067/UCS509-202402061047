/* From a weighted adjacency matrix (undirected, 0 = no edge):
   Q3: lowest / highest weight edge
   Q4: vertex with highest / lowest number of connected edges (degree) */
#include <stdio.h>
#define MAX 20

int main(void) {
    int n, g[MAX][MAX];
    printf("Number of vertices: ");
    scanf("%d", &n);
    printf("Enter weighted adjacency matrix (0 = no edge):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) scanf("%d", &g[i][j]);

    /* ---- Q3: min / max weight edge (upper triangle avoids double counting) ---- */
    int minW = 0, maxW = 0, minU = -1, minV = -1, maxU = -1, maxV = -1;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (g[i][j] != 0) {
                if (minU == -1 || g[i][j] < minW) { minW = g[i][j]; minU = i; minV = j; }
                if (maxU == -1 || g[i][j] > maxW) { maxW = g[i][j]; maxU = i; maxV = j; }
            }

    if (minU == -1) printf("\nGraph has no edges.\n");
    else {
        printf("\nLowest  weight edge: (%d - %d) weight = %d\n", minU, minV, minW);
        printf("Highest weight edge: (%d - %d) weight = %d\n", maxU, maxV, maxW);
    }

    /* ---- Q4: degree of each vertex ---- */
    int deg[MAX], maxD = -1, minD = n + 1;
    printf("\nVertex degrees:\n");
    for (int i = 0; i < n; i++) {
        deg[i] = 0;
        for (int j = 0; j < n; j++) if (g[i][j] != 0) deg[i]++;
        printf("  Vertex %d : %d\n", i, deg[i]);
        if (deg[i] > maxD) maxD = deg[i];
        if (deg[i] < minD) minD = deg[i];
    }
    printf("\nHighest degree = %d, vertex(es): ", maxD);
    for (int i = 0; i < n; i++) if (deg[i] == maxD) printf("%d ", i);
    printf("\nLowest  degree = %d, vertex(es): ", minD);
    for (int i = 0; i < n; i++) if (deg[i] == minD) printf("%d ", i);
    printf("\n");
    return 0;
}
