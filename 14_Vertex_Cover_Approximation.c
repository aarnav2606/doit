#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 20

int graph[V][V];
int edgeCopy[V][V];
int vertexCover[V];

void generateRandomGraph()
{
    srand(time(NULL));

    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            graph[i][j] = 0;
        }
    }

    for (int i = 0; i < V; i++)
    {
        for (int j = i + 1; j < V; j++)
        {
            if (rand() % 100 < 40)
            {
                graph[i][j] = 1;
                graph[j][i] = 1;
            }
        }
    }
}

void copyGraph()
{
    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            edgeCopy[i][j] = graph[i][j];
        }
    }
}

void displayGraph()
{
    printf("\nAdjacency Matrix:\n\n");

    printf("   ");

    for (int i = 0; i < V; i++)
    {
        printf("%2d ", i);
    }

    printf("\n");

    for (int i = 0; i < V; i++)
    {
        printf("%2d ", i);

        for (int j = 0; j < V; j++)
        {
            printf("%2d ", graph[i][j]);
        }

        printf("\n");
    }
}

void approximateVertexCover()
{
    int u, v;

    for (int i = 0; i < V; i++)
    {
        vertexCover[i] = 0;
    }

    while (1)
    {
        u = -1;
        v = -1;

        for (int i = 0; i < V; i++)
        {
            for (int j = i + 1; j < V; j++)
            {
                if (edgeCopy[i][j] == 1)
                {
                    u = i;
                    v = j;
                    break;
                }
            }

            if (u != -1)
            {
                break;
            }
        }

        if (u == -1)
        {
            break;
        }

        vertexCover[u] = 1;
        vertexCover[v] = 1;

        for (int k = 0; k < V; k++)
        {
            edgeCopy[u][k] = 0;
            edgeCopy[k][u] = 0;

            edgeCopy[v][k] = 0;
            edgeCopy[k][v] = 0;
        }
    }

    printf("\nApproximate Vertex Cover:\n");

    for (int i = 0; i < V; i++)
    {
        if (vertexCover[i])
        {
            printf("%d ", i);
        }
    }

    printf("\n");
}

int main()
{
    clock_t start, end;
    double timeTaken;

    generateRandomGraph();

    copyGraph();

    displayGraph();

    start = clock();

    approximateVertexCover();

    end = clock();

    timeTaken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nRunning Time = %f seconds\n", timeTaken);

    return 0;
}
