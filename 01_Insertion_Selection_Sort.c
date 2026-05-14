#include <stdio.h>
#include <time.h>

#define MAX 1000

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        int temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}

void copyArray(int source[], int destination[], int n) {
    for (int i = 0; i < n; i++) {
        destination[i] = source[i];
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int n;
    int original[MAX], arr1[MAX], arr2[MAX];

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &original[i]);
    }

    copyArray(original, arr1, n);
    copyArray(original, arr2, n);

    clock_t start, end;
    double timeTaken;

    start = clock();
    insertionSort(arr1, n);
    end = clock();

    timeTaken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nSorted array using Insertion Sort:\n");
    printArray(arr1, n);
    printf("Running time of Insertion Sort: %f seconds\n", timeTaken);

    start = clock();
    selectionSort(arr2, n);
    end = clock();

    timeTaken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nSorted array using Selection Sort:\n");
    printArray(arr2, n);
    printf("Running time of Selection Sort: %f seconds\n", timeTaken);

    return 0;
}
