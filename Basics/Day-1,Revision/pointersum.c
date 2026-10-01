#include<stdio.h>
int main(){
    int a[5] ;
    int i , sum =0;
    int *ptr;

    printf("Enter elements of first array:");
    for(i=0 ; i<5 ;i++){
        scanf("%d" , &a[i]);
    }
    ptr=a;

    for(i=0 ;i<5; i++){
        sum+= *(ptr+i);
    }

     printf("Sum is %d:" , sum);

    return 0;
}

