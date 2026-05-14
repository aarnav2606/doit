#include <stdio.h>
#include <math.h>
#include <time.h>

#define MAX 100

float distance(int x1, int y1, int x2, int y2)
{
    return sqrt((x2 - x1) * (x2 - x1) +
                (y2 - y1) * (y2 - y1));
}

float minimum(float a, float b)
{
    if (a < b)
        return a;
    else
        return b;
}

float bruteForce(int x[], int y[], int n)
{
    float min = 99999;

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            float d = distance(x[i], y[i], x[j], y[j]);

            if (d < min)
            {
                min = d;
            }
        }
    }

    return min;
}

float closestPair(int x[], int y[], int n)
{
    if (n <= 3)
    {
        return bruteForce(x, y, n);
    }

    int mid = n / 2;

    float dl = closestPair(x, y, mid);

    float dr = closestPair(x + mid, y + mid, n - mid);

    return minimum(dl, dr);
}

int main()
{
    int n;

    int x[MAX], y[MAX];

    clock_t start, end;
    double timeTaken;

    printf("Enter number of points: ");
    scanf("%d", &n);

    printf("Enter x and y coordinates:\n");

    for (int i = 0; i < n; i++)
    {
        scanf("%d %d", &x[i], &y[i]);
    }

    start = clock();

    float ans = closestPair(x, y, n);

    end = clock();

    timeTaken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nClosest Distance = %.2f\n", ans);

    printf("Running Time = %f seconds\n", timeTaken);

    return 0;
}