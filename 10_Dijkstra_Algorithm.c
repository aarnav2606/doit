#include <stdio.h>
#include <limits.h>
#include <time.h>

#define MAX 100
#define INF 99999

int minDistance(int dist[], int visited[], int V)
{
    int min = INF;
    int minIndex = -1;

    for (int i = 0; i < V; i++)
    {
        if (!visited[i] && dist[i] < min)
        {
            min = dist[i];
            minIndex = i;
        }
    }

    return minIndex;
}

void dijkstra(int graph[MAX][MAX], int V, int src)
{
    int dist[MAX];
    int visited[MAX];

    for (int i = 0; i < V; i++)
    {
        dist[i] = INF;
        visited[i] = 0;
    }

    dist[src] = 0;

    for (int count = 0; count < V - 1; count++)
    {
        int u = minDistance(dist, visited, V);

        visited[u] = 1;

        for (int v = 0; v < V; v++)
        {
            if (!visited[v] &&
                graph[u][v] &&
                dist[u] != INF &&
                dist[u] + graph[u][v] < dist[v])
            {
                dist[v] = dist[u] + graph[u][v];
            }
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
    int V;
    int graph[MAX][MAX];
    int src;

    clock_t start, end;
    double timeTaken;

    printf("Enter number of vertices: ");
    scanf("%d", &V);

    printf("Enter adjacency matrix:\n");

    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            scanf("%d", &graph[i][j]);
        }
    }

    printf("Enter source vertex: ");
    scanf("%d", &src);

    start = clock();

    dijkstra(graph, V, src);

    end = clock();

    timeTaken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nRunning Time = %f seconds\n", timeTaken);

    return 0;
}
