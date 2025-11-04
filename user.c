#include "user.h"
#include "graph.h"

void encryptPassword(char* password) {
    for (int i = 0; password[i]; i++) {
        password[i] ^= XOR_KEY;
    }
}

void decryptPassword(char* password) {
    encryptPassword(password); // same operation reverses XOR
}

int registerUser(User users[], int* numUsers, const char* username, const char* password, const char* name) {
    for (int i = 0; i < *numUsers; i++)
        if (strcmp(users[i].username, username) == 0)
            return -1;
    users[*numUsers].userId = *numUsers;
    strcpy(users[*numUsers].username, username);
    char encPass[MAX_PASSWORD];
    strcpy(encPass, password);
    encryptPassword(encPass);
    strcpy(users[*numUsers].password, encPass);
    strcpy(users[*numUsers].name, name);
    users[*numUsers].isLoggedIn = 0;
    (*numUsers)++;
    return 0;
}

int authenticateUser(User users[], int numUsers, const char* username, const char* password) {
    for (int i = 0; i < numUsers; i++)
        if (strcmp(users[i].username, username) == 0) {
            char encPass[MAX_PASSWORD];
            strcpy(encPass, users[i].password);
            decryptPassword(encPass); // Decrypts stored encrypted password
            if (strcmp(encPass, password) == 0)
                return i;
        }
    return -1;
}
