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

void shiftLeft(PriorityQueue *pq) {
    for (int i = 0; i < pq->size; i++) {
        pq->elements[i] = pq->elements[pq->front + i];
    }
    pq->front = 0;
}

void enqueue(PriorityQueue *pq, int value, int priority) {
    if (isFull(pq)) {
        printf("Queue is full. Cannot enqueue %d.\n", value);
        return;
    }
    if (pq->front + pq->size == MAX_SIZE) {   
        shiftLeft(pq);
    }
    int i;
    for (i = pq->front + pq->size - 1; i >= pq->front; i--) {
        if (pq->elements[i].priority > priority) {
            pq->elements[i + 1] = pq->elements[i];
        } else {
            break;
        }
    }
    pq->elements[i + 1].data = value;
    pq->elements[i + 1].priority = priority;
    pq->size++;
    printf("Enqueued %d with priority %d.\n", value, priority);
}

int dequeue(PriorityQueue *pq) {
    if (isEmpty(pq)) {
        printf("Queue is empty. Cannot dequeue.\n");
        return -1;
    }
    int value = pq->elements[pq->front].data;
    pq->front++;
    pq->size--;
    if (isEmpty(pq)) {
        pq->front = 0;
    }
    printf("Dequeued %d.\n", value);
    return value;
}

void display(PriorityQueue *pq) {
    if (isEmpty(pq)) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Priority Queue: \n");
    for (int i = pq->front; i < pq->front + pq->size; i++) {
        printf("Value: %d, Priority: %d\n",
               pq->elements[i].data, pq->elements[i].priority);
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
