#include<stdio.h>
#include<time.h>
#include<limits.h>

#define MAX 100

int matrixChain(int arr[],int n)
{
    int m[MAX][MAX];

    for(int i=1;i<n;i++)
    {
        m[i][i] = 0;
    }

    for(int len=2;len<n;len++)
    {
        for(int i=1;i<n-len+1;i++)
        {
            int j = i + len - 1;

            m[i][j] = INT_MAX;

            for(int k=i;k<j;k++)
            {
                int cost =
                m[i][k]
                + m[k+1][j]
                + arr[i-1]*arr[k]*arr[j];

                if(cost < m[i][j])
                {
                    m[i][j] = cost;
                }
            }
        }
    }

    return m[1][n-1];
}

int main()
{
    int n;

    int arr[MAX];

    clock_t start,end;

    printf("Enter number of matrices : ");
    scanf("%d",&n);

    printf("Enter dimensions array :\n");

    for(int i=0;i<n+1;i++)
    {
        scanf("%d",&arr[i]);
    }

    start = clock();

    int ans = matrixChain(arr,n+1);

    end = clock();

    printf("\nMinimum multiplication cost = %d\n",ans);

    printf("Running Time = %f sec\n",
    (double)(end-start)/CLOCKS_PER_SEC);

    return 0;
}
