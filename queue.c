#include "queue.h"
#include "graph.h"

void initQueue(Queue* q) {
    q->front = q->rear = NULL;
}

void enqueue(Queue* q, int from, int to) {
    ReqNode* node = malloc(sizeof(ReqNode));
    node->from = from; node->to = to; node->next = NULL;
    if (q->rear) q->rear->next = node;
    else q->front = node;
    q->rear = node;
}

void processQueue(Queue* q, User users[], Node* friends[], int numUsers) {
    if (!q->front) { 
        printf("No friend requests\n"); 
        return; 
    }
    
    ReqNode* r = q->front;
    
    // Add bounds checking
    if (r->from >= numUsers || r->to >= numUsers || r->from < 0 || r->to < 0) {
        printf("Error: Invalid user IDs in request (from=%d, to=%d)\n", r->from, r->to);
        q->front = r->next;
        if (!q->front) q->rear = NULL;
        free(r);
        return;
    }
    
    printf("%s sent request to %s\n", users[r->from].name, users[r->to].name);
    
    char ch;
    printf("Accept? (y/n): "); 
    scanf(" %c", &ch);
    
    if (ch == 'y') addFriend(friends, r->from, r->to);
    
    q->front = r->next;
    if (!q->front) q->rear = NULL;
    free(r);
}
