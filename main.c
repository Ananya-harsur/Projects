#include <stdio.h>
#include <stdlib.h>

struct Node {
    char song[100];
    struct Node *next;
    struct Node *prev;
};

struct Node *head = NULL;
struct Node *current = NULL;

void addSong(void) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter song name: ");
    scanf(" %99[^\n]", newNode->song);

    if (head == NULL) {
        head = newNode;
        newNode->next = newNode;
        newNode->prev = newNode;
        current = newNode;
    } else {
        struct Node *last = head->prev;
        newNode->next = head;
        newNode->prev = last;
        last->next = newNode;
        head->prev = newNode;
    }

    printf("Song added successfully!\n");
}

void nextSong(void) {
    if (current == NULL) {
        printf("Playlist is empty!\n");
        return;
    }
    current = current->next;
    printf("Now playing: %s\n", current->song);
}

void previousSong(void) {
    if (current == NULL) {
        printf("Playlist is empty!\n");
        return;
    }
    current = current->prev;
    printf("Now playing: %s\n", current->song);
}

void displayPlaylist(void) {
    struct Node *temp;
    if (head == NULL) {
        printf("Playlist is empty!\n");
        return;
    }

    temp = head;
    printf("\nMusic Playlist:\n");
    do {
        printf("%s\n", temp->song);
        temp = temp->next;
    } while (temp != head);
}

int main(void) {
    int choice;

    do {
        printf("\n1. Add Song\n2. Next Song\n3. Previous Song\n");
        printf("4. Display Playlist\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addSong();
                break;
            case 2:
                nextSong();
                break;
            case 3:
                previousSong();
                break;
            case 4:
                displayPlaylist();
                break;
            case 5:
                printf("Exiting playlist.\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 5);

    return 0;
}
