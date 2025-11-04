#include "common.h"
#include "message.h"

void initMessageQueue(messageQueue* q) {
    q->front = NULL;
    q->rear = NULL;
}

void Enqueue(messageQueue *q, int sender, int receiver, const char *msg) {
    messageNode *newNode = (messageNode*)malloc(sizeof(messageNode));
    newNode->senderId = sender;
    newNode->receiverId = receiver;
    strncpy(newNode->message, msg, MAX_MESSAGE);
    newNode->message[MAX_MESSAGE - 1] = '\0';
    newNode->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
}

void displayMessages(messageQueue *q, User users[], int userId) {
    printf("Messages for %s (User %d):\n", users[userId].name, userId);
    
    messageNode *curr = q->front;
    int found = 0;
    
    while (curr != NULL) {
        if (curr->receiverId == userId) {
            printf("From %s (User %d): %s\n", 
                   users[curr->senderId].name, 
                   curr->senderId, 
                   curr->message);
            found = 1;
        }
        curr = curr->next;
    }
    
    if (!found) {
        printf("No messages yet.\n");
    }
}


