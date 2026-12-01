/* ============================================================
   SINGLY LINKED LIST
   Operations: insert (begin/end/position), delete (begin/end/position),
               search, display, reverse, count
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node* createNode(int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

void insertAtBeginning(Node **head, int value) {
    Node *newNode = createNode(value);
    newNode->next = *head;
    *head = newNode;
    printf("%d inserted at beginning\n", value);
}

void insertAtEnd(Node **head, int value) {
    Node *newNode = createNode(value);
    if (*head == NULL) {
        *head = newNode;
        printf("%d inserted at end\n", value);
        return;
    }
    Node *temp = *head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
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
    for (int i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;
    if (temp == NULL) {
        printf("Position out of range\n");
        return;
    }
    Node *newNode = createNode(value);
    newNode->next = temp->next;
    temp->next = newNode;
    printf("%d inserted at position %d\n", value, pos);
}

void deleteAtBeginning(Node **head) {
    if (*head == NULL) {
        printf("List is empty\n");
        return;
    }
    Node *temp = *head;
    *head = (*head)->next;
    printf("%d deleted from beginning\n", temp->data);
    free(temp);
}

void deleteAtEnd(Node **head) {
    if (*head == NULL) {
        printf("List is empty\n");
        return;
    }
    if ((*head)->next == NULL) {
        printf("%d deleted from end\n", (*head)->data);
        free(*head);
        *head = NULL;
        return;
    }
    Node *temp = *head;
    while (temp->next->next != NULL)
        temp = temp->next;
    printf("%d deleted from end\n", temp->next->data);
    free(temp->next);
    temp->next = NULL;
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
    for (int i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;
    if (temp == NULL || temp->next == NULL) {
        printf("Position out of range\n");
        return;
    }
    Node *toDelete = temp->next;
    temp->next = toDelete->next;
    printf("%d deleted from position %d\n", toDelete->data, pos);
    free(toDelete);
}

int search(Node *head, int value) {
    int pos = 1;
    while (head != NULL) {
        if (head->data == value)
            return pos;
        head = head->next;
        pos++;
    }
    return -1;
}

int count(Node *head) {
    int c = 0;
    while (head != NULL) {
        c++;
        head = head->next;
    }
    return c;
}

void reverse(Node **head) {
    Node *prev = NULL, *curr = *head, *next = NULL;
    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    *head = prev;
    printf("List reversed\n");
}

void display(Node *head) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    printf("List: ");
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

int main() {
    Node *head = NULL;
    int choice, value, pos;

    while (1) {
        printf("\n--- SINGLY LINKED LIST MENU ---\n");
        printf("1. Insert at Beginning\n2. Insert at End\n3. Insert at Position\n");
        printf("4. Delete at Beginning\n5. Delete at End\n6. Delete at Position\n");
        printf("7. Search\n8. Display\n9. Count\n10. Reverse\n11. Exit\n");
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
                display(head);
                break;
            case 9:
                printf("Count of nodes: %d\n", count(head));
                break;
            case 10:
                reverse(&head);
                break;
            case 11:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}
