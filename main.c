#include <stdio.h>
#include "book.h"
#include "user.h"
#include "record.h"
#include "file.h"

void menu(int userId) {

    int choice;

    while (1) {

        printf("\n");
        printf("===== Library System =====\n");
        printf("1. Add Book\n");
        printf("2. Search Book\n");
        printf("3. Show All Books\n");
        printf("4. Borrow Book\n");
        printf("5. Return Book\n");
        printf("6. My Records\n");
        printf("7. Register New User\n");
        printf("8. Show All Users\n");
        printf("9. Show All Records\n");
        printf("0. Exit\n");
        printf("Choose: ");

        scanf("%d", &choice);

        if (choice == 1) {
            addBook();

        } else if (choice == 2) {
            searchBook();

        } else if (choice == 3) {
            showBooks();

        } else if (choice == 4) {
            borrowBook(userId);

        } else if (choice == 5) {
            returnBook(userId);

        } else if (choice == 6) {
            showMyRecords(userId);

        } else if (choice == 7) {
            registerUser();

        } else if (choice == 8) {
            listUsers();

        } else if (choice == 9) {
            showAllRecords();

        } else if (choice == 0) {

            printf("Saving data, please wait...\n");
            saveData();
            printf("System Exit!\n");
            break;

        } else {

            printf("Invalid choice! Please try again.\n");
        }
    }
}


int main() {

    int loginResult;
    int attempts;
    int maxAttempts;

    maxAttempts = 3;
    attempts = 0;

    printf("========================================\n");
    printf("  Welcome to Library Management System  \n");
    printf("========================================\n");

    loadData();

    while (attempts < maxAttempts) {

        loginResult = loginUser();

        if (loginResult != -1) {
            menu(users[loginResult].id);
            return 0;
        }

        attempts++;

        if (attempts < maxAttempts) {
            printf("Remaining attempts: %d\n\n", maxAttempts - attempts);
        }
    }

    printf("Too many failed attempts. System locked.\n");
    return 0;
}
