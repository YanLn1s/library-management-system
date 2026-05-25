#ifndef BOOK_H
#define BOOK_H

#define MAX_BOOKS 100

struct Book {

    int id;
    char title[50];
    char author[20];
    int total;
    int available;
};

extern struct Book books[MAX_BOOKS];
extern int bookCount;

void initBooks();
void addBook();
void searchBook();
void showBooks();
void saveBooks();
void loadBooks();

#endif