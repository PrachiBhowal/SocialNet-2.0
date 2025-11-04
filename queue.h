#ifndef QUEUE_H
#define QUEUE_H
#include "common.h"
#include"user.h"
#include"graph.h"

typedef struct ReqNode {
    int from, to;
    struct ReqNode* next;
} ReqNode;

typedef struct {
    ReqNode *front, *rear;
} Queue;

void initQueue(Queue* q);
void enqueue(Queue* q, int from, int to);
void processQueue(Queue* q, User users[], Node* friends[], int numUsers);

#endif
