#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 4

int goal[SIZE][SIZE] =
{
    {1, 2, 3, 4},
    {5, 6, 7, 8},
    {9, 10, 11, 12},
    {13, 14, 15, 0}
};

int calculateCost(int puzzle[SIZE][SIZE])
{
    int cost = 0;

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (puzzle[i][j] != 0 &&
                puzzle[i][j] != goal[i][j])
            {
                cost++;
            }
        }
    }

    return cost;
}

void display(int puzzle[SIZE][SIZE])
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            printf("%2d ", puzzle[i][j]);
        }

        printf("\n");
    }
}

int main()
{
    int puzzle[SIZE][SIZE];

    clock_t start, end;
    double timeTaken;

    printf("Enter 15 Puzzle Matrix:\n");

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            scanf("%d", &puzzle[i][j]);
        }
    }

    start = clock();

    int cost = calculateCost(puzzle);

    end = clock();

    printf("\nInitial Puzzle State:\n");

    display(puzzle);

    printf("\nGoal State:\n");

    display(goal);

    printf("\nLeast Cost (Misplaced Tiles) = %d\n", cost);

    timeTaken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Running Time = %f seconds\n", timeTaken);

    return 0;
}

