#include<stdio.h>
#include<time.h>

#define MAX 100

void merge(int arr[],int low,int mid,int high){
    int n1 = mid - low +1;
    int n2 = high - mid;
   
    int left[MAX],right[MAX];
   
    for(int i=0;i<n1;i++){
        left[i] = arr[low + i];
    }
    for(int j=0;j<n2;j++){
        right[j] = arr[mid +1 + j];
    }
    int i =0;
    int j =0;
    int k =low;
    while(i<n1 && j<n2){
        if(left[i] <= right[j]){
            arr[k]=left[i];
            i++;
        }
        else{
            arr[k] = right[j];
            j++;
        }
        k++;
    }
    while(i < n1){
        arr[k]=left[i];
        i++;
        k++;
    }
    while(j<n2){
        arr[k]=right[j];
        j++;
        k++;
    }
}


void mergesort(int arr[],int low,int high){
   
    if(low < high){
        int mid = (low + high) / 2;
       
        mergesort(arr,low ,mid);
        mergesort(arr,mid+1,high);
       
        merge(arr,low,mid,high);
    }
   
}
int main(){
   
    int n;
    int arr[MAX];
   
    clock_t start,end;
   
    printf("Enter size of array : ");
    scanf("%d",&n);
   
    printf("Enter %d elements : ",n);
    for(int i=0 ; i<n;i++){
        scanf("%d",&arr[i]);
    }
   
    start = clock();
    mergesort(arr,0,n-1);
    end = clock();
   
    printf("\nSorted array using merge sort:\n");
    for(int i=0 ; i<n ; i++){
        printf("%d", arr[i]);
    }
    printf("\n\nRunning Time = %f seconds\n ",((double)(end - start))/ CLOCKS_PER_SEC);
   
    return 0;
}
