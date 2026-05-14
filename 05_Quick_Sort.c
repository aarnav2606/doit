#include<stdio.h>
#include<time.h>

#define MAX 100

void swap(int *a,int *b){
    int temp = *a;
    *a=*b;
    *b=temp;
}
int partition(int arr[],int low ,int high){
    int pivot = arr[low];
    int i=low;
   
    for(int j =low +1;j<=high;j++){
        if(arr[j]<pivot){
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[low],&arr[i]);
   
    return i;
}

void quicksort(int arr[],int low,int high){
    if(low<high){
        int pivotIndex = partition(arr,low,high);
       
        quicksort(arr,low,pivotIndex-1);
        quicksort(arr,pivotIndex+1,high);
    }
}
int main(){
    int n;
    int arr[MAX];
   
    clock_t start, end;
   
    printf("Enter number of elements : ");
    scanf("%d",&n);
   
    printf("Enter %d elements : \n",n);
    for(int i=0;i<n;i++){
        scanf("%d",&arr[i]);
    }
   
    start = clock();
    quicksort(arr,0,n-1);
    end = clock();
   
    printf("\nSorted array using Quick Sort : \n");
    for(int i=0;i<n;i++){
        printf("%d",arr[i]);
       
    }
    return 0;
}
