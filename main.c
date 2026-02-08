#include <stdio.h>

#define MAX_BOOKS 100  // this is the maximum number of books 

typedef struct { 
    int id;
    char title[60];
    char author[40];
    int year;
    int isIssued;       
    char issuedTo[40]; 
} Book;  // this is used to collect all the informations of the book to the same place 

int findBookIndexById(Book books[], int count, int id) { // we use normal count because we are listing the value and not changing it 
    for (int i = 0; i < count; i++) {
        if (books[i].id == id){
            return i;
        }
    }
    return -1;
}

void addBook(Book books[], int *count) { // we use the pointer *count to be able to modify the value of count 
    if (*count >= MAX_BOOKS) {
        printf("Library is full. Cannot add more books.\n");
        return;
    }

    Book b;
    printf("Enter book ID (unique): ");
    if (scanf("%d", &b.id) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n') {}
        return;
    }
    while (getchar() != '\n') {} 

    if (findBookIndexById(books, *count, b.id) != -1) {
        printf("A book with this ID already exists.\n");
        return;
    }

    printf("Enter title: ");
    scanf(" %59[^\n]", b.title);

    printf("Enter author: ");
    scanf(" %39[^\n]", b.author);


    printf("Enter year: ");
    if (scanf("%d", &b.year) != 1) {
        printf("Invalid input\n");
        while (getchar() != '\n') {}
        return;
    }
    while (getchar() != '\n') {}

    b.isIssued = 0;
    b.issuedTo[0] = '\0';

    books[*count] = b;
    (*count)++;

    printf("Book added successfully!\n");
}

void listBooks(Book books[], int count) {
    if (count == 0) {
        printf("No books in the library.\n");
        return;
    }

    printf("\nID | Title | Author | Year | Status | Issued To\n");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d | %s | %s | %d | %s | %s\n",
               books[i].id,
               books[i].title,
               books[i].author,
               books[i].year,
               (books[i].isIssued == 0 ? "Available" : "Issued"),
               (books[i].isIssued == 0 ? "-" : books[i].issuedTo));
    }
    printf("\n");
}

void searchBookById(Book books[], int count) {
    int id;
    printf("Enter book ID to search: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n') {}
        return;
    }
    while (getchar() != '\n') {}

    int idx = findBookIndexById(books, count, id);
    if (idx == -1) {
        printf("Book not found\n");
        return;
    }

    printf("\n--- Book Details ---\n");
    printf("ID: %d\n", books[idx].id);
    printf("Title: %s\n", books[idx].title);
    printf("Author: %s\n", books[idx].author);
    printf("Year: %d\n", books[idx].year);
    printf("Status: %s\n", (books[idx].isIssued == 0 ? "Available" : "Issued"));
    if (books[idx].isIssued == 1) {
        printf("Issued To: %s\n", books[idx].issuedTo);
    }
    printf("\n");
}

void issueBook(Book books[], int count) {
    int id;
    printf("Enter book ID to issue: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n') {}
        return;
    }
    while (getchar() != '\n') {}

    int idx = findBookIndexById(books, count, id);
    if (idx == -1) {
        printf("Book not found\n");
        return;
    }

    if (books[idx].isIssued == 1) {
        printf("This book is already issued to: %s\n", books[idx].issuedTo);
        return;
    }

    printf("Enter student name: ");
    scanf(" %39[^\n]", books[idx].issuedTo);


    books[idx].isIssued = 1;
    printf("Book issued successfully!\n");
}

void returnBook(Book books[], int count) {
    int id;
    printf("Enter book ID to return: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n') {}
        return;
    }
    while (getchar() != '\n') {}

    int idx = findBookIndexById(books, count, id);
    if (idx == -1) {
        printf("Book not found\n");
        return;
    }

    if (books[idx].isIssued == 0) {
        printf("This book is already available (not issued).\n");
        return;
    }

    books[idx].isIssued = 0;
    books[idx].issuedTo[0] = '\0';
    printf("Book returned successfully!\n");
}
int main(void) {
    Book books[MAX_BOOKS];
    int count = 0;

    int choice;

    while (1) {
        printf("===== Library Menu =====\n");
        printf("1. Add Book\n");
        printf("2. List Books\n");
        printf("3. Search Book by ID\n");
        printf("4. Issue Book\n");
        printf("5. Return Book\n");
        printf("6. Exit\n");
        printf("Choose: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n') {}
            continue;
        }
        while (getchar() != '\n') {} 

        if (choice == 1) {
            addBook(books, &count);
        } else if (choice == 2) {
            listBooks(books, count);
        } else if (choice == 3) {
            searchBookById(books, count);
        } else if (choice == 4) {
            issueBook(books, count);
        } else if (choice == 5) {
            returnBook(books, count);
        } else if (choice == 6) {
            printf("Goodbye!\n");
            break;
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}
