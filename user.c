#include <stdio.h>
#include <string.h>
#include "user.h"

/* ===== 全局变量 ===== */
struct User users[MAX_USERS];
int userCount = 0;


/* ===== 初始化默认用户（首次运行时使用） ===== */
void initUsers() {

    /* 管理员账号 */
    users[0].id = 1001;
    strcpy(users[0].name, "admin");
    strcpy(users[0].password, "123456");
    users[0].frozen = 0;

    /* 学生账号 */
    users[1].id = 1002;
    strcpy(users[1].name, "student");
    strcpy(users[1].password, "123456");
    users[1].frozen = 0;

    userCount = 2;
}


/* ===== 用户登录：输入ID和密码，匹配成功返回索引，失败返回-1 ===== */
int loginUser() {

    int id;
    char pwd[20];
    int i;

    printf("\n===== User Login =====\n");
    printf("Input user ID: ");
    scanf("%d", &id);
    printf("Input password: ");
    scanf("%s", pwd);

    /* 遍历所有用户，查找匹配的ID */
    for (i = 0; i < userCount; i++) {
        if (users[i].id == id) {

            /* ID匹配，检查密码 */
            if (strcmp(users[i].password, pwd) == 0) {

                /* 密码对了，检查是否被冻结 */
                if (users[i].frozen == 1) {
                    printf("Account frozen! Contact admin.\n");
                    return -1;
                }

                printf("Login success! Welcome, %s!\n", users[i].name);
                return i;

            } else {
                printf("Wrong password!\n");
                return -1;
            }
        }
    }

    printf("User ID not found!\n");
    return -1;
}


/* ===== 注册新用户 ===== */
void registerUser() {

    int i;

    if (userCount >= MAX_USERS) {
        printf("User list is full!\n");
        return;
    }

    printf("\n===== Register New User =====\n");
    printf("Input new user ID: ");
    scanf("%d", &users[userCount].id);

    /* 检查ID是否已经存在 */
    for (i = 0; i < userCount; i++) {
        if (users[i].id == users[userCount].id) {
            printf("User ID already exists!\n");
            return;
        }
    }

    printf("Input name: ");
    scanf("%s", users[userCount].name);
    printf("Input password: ");
    scanf("%s", users[userCount].password);

    users[userCount].frozen = 0;   /* 新账号默认正常 */

    userCount++;
    printf("Register success!\n");
}


/* ===== 显示所有用户 ===== */
void listUsers() {

    int i;

    if (userCount == 0) {
        printf("No users in system.\n");
        return;
    }

    printf("\n===== All Users =====\n");
    for (i = 0; i < userCount; i++) {
        printf("ID: %d | Name: %s | Status: %s\n",
               users[i].id,
               users[i].name,
               users[i].frozen == 1 ? "Frozen" : "Active");
    }
}


/* ===== 保存用户数据到文件 ===== */
void saveUsers() {

    FILE *fp;

    fp = fopen("users.dat", "wb");
    if (fp == NULL) {
        printf("Warning: Cannot save user data!\n");
        return;
    }

    fwrite(&userCount, sizeof(int), 1, fp);
    fwrite(users, sizeof(struct User), userCount, fp);

    fclose(fp);
    printf("User data saved. (%d users)\n", userCount);
}


/* ===== 从文件加载用户数据 ===== */
void loadUsers() {

    FILE *fp;

    fp = fopen("users.dat", "rb");
    if (fp == NULL) {
        /* 首次运行，用预设账号 */
        printf("No saved user data, using default users.\n");
        initUsers();
        return;
    }

    fread(&userCount, sizeof(int), 1, fp);
    fread(users, sizeof(struct User), userCount, fp);

    fclose(fp);
    printf("User data loaded. (%d users)\n", userCount);
}
