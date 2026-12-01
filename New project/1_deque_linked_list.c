/* Deque (double-ended queue) using a doubly linked list */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *prev, *next;
} Node;

typedef struct {
    Node *front, *rear;
    int size;
} Deque;

void init(Deque *d) { d->front = d->rear = NULL; d->size = 0; }
int isEmpty(Deque *d) { return d->front == NULL; }

Node *newNode(int x) {
    Node *n = malloc(sizeof(Node));
    if (!n) { printf("Memory allocation failed\n"); exit(1); }
    n->data = x; n->prev = n->next = NULL;
    return n;
}

void insertFront(Deque *d, int x) {
    Node *n = newNode(x);
    if (isEmpty(d)) d->front = d->rear = n;
    else { n->next = d->front; d->front->prev = n; d->front = n; }
    d->size++;
}

void insertRear(Deque *d, int x) {
    Node *n = newNode(x);
    if (isEmpty(d)) d->front = d->rear = n;
    else { n->prev = d->rear; d->rear->next = n; d->rear = n; }
    d->size++;
}

int deleteFront(Deque *d, int *out) {
    if (isEmpty(d)) return 0;
    Node *t = d->front;
    *out = t->data;
    d->front = t->next;
    if (d->front) d->front->prev = NULL; else d->rear = NULL;
    free(t); d->size--;
    return 1;
}

int deleteRear(Deque *d, int *out) {
    if (isEmpty(d)) return 0;
    Node *t = d->rear;
    *out = t->data;
    d->rear = t->prev;
    if (d->rear) d->rear->next = NULL; else d->front = NULL;
    free(t); d->size--;
    return 1;
}

void display(Deque *d) {
    if (isEmpty(d)) { printf("Deque is empty\n"); return; }
    printf("Front -> ");
    for (Node *p = d->front; p; p = p->next) printf("%d ", p->data);
    printf("<- Rear   (size = %d)\n", d->size);
}

int main(void) {
    Deque d; init(&d);
    int ch, x;
    do {
        printf("\n1.Insert Front  2.Insert Rear  3.Delete Front  4.Delete Rear\n"
               "5.Display  6.Peek Front/Rear  0.Exit\nChoice: ");
        if (scanf("%d", &ch) != 1) break;
        switch (ch) {
            case 1: printf("Value: "); scanf("%d", &x); insertFront(&d, x); break;
            case 2: printf("Value: "); scanf("%d", &x); insertRear(&d, x); break;
            case 3: if (deleteFront(&d, &x)) printf("Deleted %d\n", x);
                    else printf("Deque is empty\n"); break;
            case 4: if (deleteRear(&d, &x)) printf("Deleted %d\n", x);
                    else printf("Deque is empty\n"); break;
            case 5: display(&d); break;
            case 6: if (isEmpty(&d)) printf("Deque is empty\n");
                    else printf("Front = %d, Rear = %d\n", d.front->data, d.rear->data);
                    break;
        }
    } while (ch != 0);
    while (deleteFront(&d, &x));   /* free all nodes */
    return 0;
}
