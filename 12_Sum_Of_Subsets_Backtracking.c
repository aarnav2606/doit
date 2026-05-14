#include <stdio.h>
#include <time.h>

#define MAX 100

int set[MAX];
int subset[MAX];
int n, target;

void sumOfSubsets(int index, int currentSum, int subsetSize)
{
    if (currentSum == target)
    {
        printf("{ ");

        for (int i = 0; i < subsetSize; i++)
        {
            printf("%d ", subset[i]);
        }

        printf("}\n");

        return;
    }

    if (index == n || currentSum > target)
    {
        return;
    }

    subset[subsetSize] = set[index];

    sumOfSubsets(index + 1,
                 currentSum + set[index],
                 subsetSize + 1);

    sumOfSubsets(index + 1,
                 currentSum,
                 subsetSize);
}

int main()
{
    clock_t start, end;
    double timeTaken;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &set[i]);
    }

    printf("Enter target sum: ");
    scanf("%d", &target);

    start = clock();

    printf("\nSubsets with sum %d are:\n", target);

    sumOfSubsets(0, 0, 0);

    end = clock();

    timeTaken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nRunning Time = %f seconds\n", timeTaken);

    return 0;
}
