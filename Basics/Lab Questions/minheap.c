#include <stdio.h>
#include <stdlib.h>
#define MAX_SIZE 5

typedef struct {
    int data;
    int priority;
    int order;      
} Element;

typedef struct {
    Element elements[MAX_SIZE];
    int front;
    int size;
    int count;      
} PriorityQueue;

void initializeQueue(PriorityQueue *pq) {
    pq->front = 2;   
    pq->size = 0;
    pq->count = 0;
}

int isEmpty(PriorityQueue *pq) {
    return pq->size == 0;
}

int isFull(PriorityQueue *pq) {
    return pq->size == MAX_SIZE;
}

int getIndex(PriorityQueue *pq, int i) {
    return (pq->front + i) % MAX_SIZE;
}

int comesBefore(PriorityQueue *pq, int a, int b) {
    Element x = pq->elements[getIndex(pq, a)];
    Element y = pq->elements[getIndex(pq, b)];
    if (x.priority != y.priority) {
        return x.priority < y.priority;
    }
    return x.order < y.order;
}

void swap(PriorityQueue *pq, int a, int b) {
    Element temp = pq->elements[getIndex(pq, a)];
    pq->elements[getIndex(pq, a)] = pq->elements[getIndex(pq, b)];
    pq->elements[getIndex(pq, b)] = temp;
}

void enqueue(PriorityQueue *pq, int value, int priority) {
    if (isFull(pq)) {
        printf("Queue is full. Cannot enqueue %d.\n", value);
        return;
    }
    int i = pq->size;
    int pos = getIndex(pq, i);
    pq->elements[pos].data = value;
    pq->elements[pos].priority = priority;
    pq->elements[pos].order = pq->count++;
    pq->size++;

    while (i > 0) {
        int parent = (i - 1) / 2;
        if (!comesBefore(pq, i, parent)) {
            break;
        }
        swap(pq, i, parent);
        i = parent;
    }
    printf("Enqueued %d with priority %d.\n", value, priority);
}

int dequeue(PriorityQueue *pq) {
    if (isEmpty(pq)) {
        printf("Queue is empty. Cannot dequeue.\n");
        return -1;
    }
    int value = pq->elements[pq->front].data;
    pq->size--;
    pq->elements[pq->front] = pq->elements[getIndex(pq, pq->size)];

    int i = 0;
    while (1) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;
        if (left < pq->size && comesBefore(pq, left, smallest)) {
            smallest = left;
        }
        if (right < pq->size && comesBefore(pq, right, smallest)) {
            smallest = right;
        }
        if (smallest == i) {
            break;
        }
        swap(pq, i, smallest);
        i = smallest;
    }
    printf("Dequeued %d.\n", value);
    return value;
}

void display(PriorityQueue *pq) {
    if (isEmpty(pq)) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Min-Heap Circular Priority Queue: \n");
    for (int i = 0; i < pq->size; i++) {
        int pos = getIndex(pq, i);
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

    printf("\nRemoving all elements:\n");
    while (!isEmpty(&pq)) {
        dequeue(&pq);
    }
    return 0;
}
