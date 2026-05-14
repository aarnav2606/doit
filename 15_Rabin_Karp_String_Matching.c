#include <stdio.h>
#include <string.h>
#include <time.h>

#define d 256
#define q 101

void rabinKarp(char text[], char pattern[])
{
    int n = strlen(text);
    int m = strlen(pattern);

    int i, j;
    int p = 0;
    int t = 0;
    int h = 1;

    for (i = 0; i < m - 1; i++)
    {
        h = (h * d) % q;
    }

    for (i = 0; i < m; i++)
    {
        p = (d * p + pattern[i]) % q;
        t = (d * t + text[i]) % q;
    }

    for (i = 0; i <= n - m; i++)
    {
        if (p == t)
        {
            for (j = 0; j < m; j++)
            {
                if (text[i + j] != pattern[j])
                {
                    break;
                }
            }

            if (j == m)
            {
                printf("Pattern found at index %d\n", i);
            }
        }

        if (i < n - m)
        {
            t = (d * (t - text[i] * h) + text[i + m]) % q;

            if (t < 0)
            {
                t = t + q;
            }
        }
    }
}

int main()
{
    char text[100];
    char pattern[100];

    clock_t start, end;
    double timeTaken;

    printf("Enter text: ");
    scanf("%s", text);

    printf("Enter pattern: ");
    scanf("%s", pattern);

    start = clock();

    rabinKarp(text, pattern);

    end = clock();

    timeTaken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nRunning Time = %f seconds\n", timeTaken);

    return 0;
}

