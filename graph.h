#ifndef GRAPH_H
#define GRAPH_H
#include "common.h"
#include "user.h"

typedef struct Node {
    int friendId;
    struct Node* next;
} Node;

void addFriend(Node* friends[], int u1, int u2);
void displayFriends(User users[], Node* friends[], int userId);
void removeFriendRelation(Node* friends[], int userId, int friendId);
void deleteUserAccount(User users[], int* numUsers, struct Node* friends[], int userId);
#endif
