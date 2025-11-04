#ifndef MESSAGE_H
#define MESSAGE_H
#include "user.h"
#include "common.h"

typedef struct messageNode {
    int senderId;
    int receiverId;
    char message[MAX_MESSAGE];
    struct messageNode* next;
} messageNode;

typedef struct {
    messageNode* front;
    messageNode* rear;
} messageQueue;

void initMessageQueue(messageQueue* q);
void Enqueue(messageQueue* q, int sender, int receiver, const char* msg);
void displayMessages(messageQueue* q, User users[],int userId);


#endif
