#include "stack.h"

void pushPost(Post** top, int userId, const char* content) {
    Post* p = malloc(sizeof(Post));
    p->userId = userId;
    strcpy(p->content, content);
    time_t now = time(NULL);
    strftime(p->timestamp, 20, "%Y-%m-%d %H:%M:%S", localtime(&now));
    p->next = *top;
    *top = p;
}

void displayFeed(Post* top, User users[]) {
    Post* cur = top;
    printf("----- Feed -----\n");
    while (cur) {
        printf("[%s] %s: %s\n", cur->timestamp, users[cur->userId].name, cur->content);
        cur = cur->next;
    }
}
