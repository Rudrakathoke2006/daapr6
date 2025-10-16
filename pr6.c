#include <stdio.h>
#include <stdlib.h>

#define INF 99999

struct Edge {
    int u, v, w;
};

void bellmanFord(int V, int E, struct Edge edges[], int src) {
    int dist[V];
   
    for (int i = 0; i < V; i++)
        dist[i] = INF;
    dist[src] = 0;

    for (int i = 1; i <= V - 1; i++) {
        for (int j = 0; j < E; j++) {
            int u = edges[j].u;
            int v = edges[j].v;
            int w = edges[j].w;
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    for (int j = 0; j < E; j++) {
        int u = edges[j].u;
        int v = edges[j].v;
        int w = edges[j].w;
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            printf("Negative weight cycle detected\n");
            return;
        }
    }

    printf("Vertex Distance from Source\n");
    for (int i = 0; i < V; i++)
        printf("%d \t\t %d\n", i, dist[i]);
}

int main() {
    int V, E;
    printf("Enter number of vertices: ");
    scanf("%d", &V);

    E = V * (V - 1);
    printf("Enter weights for fully connected graph %d edges:\n", E);

    struct Edge edges[E];
    for (int i = 0, idx = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (i != j) {
                printf("Weight from %d to %d: ", i, j);
                scanf("%d", &edges[idx].w);
                edges[idx].u = i;
                edges[idx].v = j;
                idx++;
            }
        }
    }

    int src;
    printf("Enter source vertex zero mile point: ");
    scanf("%d", &src);

    bellmanFord(V, E, edges, src);

    return 0;
}
