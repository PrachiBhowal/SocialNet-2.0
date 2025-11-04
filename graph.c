#include "graph.h"

void addFriend(Node* friends[], int u1, int u2) {
    // Add u2 to u1's friend list
    Node* newNode1 = (Node*)malloc(sizeof(Node));
    newNode1->friendId = u2;
    newNode1->next = friends[u1];
    friends[u1] = newNode1;
    
    // Add u1 to u2's friend list (bidirectional)
    Node* newNode2 = (Node*)malloc(sizeof(Node));
    newNode2->friendId = u1;
    newNode2->next = friends[u2];
    friends[u2] = newNode2;
}


void displayFriends(User users[], Node* friends[], int userId) {
    printf("Friends of %s: ", users[userId].name);  // Add user's name here
    Node* curr = friends[userId];
    while (curr) {
        printf("%s ", users[curr->friendId].name);
        curr = curr->next;
    }
    printf("\n");
}


void removeFriendRelation(Node* friends[], int userId, int friendId) {
    Node *curr = friends[userId], *prev = NULL;
    while (curr != NULL) {
        if (curr->friendId == friendId) {
            if (prev == NULL)
                friends[userId] = curr->next;
            else
                prev->next = curr->next;
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void deleteUserAccount(User users[], int* numUsers, Node* friends[], int userId) {
    // Remove this user from others' friend lists
    for (int i = 0; i < *numUsers; i++) {
        if (i != userId) {
            removeFriendRelation(friends, i, userId);
        }
    }

    // Clear this user's own friend list
    Node* curr = friends[userId];
    while (curr != NULL) {
        Node* temp = curr;
        curr = curr->next;
        free(temp);
    }
    friends[userId] = NULL;

    // Shift user array to remove this user entry
    for (int i = userId; i < *numUsers - 1; i++) {
        users[i] = users[i + 1];
        friends[i] = friends[i + 1];
    }
    (*numUsers)--;

    printf("User account deleted successfully, along with related friendships.\n");
}
