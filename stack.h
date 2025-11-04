#ifndef STACK_H
#define STACK_H
#include "common.h"
#include "user.h"

typedef struct Post {
    int userId;
    char content[MAX_CONTENT];
    char timestamp[20];
    struct Post* next;
} Post;

void pushPost(Post** top, int userId, const char* content);
void displayFeed(Post* top, User users[]);

#endif
