#ifndef FILEIO_H
#define FILEIO_H
#include "common.h"
#include "user.h"
#include "graph.h"

void saveUsers(User users[], int n);
int loadUsers(User users[]);
void saveFriends(Node* friends[], int numUsers);
void loadFriends(Node* friends[], int numUsers);

#endif
