#include "common.h"
#include "user.h"
#include "graph.h"
#include "queue.h"
#include "stack.h"
#include "fileio.h"
#include "message.h"

int main() {
    User users[MAX_USERS];
    Node* friends[MAX_USERS] = { NULL };
    Post* feed = NULL;
    Queue reqQ; 
    initQueue(&reqQ);
    messageQueue msgQ;
    initMessageQueue(&msgQ);
    int numUsers = loadUsers(users);
    int logged = -1, choice;

    do {
        printf("\n=== SOCIALNET MENU ===\n");
        printf("1.Register\n2.Login\n3.Post on your feed\n4.View Feed\n5.Friend Request\n6.Process Request\n7.Add Friend\n8.View Friends\n9.Send Message\n10.View Messages\n11.Exit\n12.Delete Account\n Enter your Choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: {
                char regU[MAX_USERNAME], regP[MAX_PASSWORD], regN[MAX_NAME];
                printf("Username: "); fgets(regU, MAX_USERNAME, stdin); regU[strcspn(regU, "\n")] = 0;
                printf("Password: "); fgets(regP, MAX_PASSWORD, stdin); regP[strcspn(regP, "\n")] = 0;
                printf("Name: "); fgets(regN, MAX_NAME, stdin); regN[strcspn(regN, "\n")] = 0;
                if (registerUser(users, &numUsers, regU, regP, regN) == 0)
                    printf("Registered!\n");
                else
                    printf("Username exists!\n");
                break;
            }

            case 2: {
                char logU[MAX_USERNAME], logP[MAX_PASSWORD];
                printf("Username: "); fgets(logU, MAX_USERNAME, stdin); logU[strcspn(logU, "\n")] = 0;
                printf("Password: "); fgets(logP, MAX_PASSWORD, stdin); logP[strcspn(logP, "\n")] = 0;
                int userId = authenticateUser(users, numUsers, logU, logP);
                if (userId >= 0) {
                    logged = userId;
                    printf("Welcome %s!\n", users[logged].name);
                } else {
                    printf("Invalid login!\n");
                }
                break;
            }

            case 3: {
                if (logged < 0) {
                    printf("Login required!\n");
                    break;
                }
                char cont[MAX_CONTENT];
                printf("Enter post: "); fgets(cont, MAX_CONTENT, stdin); cont[strcspn(cont, "\n")] = 0;
                pushPost(&feed, logged, cont);
                break;
            }

            case 4:
                displayFeed(feed, users);
                break;

            case 5: {
                if (logged < 0) {
                    printf("Login required!\n");
                    break;
                }
                int reqUser;
                printf("Send request to user id: ");
                scanf("%d", &reqUser);
                enqueue(&reqQ, logged, reqUser);
                break;
            }

            case 6:
                processQueue(&reqQ, users, friends,numUsers);
                break;

            case 7: {
                int id1, id2;
                printf("Enter two user ids separated by space: ");
                scanf("%d %d", &id1, &id2);
                if (id1 != id2) {
                    addFriend(friends, id1, id2);
                } else {
                    printf("Cannot add yourself as a friend.\n");
                }
                break;
            }

            case 8: {
                int friendView;
                printf("User id: ");
                scanf("%d", &friendView);
                displayFriends(users, friends, friendView);
                break;
            }

            case 9: {
                int receiverId;
                char msg[MAX_MESSAGE];
                printf("Enter receiver user ID: ");
                scanf("%d", &receiverId);
                getchar();
                printf("Enter your message: ");
                fgets(msg, sizeof(msg), stdin);
                msg[strcspn(msg, "\n")] = 0;  
                Enqueue(&msgQ, logged, receiverId, msg);
                printf("Message sent to user %d successfully!\n", receiverId);
                break;
            }

            case 10: {
                displayMessages(&msgQ, users, logged);
                break;
            }

            case 11:
                saveUsers(users, numUsers);
                printf("Goodbye!\n");
                break;

            case 12:
                if (logged < 0) {
                printf("You must log in before deleting your account.\n");
                break;
                }
                printf("Are you sure you want to delete your account? (y/n): ");
                char confirm;
                scanf(" %c", &confirm);
                getchar(); // consume newline
                if (confirm == 'y' || confirm == 'Y') {
                deleteUserAccount(users, &numUsers, friends, logged);
                saveUsers(users, numUsers);
                saveFriends(friends, numUsers);
                logged = -1; // user logged out
                } 
                else {
                printf("Account deletion cancelled.\n");
                }
                break;

            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 11);

    return 0;
}
