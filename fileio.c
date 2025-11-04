#include "common.h"
#include "user.h"
#include "graph.h"
#include "fileio.h"

// Load users from file
int loadUsers(User users[]) {
    FILE* fp = fopen("users.dat", "rb");
    if (!fp) return 0;
    
    int count = 0;
    while (fread(&users[count], sizeof(User), 1, fp) == 1) {
        count++;
    }
    fclose(fp);
    return count;
}

// Save users to file
void saveUsers(User users[], int count) {
    FILE* fp = fopen("users.dat", "wb");
    if (!fp) {
        printf("Error saving users!\n");
        return;
    }
    fwrite(users, sizeof(User), count, fp);
    fclose(fp);
}

// Save friend relationships to file
void saveFriends(Node* friends[], int numUsers) {
    FILE* fp = fopen("friends.dat", "wb");
    if (!fp) {
        printf("Error saving friends file!\n");
        return;
    }

    for (int i = 0; i < numUsers; i++) {
        Node* curr = friends[i];
        while (curr != NULL) {
            // Write both user IDs forming the friendship
            fwrite(&i, sizeof(int), 1, fp);
            fwrite(&curr->friendId, sizeof(int), 1, fp);
            curr = curr->next;
        }
    }

    fclose(fp);
}

// Load friend relationships from file
void loadFriends(Node* friends[], int numUsers) {
    FILE* fp = fopen("friends.dat", "rb");
    if (!fp) return; // No friends file yet

    int u, v;
    while (fread(&u, sizeof(int), 1, fp) == 1 && 
           fread(&v, sizeof(int), 1, fp) == 1) {
        // Add connection in the graph
        addFriend(friends, u, v);
    }

    fclose(fp);
}
