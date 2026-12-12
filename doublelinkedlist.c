#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
} Node;

Node* createNode(int value) {
    Node* node = malloc(sizeof(Node));
    if (node == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    node->data = value;
    node->prev = NULL;
    node->next = NULL;
    return node;
}

void createList(Node** head) {
    int count, value;

    printf("How many nodes? ");
    scanf("%d", &count);

    for (int i = 0; i < count; i++) {
        printf("Enter value: ");
        scanf("%d", &value);

        Node* node = createNode(value);

        if (*head == NULL) {
            *head = node;
        } else {
            Node* tail = *head;
            while (tail->next != NULL)
                tail = tail->next;

            tail->next = node;
            node->prev = tail;
        }
    }
}

void insertLeft(Node** head, int target, int value) {
    Node* current = *head;

    while (current != NULL && current->data != target)
        current = current->next;

    if (current == NULL) {
        printf("Value not found.\n");
        return;
    }

    Node* node = createNode(value);
    node->next = current;
    node->prev = current->prev;

    if (current->prev != NULL)
        current->prev->next = node;
    else
        *head = node;

    current->prev = node;
    printf("Node inserted.\n");
}

void deleteValue(Node** head, int value) {
    Node* current = *head;

    while (current != NULL && current->data != value)
        current = current->next;

    if (current == NULL) {
        printf("Value not found.\n");
        return;
    }

    if (current->prev != NULL)
        current->prev->next = current->next;
    else
        *head = current->next;

    if (current->next != NULL)
        current->next->prev = current->prev;

    free(current);
    printf("Node deleted.\n");
}

void displayList(Node* head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    printf("List: ");
    while (head != NULL) {
        printf("%d <-> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

void freeList(Node* head) {
    while (head != NULL) {
        Node* next = head->next;
        free(head);
        head = next;
    }
}

int main(void) {
    Node* head = NULL;
    int choice, target, value;

    do {
        printf("\n1. Create list\n");
        printf("2. Insert left of a value\n");
        printf("3. Delete a value\n");
        printf("4. Display list\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createList(&head);
                break;
            case 2:
                printf("Enter target value and new value: ");
                scanf("%d %d", &target, &value);
                insertLeft(&head, target, value);
                break;
            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &value);
                deleteValue(&head, value);
                break;
            case 4:
                displayList(head);
                break;
            case 0:
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 0);

    freeList(head);
    return 0;
}
