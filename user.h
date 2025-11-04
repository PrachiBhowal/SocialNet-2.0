#ifndef USER_H
#define USER_H
#include "common.h"
#define XOR_KEY 0xAB

typedef struct {
    int userId;
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD]; // encrypted
    char name[MAX_NAME];
    int isLoggedIn;
} User;

int registerUser(User users[], int* numUsers, const char* username, const char* password, const char* name);
int authenticateUser(User users[], int numUsers, const char* username, const char* password);
void encryptPassword(char* password);
void decryptPassword(char* password);
//void deleteUserAccount(User users[], int* numUsers, struct Node* friends[], int userId);//


#endif
