#include <stdio.h>
#include <time.h>

#define MAX 10

void addMatrix(int A[MAX][MAX], int B[MAX][MAX], int C[MAX][MAX], int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
}

void divideConquerMultiply(int A[MAX][MAX], int B[MAX][MAX], int C[MAX][MAX], int n)
{
    if (n == 1)
    {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int half = n / 2;

    int A11[MAX][MAX], A12[MAX][MAX], A21[MAX][MAX], A22[MAX][MAX];
    int B11[MAX][MAX], B12[MAX][MAX], B21[MAX][MAX], B22[MAX][MAX];

    int C11[MAX][MAX], C12[MAX][MAX], C21[MAX][MAX], C22[MAX][MAX];

    int M1[MAX][MAX], M2[MAX][MAX];

    for (int i = 0; i < half; i++)
    {
        for (int j = 0; j < half; j++)
        {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + half];
            A21[i][j] = A[i + half][j];
            A22[i][j] = A[i + half][j + half];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + half];
            B21[i][j] = B[i + half][j];
            B22[i][j] = B[i + half][j + half];
        }
    }

    divideConquerMultiply(A11, B11, M1, half);
    divideConquerMultiply(A12, B21, M2, half);
    addMatrix(M1, M2, C11, half);

    divideConquerMultiply(A11, B12, M1, half);
    divideConquerMultiply(A12, B22, M2, half);
    addMatrix(M1, M2, C12, half);

    divideConquerMultiply(A21, B11, M1, half);
    divideConquerMultiply(A22, B21, M2, half);
    addMatrix(M1, M2, C21, half);

    divideConquerMultiply(A21, B12, M1, half);
    divideConquerMultiply(A22, B22, M2, half);
    addMatrix(M1, M2, C22, half);

    for (int i = 0; i < half; i++)
    {
        for (int j = 0; j < half; j++)
        {
            C[i][j] = C11[i][j];
            C[i][j + half] = C12[i][j];
            C[i + half][j] = C21[i][j];
            C[i + half][j + half] = C22[i][j];
        }
    }
}

int main()
{
    int n;

    int A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];

    clock_t start, end;
    double timeTaken;

    printf("Enter order of matrix (power of 2): ");
    scanf("%d", &n);

    printf("Enter elements of Matrix A:\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &A[i][j]);
        }
    }

    printf("Enter elements of Matrix B:\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &B[i][j]);
        }
    }

    start = clock();

    divideConquerMultiply(A, B, C, n);

    end = clock();

    timeTaken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nResult Matrix:\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%d ", C[i][j]);
        }

        printf("\n");
    }

    printf("\nRunning Time = %f seconds\n", timeTaken);

    return 0;
}
