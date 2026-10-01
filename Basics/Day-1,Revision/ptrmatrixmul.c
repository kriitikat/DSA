#include<stdio.h>
#include<math.h>
#include<conio.h>

int main(){
    int r1, r2, c1, c2;
    int a[10][10] , b[10][10] , c[10][10];
    int i,j,k;
    int *p , *q , *r;
    printf("Enter rows and columns for first matrix:");
    scanf("%d%d" ,&r1, &c1);
    printf("Enter rows and columns for second matrix:");
    scanf("%d%d" ,&r2, &c2);

    if(c1 != r2){
        printf("Matrix multiplication is not possible hai!");
    }else{
printf("Enter first matrix:");
for(i =0 ; i<r1 ;i++){
    for(j=0; j<c1 ;j++){
        scanf("%d" , &a[i][j]);
    }
}

printf("Enter second matrix:");
for(i =0 ; i<r2 ;i++){
    for(j=0; j<c2 ;j++){
        scanf("%d" , &b[i][j]);
    }
}

p = &a[0][0];
q = &b[0][0];
r = &c[0][0];

for(i =0 ; i<r1 ;i++){
    for(j=0; j<c2 ;j++){
        *(r + i*10 + j) = 0;
    
    for(k=0 ;k <c1 ;k++){
        *(r + i*10 + j) += *(p + i*10 + k) * *(q+ k*10 + j);
    }
}
}  

printf("Matrix multiplication is :\n");
for(i =0 ; i<r1 ;i++){
    for(j=0; j<c2;j++){
        printf("%d\t" , *(r + i*10 +j));
    }
    printf("\n");
}
}
 return 0;
}