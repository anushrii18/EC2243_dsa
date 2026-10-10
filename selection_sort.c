#include<stdio.h>
int main()
{
    int arr[5]={5,9,11,55,0};
    int i,j,min,temp;
    for(i=0;i<5-1;i++)
    {
        min=i;
        for(j=i+1;j<5;j++)              //to find the smallest number
        {
            if (arr[j]<arr[min])
            min=j;
        }
        temp=arr[i];                    //swapping
        arr[i]=arr[min];
        arr[min]=temp;
    }
    printf("Sorted array: ");
    for(i=0;i<5;i++)
    {
        printf("%d",arr[i]);
    }
    return 0;
}