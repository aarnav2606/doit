#include <stdio.h>
#include <limits.h>
#include <time.h>

#define MAX 100
#define INF 99999

int edge_u[MAX], edge_v[MAX], edge_w[MAX];

void bellmanFord(int V, int E, int src)
{
    int dist[MAX];

    for (int i = 0; i < V; i++)
    {
        dist[i] = INF;
    }

    dist[src] = 0;

    for (int i = 1; i <= V - 1; i++)
    {
        for (int j = 0; j < E; j++)
        {
            int u = edge_u[j];
            int v = edge_v[j];
            int w = edge_w[j];

            if (dist[u] != INF && dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
            }
        }
    }

    for (int j = 0; j < E; j++)
    {
        int u = edge_u[j];
        int v = edge_v[j];
        int w = edge_w[j];

        if (dist[u] != INF && dist[u] + w < dist[v])
        {
            printf("\nNegative weight cycle detected!\n");
            return;
        }
    }

    printf("\nShortest distances from source vertex %d:\n", src);

    for (int i = 0; i < V; i++)
    {
        printf("Vertex %d -> Distance = %d\n", i, dist[i]);
    }
}

int main()
{
    int V, E, src;

    clock_t start, end;
    double timeTaken;

    printf("Enter number of vertices and edges: ");
    scanf("%d %d", &V, &E);

    printf("Enter edges (u v w):\n");

    for (int i = 0; i < E; i++)
    {
        scanf("%d %d %d", &edge_u[i], &edge_v[i], &edge_w[i]);
    }

    printf("Enter source vertex: ");
    scanf("%d", &src);

    start = clock();

    bellmanFord(V, E, src);

    end = clock();

    timeTaken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nRunning Time = %f seconds\n", timeTaken);

    return 0;
}
