#include <stdio.h>
#include <stdlib.h>
#define MAX_SIZE 5

typedef struct {
    int data;
    int priority;
} Element;

typedef struct {
    Element elements[MAX_SIZE];
    int front;
    int size;
} PriorityQueue;

void initializeQueue(PriorityQueue *pq) {
    pq->front = 0;
    pq->size = 0;
}

int isEmpty(PriorityQueue *pq) {
    return pq->size == 0;
}

int isFull(PriorityQueue *pq) {
    return pq->size == MAX_SIZE;
}

void enqueue(PriorityQueue *pq, int value, int priority) {
    if (isFull(pq)) {
        printf("Queue is full. Cannot enqueue %d.\n", value);
        return;
    }
    int i;
    for (i = pq->size - 1; i >= 0; i--) {
        int current = (pq->front + i) % MAX_SIZE;
        int next = (current + 1) % MAX_SIZE;
        if (pq->elements[current].priority > priority) {
            pq->elements[next] = pq->elements[current];
        } else {
            break;
        }
    }
    int pos = (pq->front + i + 1) % MAX_SIZE;
    pq->elements[pos].data = value;
    pq->elements[pos].priority = priority;
    pq->size++;
    printf("Enqueued %d with priority %d.\n", value, priority);
}

int dequeue(PriorityQueue *pq) {
    if (isEmpty(pq)) {
        printf("Queue is empty. Cannot dequeue.\n");
        return -1;
    }
    int value = pq->elements[pq->front].data;
    pq->front = (pq->front + 1) % MAX_SIZE;
    pq->size--;
    printf("Dequeued %d.\n", value);
    return value;
}

void display(PriorityQueue *pq) {
    if (isEmpty(pq)) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Circular Priority Queue: \n");
    for (int i = 0; i < pq->size; i++) {
        int pos = (pq->front + i) % MAX_SIZE;
        printf("Value: %d, Priority: %d\n",
               pq->elements[pos].data, pq->elements[pos].priority);
    }
}

int main() {
    PriorityQueue pq;
    initializeQueue(&pq);
    enqueue(&pq, 10, 2);
    enqueue(&pq, 20, 1);
    enqueue(&pq, 30, 3);
    display(&pq);
    dequeue(&pq);
    display(&pq);
    enqueue(&pq, 40, 0);
    display(&pq);
    enqueue(&pq, 50, 2);
    enqueue(&pq, 60, 4);  
    display(&pq);
    enqueue(&pq, 70, 1);   
    return 0;
}
