#include<stdio.h>
#include<time.h>

#define MAX 10

void addMatrix(int A[MAX][MAX], int B[MAX][MAX], int C[MAX][MAX], int size)
{
    for(int i = 0; i < size; i++)
    {
        for(int j = 0; j < size; j++)
        {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
}

void subtractMatrix(int A[MAX][MAX], int B[MAX][MAX], int C[MAX][MAX], int size)
{
    for(int i = 0; i < size; i++)
    {
        for(int j = 0; j < size; j++)
        {
            C[i][j] = A[i][j] - B[i][j];
        }
    }
}

void strassen(int A[MAX][MAX], int B[MAX][MAX], int C[MAX][MAX], int n)
{
    if(n == 1)
    {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int half = n / 2;

    int A11[MAX][MAX], A12[MAX][MAX], A21[MAX][MAX], A22[MAX][MAX];
    int B11[MAX][MAX], B12[MAX][MAX], B21[MAX][MAX], B22[MAX][MAX];

    int M1[MAX][MAX], M2[MAX][MAX], M3[MAX][MAX], M4[MAX][MAX];
    int M5[MAX][MAX], M6[MAX][MAX], M7[MAX][MAX];

    int C11[MAX][MAX], C12[MAX][MAX], C21[MAX][MAX], C22[MAX][MAX];

    int T1[MAX][MAX], T2[MAX][MAX];

    for(int i = 0; i < half; i++)
    {
        for(int j = 0; j < half; j++)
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

    addMatrix(A11, A22, T1, half);
    addMatrix(B11, B22, T2, half);
    strassen(T1, T2, M1, half);

    addMatrix(A21, A22, T1, half);
    strassen(T1, B11, M2, half);

    subtractMatrix(B12, B22, T1, half);
    strassen(A11, T1, M3, half);

    subtractMatrix(B21, B11, T1, half);
    strassen(A22, T1, M4, half);

    addMatrix(A11, A12, T1, half);
    strassen(T1, B22, M5, half);

    subtractMatrix(A21, A11, T1, half);
    addMatrix(B11, B12, T2, half);
    strassen(T1, T2, M6, half);

    subtractMatrix(A12, A22, T1, half);
    addMatrix(B21, B22, T2, half);
    strassen(T1, T2, M7, half);

    addMatrix(M1, M4, T1, half);
    subtractMatrix(T1, M5, T2, half);
    addMatrix(T2, M7, C11, half);

    addMatrix(M3, M5, C12, half);

    addMatrix(M2, M4, C21, half);

    subtractMatrix(M1, M2, T1, half);
    addMatrix(T1, M3, T2, half);
    addMatrix(T2, M6, C22, half);

    for(int i = 0; i < half; i++)
    {
        for(int j = 0; j < half; j++)
        {
            C[i][j] = C11[i][j];
            C[i][j + half] = C12[i][j];
            C[i + half][j] = C21[i][j];
            C[i + half][j + half] = C22[i][j];
        }
    }
}

void printMatrix(int A[MAX][MAX], int n)
{
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            printf("%4d", A[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    int n;

    int A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];

    clock_t start, end;

    printf("Enter order of matrix (power of 2): ");
    scanf("%d", &n);

    printf("Enter first matrix:\n");

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            scanf("%d", &A[i][j]);
        }
    }

    printf("Enter second matrix:\n");

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            scanf("%d", &B[i][j]);
        }
    }

    start = clock();

    strassen(A, B, C, n);

    end = clock();

    printf("\nResult Matrix:\n");

    printMatrix(C, n);

    printf("\nRunning Time = %f seconds\n",
           (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}
