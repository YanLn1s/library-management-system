#ifndef USER_H
#define USER_H

#define MAX_USERS 50

struct User {

    int id;
    char name[20];
    char password[20];
    int frozen;       /* 0 = 正常, 1 = 被冻结 */
};

extern struct User users[MAX_USERS];
extern int userCount;

void initUsers();
int  loginUser();      /* 返回用户索引, -1 表示失败 */
void registerUser();
void listUsers();
void saveUsers();
void loadUsers();

#endif
