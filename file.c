#include <stdio.h>
#include "file.h"
#include "book.h"
#include "user.h"
#include "record.h"

void saveData() {

    saveBooks();
    saveUsers();
    saveRecords();
    printf("All data saved successfully!\n");
}

void loadData() {

    loadBooks();
    loadUsers();
    loadRecords();
    printf("System data loaded.\n");
}
