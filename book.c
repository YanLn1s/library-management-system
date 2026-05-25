#include <stdio.h>
#include <string.h>
#include "book.h"

struct Book books[MAX_BOOKS];

int bookCount = 0;


void initBooks() {

    books[0].id = 1001;
    strcpy(books[0].title, "C");
    strcpy(books[0].author, "Tan");
    books[0].total = 5;
    books[0].available = 5;

    books[1].id = 1002;
    strcpy(books[1].title, "Data");
    strcpy(books[1].author, "Yan");
    books[1].total = 4;
    books[1].available = 4;

    books[2].id = 1003;
    strcpy(books[2].title, "Network");
    strcpy(books[2].author, "Xie");
    books[2].total = 3;
    books[2].available = 3;

    bookCount = 3;
}


void addBook() {

    if (bookCount >= MAX_BOOKS) {

        printf("Books are full!\n");
        return;
    }

    printf("Input book id: ");
    scanf("%d", &books[bookCount].id);

    printf("Input title: ");
    scanf("%s", books[bookCount].title);

    printf("Input author: ");
    scanf("%s", books[bookCount].author);

    printf("Input total number: ");
    scanf("%d", &books[bookCount].total);

    books[bookCount].available = books[bookCount].total;

    bookCount++;

    printf("Add success!\n");
}


void searchBook() {

    int id;
    int found = 0;
    int i;

    printf("Input book id: ");
    scanf("%d", &id);

    for (i = 0; i < bookCount; i++) {

        if (books[i].id == id) {

            printf("\nBook found:\n");

            printf("ID: %d\n", books[i].id);
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Total: %d\n", books[i].total);
            printf("Available: %d\n", books[i].available);

            found = 1;
        }
    }

    if (found == 0) {

        printf("Book not found!\n");
    }
}


void showBooks() {

    int i;

    if (bookCount == 0) {

        printf("No books!\n");
        return;
    }

    printf("\n===== All Books =====\n");

    for (i = 0; i < bookCount; i++) {

        printf("%d %s %s %d %d\n",
               books[i].id,
               books[i].title,
               books[i].author,
               books[i].total,
               books[i].available);
    }
}

/* ===== 文件存储：把图书数据写入 books.dat ===== */
void saveBooks() {

    FILE *fp;

    /* 打开文件，"wb" = 二进制写模式 */
    fp = fopen("books.dat", "wb");
    if (fp == NULL) {
        printf("Warning: Cannot save book data!\n");
        return;
    }

    /* 先写数量，再写数组内容 */
    fwrite(&bookCount, sizeof(int), 1, fp);
    fwrite(books, sizeof(struct Book), bookCount, fp);

    fclose(fp);
    printf("Book data saved. (%d books)\n", bookCount);
}

/* ===== 文件加载：从 books.dat 读取图书数据 ===== */
void loadBooks() {

    FILE *fp;

    fp = fopen("books.dat", "rb");
    if (fp == NULL) {
        /* 文件不存在（比如第一次运行），用默认数据 */
        printf("No saved data found, using default books.\n");
        initBooks();
        return;
    }

    fread(&bookCount, sizeof(int), 1, fp);
    fread(books, sizeof(struct Book), bookCount, fp);

    fclose(fp);
    printf("Book data loaded. (%d books)\n", bookCount);
}