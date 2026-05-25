#include <stdio.h>
#include <string.h>
#include <time.h>
#include "record.h"
#include "book.h"
#include "user.h"

struct Record records[MAX_RECORDS];
int recordCount = 0;

void borrowBook(int userId) {

    int bookId, i;

    if (recordCount >= MAX_RECORDS) {
        printf("Records are full!\n");
        return;
    }

    printf("Input book id to borrow: ");
    scanf("%d", &bookId);

    for (i = 0; i < bookCount; i++) {
        if (books[i].id == bookId) {
            if (books[i].available <= 0) {
                printf("No available copies!\n");
                return;
            }

            books[i].available--;

            records[recordCount].recordId = recordCount + 1;
            records[recordCount].userId = userId;
            records[recordCount].bookId = bookId;

            time_t t = time(NULL);
            struct tm *tm = localtime(&t);
            sprintf(records[recordCount].borrowDate, "%04d-%02d-%02d",
                    tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday);
            records[recordCount].returnDate[0] = '\0';

            recordCount++;
            printf("Borrow success! Record ID: %d\n", recordCount);
            return;
        }
    }

    printf("Book not found!\n");
}

void returnBook(int userId) {

    int recordId, i;

    printf("Input record id to return: ");
    scanf("%d", &recordId);

    for (i = 0; i < recordCount; i++) {
        if (records[i].recordId == recordId &&
            records[i].userId == userId &&
            records[i].returnDate[0] == '\0') {

            int j;
            for (j = 0; j < bookCount; j++) {
                if (books[j].id == records[i].bookId) {
                    books[j].available++;
                    break;
                }
            }

            time_t t = time(NULL);
            struct tm *tm = localtime(&t);
            sprintf(records[i].returnDate, "%04d-%02d-%02d",
                    tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday);

            printf("Return success!\n");
            return;
        }
    }

    printf("Record not found or already returned!\n");
}

void showMyRecords(int userId) {

    int i, found = 0;

    printf("\n===== My Borrow Records =====\n");
    for (i = 0; i < recordCount; i++) {
        if (records[i].userId == userId) {
            printf("Record#%d | Book#%d | Borrow: %s | Return: %s\n",
                   records[i].recordId,
                   records[i].bookId,
                   records[i].borrowDate,
                   records[i].returnDate[0] ? records[i].returnDate : "Not returned");
            found = 1;
        }
    }
    if (!found) printf("No records.\n");
}

void showAllRecords() {

    int i;

    if (recordCount == 0) {
        printf("No records!\n");
        return;
    }

    printf("\n===== All Borrow Records =====\n");
    for (i = 0; i < recordCount; i++) {
        printf("Record#%d | User#%d | Book#%d | Borrow: %s | Return: %s\n",
               records[i].recordId,
               records[i].userId,
               records[i].bookId,
               records[i].borrowDate,
               records[i].returnDate[0] ? records[i].returnDate : "Not returned");
    }
}

void saveRecords() {

    FILE *fp;
    fp = fopen("records.dat", "wb");
    if (fp == NULL) {
        printf("Warning: Cannot save record data!\n");
        return;
    }

    fwrite(&recordCount, sizeof(int), 1, fp);
    fwrite(records, sizeof(struct Record), recordCount, fp);

    fclose(fp);
    printf("Record data saved. (%d records)\n", recordCount);
}

void loadRecords() {

    FILE *fp;
    fp = fopen("records.dat", "rb");
    if (fp == NULL) {
        printf("No saved record data, starting fresh.\n");
        recordCount = 0;
        return;
    }

    fread(&recordCount, sizeof(int), 1, fp);
    fread(records, sizeof(struct Record), recordCount, fp);

    fclose(fp);
    printf("Record data loaded. (%d records)\n", recordCount);
}
