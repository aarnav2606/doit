#include <stdio.h>
#include <limits.h>
#include <time.h>

#define MAX 100

int max(int a, int b)
{
    if (a > b)
        return a;
    else
        return b;
}

int maxOfThree(int a, int b, int c)
{
    return max(max(a, b), c);
}

int crossingSum(int arr[], int low, int mid, int high)
{
    int sum = 0;
    int leftSum = INT_MIN;

    for (int i = mid; i >= low; i--)
    {
        sum = sum + arr[i];

        if (sum > leftSum)
        {
            leftSum = sum;
        }
    }

    sum = 0;
    int rightSum = INT_MIN;

    for (int i = mid + 1; i <= high; i++)
    {
        sum = sum + arr[i];

        if (sum > rightSum)
        {
            rightSum = sum;
        }
    }

    return leftSum + rightSum;
}

int maximumSubarray(int arr[], int low, int high)
{
    if (low == high)
    {
        return arr[low];
    }

    int mid = (low + high) / 2;

    int leftSum = maximumSubarray(arr, low, mid);
    int rightSum = maximumSubarray(arr, mid + 1, high);
    int crossSum = crossingSum(arr, low, mid, high);

    return maxOfThree(leftSum, rightSum, crossSum);
}

int main()
{
    int n;
    int arr[MAX];

    clock_t start, end;
    double timeTaken;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    start = clock();

    int maxSum = maximumSubarray(arr, 0, n - 1);

    end = clock();

    timeTaken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nMaximum Subarray Sum = %d\n", maxSum);
    printf("Running Time = %f seconds\n", timeTaken);

    return 0;
}
