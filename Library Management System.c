#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 50
#define FINE_PER_DAY 2

struct Book {
    char title[50];
    char author[50];
    char isbn[20];
    int available;
};

struct Book library[MAX_BOOKS];
int bookCount = 0;

void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("Library is full.\n");
        return;
    }

    printf("Enter book title: ");
    getchar();
    fgets(library[bookCount].title, 50, stdin);
    library[bookCount].title[strcspn(library[bookCount].title, "\n")] = '\0';

    printf("Enter author name: ");
    fgets(library[bookCount].author, 50, stdin);
    library[bookCount].author[strcspn(library[bookCount].author, "\n")] = '\0';

    printf("Enter ISBN: ");
    fgets(library[bookCount].isbn, 20, stdin);
    library[bookCount].isbn[strcspn(library[bookCount].isbn, "\n")] = '\0';

    library[bookCount].available = 1;
    bookCount++;

    printf("Book added successfully.\n");
}

void viewBooks() {
    if (bookCount == 0) {
        printf("No books available.\n");
        return;
    }

    printf("\n--- BOOK LIST ---\n");
    for (int i = 0; i < bookCount; i++) {
        printf("%d. %s | %s | ISBN: %s | %s\n",
               i + 1,
               library[i].title,
               library[i].author,
               library[i].isbn,
               library[i].available ? "Available" : "Issued");
    }
}

void searchBook() {
    char key[50];
    printf("Enter title / author / ISBN to search: ");
    getchar();
    fgets(key, 50, stdin);
    key[strcspn(key, "\n")] = '\0';

    printf("\nSearch Results:\n");
    for (int i = 0; i < bookCount; i++) {
        if (strstr(library[i].title, key) ||
            strstr(library[i].author, key) ||
            strstr(library[i].isbn, key)) {

            printf("%s | %s | ISBN: %s | %s\n",
                   library[i].title,
                   library[i].author,
                   library[i].isbn,
                   library[i].available ? "Available" : "Issued");
        }
    }
}

void checkoutBook() {
    int choice;
    viewBooks();

    printf("Enter book number to checkout: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > bookCount) {
        printf("Invalid choice.\n");
        return;
    }

    if (!library[choice - 1].available) {
        printf("Book already issued.\n");
        return;
    }

    library[choice - 1].available = 0;
    printf("Book issued successfully.\n");
}

void returnBook() {
    int choice, days;

    viewBooks();
    printf("Enter book number to return: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > bookCount) {
        printf("Invalid choice.\n");
        return;
    }

    if (library[choice - 1].available) {
        printf("Book is not issued.\n");
        return;
    }

    printf("Enter overdue days: ");
    scanf("%d", &days);

    library[choice - 1].available = 1;

    if (days > 0) {
        printf("Fine to be paid: Rs. %d\n", days * FINE_PER_DAY);
    } else {
        printf("Book returned successfully. No fine.\n");
    }
}

int main() {
    int option;

    do {
        printf("\n==== LIBRARY MANAGEMENT SYSTEM ====\n");
        printf("1. Add Book\n");
        printf("2. View Books\n");
        printf("3. Search Book\n");
        printf("4. Checkout Book\n");
        printf("5. Return Book\n");
        printf("6. Exit\n");
        printf("Choose option: ");
        scanf("%d", &option);

        switch (option) {
            case 1: addBook(); break;
            case 2: viewBooks(); break;
            case 3: searchBook(); break;
            case 4: checkoutBook(); break;
            case 5: returnBook(); break;
            case 6: printf("Exiting system.\n"); break;
            default: printf("Invalid option.\n");
        }
    } while (option != 6);

    return 0;
}
