#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int roll;
    char name[50];
    float marks;
};

void readStudent(struct Student *s) {
    printf("Enter roll number: ");
    scanf("%d", &s->roll);
    printf("Enter name: ");
    scanf(" %49[^\n]", s->name);
    printf("Enter marks: ");
    scanf("%f", &s->marks);
}

void displayStudent(const struct Student *s) {
    printf("%-6d %-20s %6.2f\n", s->roll, s->name, s->marks);
}

int main(void) {
    int n, i;

    printf("How many students? ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number.\n");
        return 1;
    }

    
    struct Student *students = (struct Student *)malloc(n * sizeof(struct Student));
    if (students == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    
    for (i = 0; i < n; i++) {
        printf("\n--- Student %d ---\n", i + 1);
        readStudent(&students[i]);
    }

    
    printf("\n%-6s %-20s %6s\n", "Roll", "Name", "Marks");
    printf("---------\n");
    struct Student *p = students;          
    for (i = 0; i < n; i++, p++) {         
        displayStudent(p);
    }


    struct Student *topper = students;
    for (i = 1; i < n; i++) {
        if ((students + i)->marks > topper->marks) {
            topper = students + i;
        }
    }
    printf("\nTopper: %s with %.2f marks\n", topper->name, topper->marks);

    free(students);
    return 0;
}