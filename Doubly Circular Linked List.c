#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
#endif

// Node structure
typedef struct Node {
    char data[50];
    struct Node *next;
    struct Node *prev;
} Node;

// Function Prototypes
Node* createNode(char data[]);
Node* insertEnd(Node *head, char data[]);
void displayList(Node *head);
void showTitle();
void clearScreen();
void showCurrentView(Node *head, Node *current);
void showMenu();

int main() {
    Node *head = NULL;
    Node *current = NULL;
    int choice, n;
    char song[50];

    showTitle();

    printf("\nEnter number of songs to load in playlist: ");
    scanf("%d", &n);
    getchar(); 

    if (n <= 0) {
        printf("\nPlaylist must have at least one song.\n");
        return 0;
    }

    for (int i = 1; i <= n; i++) {
        printf("Enter Song %d name: ", i);
        fgets(song, sizeof(song), stdin);
        song[strcspn(song, "\n")] = '\0';
        head = insertEnd(head, song);
    }

    current = head;

    printf("\nPlaylist Loaded: ");
    displayList(head);
    printf("\n(Playlist loops automatically)\n");

    printf("\nPress Enter to start navigation...");
    getchar();

    do {
        clearScreen();
        showTitle();
        showCurrentView(head, current);
        showMenu();

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            current = current->next;   // instant change
            break;

        case 2:
            current = current->prev;   // instant change
            break;

        case 3:
            printf("\nStopping playlist... Thank you!\n");
            break;

        default:
            printf("\n⚠ Invalid choice! Please try again.\n");
            #ifdef _WIN32
                Sleep(1200);
            #else
                sleep(1);
            #endif
        }

    } while (choice != 3);

    return 0;
}

// Clear screen
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Title UI
void showTitle() {
    printf("============================================\n");
    printf("        DOUBLY CIRCULAR PLAYLIST (DCLL)     \n");
    printf("       Navigation: Next & Previous Songs    \n");
    printf("============================================\n");
}

// Show playlist with NOW PLAYING highlighted
void showCurrentView(Node *head, Node *current) {
    if (head == NULL) {
        printf("\nPlaylist is empty.\n");
        return;
    }

    Node *temp = head;
    int index = 1;

    printf("\nCurrent Playlist:\n");
    printf("--------------------------------------------\n");

    do {
        if (temp == current)
            printf(" -> [%d] %s <- (NOW PLAYING)\n", index, temp->data);
        else
            printf("    [%d] %s\n", index, temp->data);

        temp = temp->next;
        index++;
    } while (temp != head);

    printf("--------------------------------------------\n");
}

// Options menu
void showMenu() {
    printf("\nOptions:\n");
    printf("  1. Next Song\n");
    printf("  2. Previous Song\n");
    printf("  3. Exit\n");
}

// Create Node
Node* createNode(char data[]) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    strcpy(newNode->data, data);
    newNode->next = newNode->prev = NULL;
    return newNode;
}

// Insert node at end (circular)
Node* insertEnd(Node *head, char data[]) {
    Node *newNode = createNode(data);

    if (head == NULL) {
        head = newNode;
        newNode->next = newNode;
        newNode->prev = newNode;
    } else {
        Node *last = head->prev;
        newNode->next = head;
        head->prev = newNode;
        newNode->prev = last;
        last->next = newNode;
    }
    return head;
}

// Show playlist once at beginning
void displayList(Node *head) {
    if (head == NULL) {
        printf("Empty");
        return;
    }

    Node *temp = head;
    do {
        printf("%s  ", temp->data);
        temp = temp->next;
    } while (temp != head);
}



fully functioning song playlist code 
andaru nerchukondi baaaga