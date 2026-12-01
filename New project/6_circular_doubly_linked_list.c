/* ============================================================
   CIRCULAR DOUBLY LINKED LIST
   Operations: insert (begin/end/position), delete (begin/end/position),
               search, display forward, display backward, count
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
} Node;

Node* createNode(int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void insertAtBeginning(Node **head, int value) {
    Node *newNode = createNode(value);
    if (*head == NULL) {
        *head = newNode;
        newNode->next = newNode;
        newNode->prev = newNode;
        printf("%d inserted at beginning\n", value);
        return;
    }
    Node *last = (*head)->prev;
    newNode->next = *head;
    newNode->prev = last;
    last->next = newNode;
    (*head)->prev = newNode;
    *head = newNode;
    printf("%d inserted at beginning\n", value);
}

void insertAtEnd(Node **head, int value) {
    Node *newNode = createNode(value);
    if (*head == NULL) {
        *head = newNode;
        newNode->next = newNode;
        newNode->prev = newNode;
        printf("%d inserted at end\n", value);
        return;
    }
    Node *last = (*head)->prev;
    last->next = newNode;
    newNode->prev = last;
    newNode->next = *head;
    (*head)->prev = newNode;
    printf("%d inserted at end\n", value);
}

void insertAtPosition(Node **head, int value, int pos) {
    if (pos < 1) {
        printf("Invalid position\n");
        return;
    }
    if (pos == 1) {
        insertAtBeginning(head, value);
        return;
    }
    Node *temp = *head;
    for (int i = 1; i < pos - 1; i++) {
        temp = temp->next;
        if (temp == *head) {
            printf("Position out of range\n");
            return;
        }
    }
    Node *newNode = createNode(value);
    newNode->next = temp->next;
    newNode->prev = temp;
    temp->next->prev = newNode;
    temp->next = newNode;
    printf("%d inserted at position %d\n", value, pos);
}

void deleteAtBeginning(Node **head) {
    if (*head == NULL) {
        printf("List is empty\n");
        return;
    }
    Node *temp = *head;
    if (temp->next == temp) {
        printf("%d deleted from beginning\n", temp->data);
        free(temp);
        *head = NULL;
        return;
    }
    Node *last = temp->prev;
    *head = temp->next;
    (*head)->prev = last;
    last->next = *head;
    printf("%d deleted from beginning\n", temp->data);
    free(temp);
}

void deleteAtEnd(Node **head) {
    if (*head == NULL) {
        printf("List is empty\n");
        return;
    }
    Node *last = (*head)->prev;
    if (last == *head) {
        printf("%d deleted from end\n", last->data);
        free(last);
        *head = NULL;
        return;
    }
    Node *newLast = last->prev;
    newLast->next = *head;
    (*head)->prev = newLast;
    printf("%d deleted from end\n", last->data);
    free(last);
}

void deleteAtPosition(Node **head, int pos) {
    if (*head == NULL || pos < 1) {
        printf("Invalid operation\n");
        return;
    }
    if (pos == 1) {
        deleteAtBeginning(head);
        return;
    }
    Node *temp = *head;
    for (int i = 1; i < pos; i++) {
        temp = temp->next;
        if (temp == *head) {
            printf("Position out of range\n");
            return;
        }
    }
    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    printf("%d deleted from position %d\n", temp->data, pos);
    free(temp);
}

int search(Node *head, int value) {
    if (head == NULL) return -1;
    Node *temp = head;
    int pos = 1;
    do {
        if (temp->data == value)
            return pos;
        temp = temp->next;
        pos++;
    } while (temp != head);
    return -1;
}

int count(Node *head) {
    if (head == NULL) return 0;
    int c = 0;
    Node *temp = head;
    do {
        c++;
        temp = temp->next;
    } while (temp != head);
    return c;
}

void displayForward(Node *head) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    Node *temp = head;
    printf("Forward: ");
    do {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(back to head)\n");
}

void displayBackward(Node *head) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    Node *last = head->prev;
    Node *temp = last;
    printf("Backward: ");
    do {
        printf("%d <-> ", temp->data);
        temp = temp->prev;
    } while (temp != last);
    printf("(back to tail)\n");
}

int main() {
    Node *head = NULL;
    int choice, value, pos;

    while (1) {
        printf("\n--- CIRCULAR DOUBLY LINKED LIST MENU ---\n");
        printf("1. Insert at Beginning\n2. Insert at End\n3. Insert at Position\n");
        printf("4. Delete at Beginning\n5. Delete at End\n6. Delete at Position\n");
        printf("7. Search\n8. Display Forward\n9. Display Backward\n10. Count\n11. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                insertAtBeginning(&head, value);
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                insertAtEnd(&head, value);
                break;
            case 3:
                printf("Enter value and position: ");
                scanf("%d %d", &value, &pos);
                insertAtPosition(&head, value, pos);
                break;
            case 4:
                deleteAtBeginning(&head);
                break;
            case 5:
                deleteAtEnd(&head);
                break;
            case 6:
                printf("Enter position: ");
                scanf("%d", &pos);
                deleteAtPosition(&head, pos);
                break;
            case 7:
                printf("Enter value to search: ");
                scanf("%d", &value);
                pos = search(head, value);
                if (pos != -1)
                    printf("%d found at position %d\n", value, pos);
                else
                    printf("%d not found\n", value);
                break;
            case 8:
                displayForward(head);
                break;
            case 9:
                displayBackward(head);
                break;
            case 10:
                printf("Count of nodes: %d\n", count(head));
                break;
            case 11:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}
