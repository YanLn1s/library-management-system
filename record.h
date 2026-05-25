#ifndef RECORD_H
#define RECORD_H

#define MAX_RECORDS 200

struct Record {

    int recordId;
    int userId;
    int bookId;
    char borrowDate[12];
    char returnDate[12];
};

extern struct Record records[MAX_RECORDS];
extern int recordCount;

void borrowBook(int userId);
void returnBook(int userId);
void showMyRecords(int userId);
void showAllRecords();
void saveRecords();
void loadRecords();

#endif
