#include <stdio.h>
#include <string.h>
#include <time.h>

int main()
{
    char X[100], Y[100];
    int i, j;

    printf("Enter first string: ");
    scanf("%s", X);

    printf("Enter second string: ");
    scanf("%s", Y);

    int m = strlen(X);
    int n = strlen(Y);

    int L[m + 1][n + 1];

    time_t start, end;

    start = time(NULL);

    // Build LCS table
    for (i = 0; i <= m; i++)
    {
        for (j = 0; j <= n; j++)
        {
            if (i == 0 || j == 0)
                L[i][j] = 0;

            else if (X[i - 1] == Y[j - 1])
                L[i][j] = L[i - 1][j - 1] + 1;

            else
            {
                if (L[i - 1][j] > L[i][j - 1])
                    L[i][j] = L[i - 1][j];
                else
                    L[i][j] = L[i][j - 1];
            }
        }
    }

    int index = L[m][n];
    char lcs[index + 1];

    lcs[index] = '\0';

    i = m;
    j = n;

    // Find LCS string
    while (i > 0 && j > 0)
    {
        if (X[i - 1] == Y[j - 1])
        {
            lcs[index - 1] = X[i - 1];
            i--;
            j--;
            index--;
        }
        else if (L[i - 1][j] > L[i][j - 1])
            i--;
        else
            j--;
    }

    end = time(NULL);

    printf("\nLongest Common Subsequence = %s", lcs);
    printf("\nLength of LCS = %d", L[m][n]);

    printf("\nRunning Time = %ld seconds\n", (end - start));

    return 0;
}