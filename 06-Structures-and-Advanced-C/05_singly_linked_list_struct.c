// File: 05_singly_linked_list_struct.c
// Purpose: Implement a dynamic singly linked list (insert front/back, delete, search, display, free)

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next; // Self-referential pointer
} Node;

Node *create_node(int value) {
    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Heap memory allocation failed!\n");
        return NULL;
    }
    new_node->data = value;
    new_node->next = NULL;
    return new_node;
}

void insert_front(Node **head, int value) {
    Node *new_node = create_node(value);
    if (!new_node) return;
    new_node->next = *head;
    *head = new_node;
}

void insert_back(Node **head, int value) {
    Node *new_node = create_node(value);
    if (!new_node) return;

    if (*head == NULL) {
        *head = new_node;
        return;
    }

    Node *curr = *head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = new_node;
}

int delete_value(Node **head, int target) {
    if (*head == NULL) return 0;

    Node *curr = *head;
    Node *prev = NULL;

    while (curr != NULL && curr->data != target) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) return 0; // Not found

    if (prev == NULL) {
        *head = curr->next; // Deleting head node
    } else {
        prev->next = curr->next;
    }

    free(curr);
    return 1;
}

int search_value(const Node *head, int target) {
    int pos = 0;
    while (head != NULL) {
        if (head->data == target) return pos;
        head = head->next;
        pos++;
    }
    return -1;
}

void display_list(const Node *head) {
    if (head == NULL) {
        printf("List is empty: NULL\n");
        return;
    }
    printf("List: ");
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

void free_list(Node **head) {
    Node *curr = *head;
    while (curr != NULL) {
        Node *next_node = curr->next;
        free(curr);
        curr = next_node;
    }
    *head = NULL;
}

int main() {
    Node *head = NULL;
    int choice, val;

    while (1) {
        printf("\n--- Singly Linked List Menu ---\n");
        printf("1. Insert at Front\n2. Insert at Back\n3. Delete Value\n");
        printf("4. Search Value\n5. Display List\n6. Exit & Free Memory\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                printf("Enter integer to insert at front: ");
                scanf("%d", &val);
                insert_front(&head, val);
                display_list(head);
                break;
            case 2:
                printf("Enter integer to insert at back: ");
                scanf("%d", &val);
                insert_back(&head, val);
                display_list(head);
                break;
            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &val);
                if (delete_value(&head, val)) {
                    printf("Deleted %d.\n", val);
                } else {
                    printf("%d not found in list.\n", val);
                }
                display_list(head);
                break;
            case 4:
                printf("Enter value to search: ");
                scanf("%d", &val);
                int idx = search_value(head, val);
                if (idx != -1) printf("Found %d at index %d.\n", val, idx);
                else printf("%d not found.\n", val);
                break;
            case 5:
                display_list(head);
                break;
            case 6:
                free_list(&head);
                printf("All nodes freed. Exiting.\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }

    free_list(&head);
    return 0;
}
