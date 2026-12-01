/* ============================================================
   STACK using LINKED LIST
   Operations: push, pop, peek, isEmpty, display, size
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *top;
    int size;
} Stack;

void initStack(Stack *s) {
    s->top = NULL;
    s->size = 0;
}

int isEmpty(Stack *s) {
    return s->top == NULL;
}

void push(Stack *s, int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = s->top;
    s->top = newNode;
    s->size++;
    printf("%d pushed onto stack\n", value);
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack Underflow! Cannot pop\n");
        return -1;
    }
    Node *temp = s->top;
    int value = temp->data;
    s->top = s->top->next;
    free(temp);
    s->size--;
    return value;
}

int peek(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return -1;
    }
    return s->top->data;
}

void display(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return;
    }
    Node *temp = s->top;
    printf("Stack (top -> bottom): ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int size(Stack *s) {
    return s->size;
}

int main() {
    Stack s;
    initStack(&s);
    int choice, value;

    while (1) {
        printf("\n--- STACK (LINKED LIST) MENU ---\n");
        printf("1. Push\n2. Pop\n3. Peek\n4. Display\n5. Size\n6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to push: ");
                scanf("%d", &value);
                push(&s, value);
                break;
            case 2:
                value = pop(&s);
                if (value != -1) printf("Popped value: %d\n", value);
                break;
            case 3:
                value = peek(&s);
                if (value != -1) printf("Top value: %d\n", value);
                break;
            case 4:
                display(&s);
                break;
            case 5:
                printf("Stack size: %d\n", size(&s));
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}
