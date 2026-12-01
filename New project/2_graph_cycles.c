/* Find all cycles in an undirected graph (adjacency matrix) */
#include <stdio.h>
#define MAX 20

int adj[MAX][MAX], n;
int path[MAX], visited[MAX];
int cycleCount = 0;

/* Each cycle is printed once: start is the smallest vertex in the cycle,
   and path[1] < last vertex removes the reverse-direction duplicate. */
void dfs(int start, int cur, int len) {
    for (int v = 0; v < n; v++) {
        if (!adj[cur][v]) continue;
        if (v == start && len >= 3 && path[1] < path[len - 1]) {
            cycleCount++;
            printf("Cycle %d: ", cycleCount);
            for (int i = 0; i < len; i++) printf("%d -> ", path[i]);
            printf("%d\n", start);
        } else if (v > start && !visited[v]) {
            visited[v] = 1;
            path[len] = v;
            dfs(start, v, len + 1);
            visited[v] = 0;
        }
    }
}

int main(void) {
    printf("Number of vertices: ");
    scanf("%d", &n);
    printf("Enter adjacency matrix (%dx%d), nonzero = edge:\n", n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) scanf("%d", &adj[i][j]);

    for (int s = 0; s < n; s++) {
        visited[s] = 1;
        path[0] = s;
        dfs(s, s, 1);
        visited[s] = 0;
    }
    if (cycleCount == 0) printf("No cycle found (graph is acyclic).\n");
    else printf("Total cycles: %d\n", cycleCount);
    return 0;
}
