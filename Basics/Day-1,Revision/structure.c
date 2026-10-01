#include<stdio.h>
#include<string.h>
struct Student{
    char name[50];
    int age;
};
int main(){
    struct Student s1;
    struct Student *ptr;
    ptr = &s1;
    printf("Enter name of the student:");
    scanf("%s" , ptr->name);    
     printf("Enter age of the student:");
    scanf("%d" , &ptr->age); 
    printf("\nName = %s" , ptr->name);
    printf("\nAge = %d" , ptr->age);
    return 0;
}