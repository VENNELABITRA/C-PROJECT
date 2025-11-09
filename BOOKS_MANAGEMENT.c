#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[50];
    char author[50];
    float price;
};

// Function declarations
void addBook();
void viewBooks();
void searchBook();
void deleteBook();
void buyBook();

int main() {
    int choice;

    // Ensure file exists (don’t delete existing data)
    FILE *fp = fopen("books.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    fclose(fp);

    printf("\n------------ BOOK MANAGEMENT SYSTEM ------------\n");
    printf("1. Add Book\n");
    printf("2. View All Books\n");
    printf("3. Search Book\n");
    printf("4. Delete Book\n");
    printf("5. Buy Book\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    if (choice == 1)
        addBook();
    else if (choice == 2)
        viewBooks();
    else if (choice == 3)
        searchBook();
    else if (choice == 4)
        deleteBook();
    else if (choice == 5)
        buyBook();
    else
        printf("Invalid choice!\n");

    printf("\nProgram finished.\n");
    return 0;
}

// ADD BOOK
void addBook() {
    FILE *fp;
    struct Book b;

    fp = fopen("books.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Book ID: ");
    scanf("%d", &b.id);

    printf("Enter Book Title (no spaces): ");
    scanf("%49s", b.title);

    printf("Enter Author Name (no spaces): ");
    scanf("%49s", b.author);

    printf("Enter Price: ");
    scanf("%f", &b.price);

    fprintf(fp, "%d %s %s %.2f\n", b.id, b.title, b.author, b.price);
    fclose(fp);

    printf("Book added successfully!\n");
}

// VIEW BOOKS
void viewBooks() {
    FILE *fp;
    struct Book b;
    int found = 0;

    fp = fopen("books.txt", "r");
    if (fp == NULL) {
        printf("No books found.\n");
        return;
    }

    printf("\n--- AVAILABLE BOOKS ---\n");
    printf("ID\tTitle\t\tAuthor\t\tPrice\n");
    printf("-------------------------------------------------\n");

    while (fscanf(fp, "%d %49s %49s %f", &b.id, b.title, b.author, &b.price) == 4) {
        printf("%d\t%-15s%-15s%.2f\n", b.id, b.title, b.author, b.price);
        found = 1;
    }

    if (!found)
        printf("No books to display.\n");

    fclose(fp);
}

// SEARCH BOOK
void searchBook() {
    FILE *fp;
    struct Book b;
    int id, found = 0;

    fp = fopen("books.txt", "r");
    if (fp == NULL) {
        printf("No books found.\n");
        return;
    }

    printf("Enter Book ID to search: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %49s %49s %f", &b.id, b.title, b.author, &b.price) == 4) {
        if (b.id == id) {
            printf("\nBook Found!\n");
            printf("ID: %d\nTitle: %s\nAuthor: %s\nPrice: %.2f\n",
                   b.id, b.title, b.author, b.price);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Book not found!\n");

    fclose(fp);
}

// DELETE BOOK
void deleteBook() {
    FILE *fp, *temp;
    struct Book b;
    int id, found = 0;

    fp = fopen("books.txt", "r");
    if (fp == NULL) {
        printf("No books found.\n");
        return;
    }

    temp = fopen("temp.txt", "w");
    if (temp == NULL) {
        printf("Error creating temp file!\n");
        fclose(fp);
        return;
    }

    printf("Enter Book ID to delete: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %49s %49s %f", &b.id, b.title, b.author, &b.price) == 4) {
        if (b.id != id)
            fprintf(temp, "%d %s %s %.2f\n", b.id, b.title, b.author, b.price);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (found)
        printf("Book deleted successfully!\n");
    else
        printf("Book ID not found!\n");
}

// BUY BOOK
void buyBook() {
    FILE *fp;
    struct Book b;
    int id, found = 0;
    char confirm;

    fp = fopen("books.txt", "r");
    if (fp == NULL) {
        printf("No books available.\n");
        return;
    }

    printf("Enter Book ID to buy: ");
    scanf("%d", &id);

    while (fscanf(fp, "%d %49s %49s %f", &b.id, b.title, b.author, &b.price) == 4) {
        if (b.id == id) {
            printf("\nBook Found!\n");
            printf("ID: %d\nTitle: %s\nAuthor: %s\nPrice: %.2f\n",
                   b.id, b.title, b.author, b.price);
            printf("\nDo you want to buy this book? (y/n): ");
            scanf(" %c", &confirm);

            if (confirm == 'y' || confirm == 'Y')
                printf("\nPurchase successful! Thank you for buying '%s'.\n", b.title);
            else
                printf("\nPurchase cancelled.\n");

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Book ID not found!\n");

    fclose(fp);
}

