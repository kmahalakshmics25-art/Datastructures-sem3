#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

/* Stack operations: push and pop at the head. */
void push(Node** top, int value) {
    Node* node = malloc(sizeof(Node));
    if (node == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    node->data = value;
    node->next = *top;
    *top = node;
    printf("%d pushed onto the stack.\n", value);
}

void pop(Node** top) {
    if (*top == NULL) {
        printf("Stack is empty.\n");
        return;
    }

    Node* removed = *top;
    printf("%d popped from the stack.\n", removed->data);
    *top = removed->next;
    free(removed);
}

void displayStack(Node* top) {
    if (top == NULL) {
        printf("Stack is empty.\n");
        return;
    }

    printf("Stack (top to bottom): ");
    while (top != NULL) {
        printf("%d -> ", top->data);
        top = top->next;
    }
    printf("NULL\n");
}

/* Queue operations: enqueue at the tail, dequeue at the head. */
void enqueue(Node** front, Node** rear, int value) {
    Node* node = malloc(sizeof(Node));
    if (node == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    node->data = value;
    node->next = NULL;

    if (*rear == NULL) {
        *front = node;
    } else {
        (*rear)->next = node;
    }

    *rear = node;
    printf("%d added to the queue.\n", value);
}

void dequeue(Node** front, Node** rear) {
    if (*front == NULL) {
        printf("Queue is empty.\n");
        return;
    }

    Node* removed = *front;
    printf("%d removed from the queue.\n", removed->data);
    *front = removed->next;

    if (*front == NULL) {
        *rear = NULL;
    }

    free(removed);
}

void displayQueue(Node* front) {
    if (front == NULL) {
        printf("Queue is empty.\n");
        return;
    }

    printf("Queue (front to rear): ");
    while (front != NULL) {
        printf("%d -> ", front->data);
        front = front->next;
    }
    printf("NULL\n");
}

void freeList(Node** head) {
    while (*head != NULL) {
        Node* removed = *head;
        *head = (*head)->next;
        free(removed);
    }
}

int main(void) {
    Node* stackTop = NULL;
    Node* queueFront = NULL;
    Node* queueRear = NULL;
    int choice, value;

    do {
        printf("\n--- SINGLY LINKED LIST: STACK AND QUEUE ---\n");
        printf("1. Push onto stack\n");
        printf("2. Pop from stack\n");
        printf("3. Display stack\n");
        printf("4. Enqueue into queue\n");
        printf("5. Dequeue from queue\n");
        printf("6. Display queue\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter value: ");
                if (scanf("%d", &value) == 1) push(&stackTop, value);
                break;

            case 2:
                pop(&stackTop);
                break;

            case 3:
                displayStack(stackTop);
                break;

            case 4:
                printf("Enter value: ");
                if (scanf("%d", &value) == 1)
                    enqueue(&queueFront, &queueRear, value);
                break;

            case 5:
                dequeue(&queueFront, &queueRear);
                break;

            case 6:
                displayQueue(queueFront);
                break;

            case 7:
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 7);

    freeList(&stackTop);
    freeList(&queueFront);
    queueRear = NULL;

    return 0;
}
