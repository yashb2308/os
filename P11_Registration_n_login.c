#include <stdio.h>
#include <string.h>

#define MAX_USERS 100

typedef struct {
    char username[50];
    char password[50];
} User;

User users[MAX_USERS];
int userCount = 0;

// Register user
void registerUser() {
    if(userCount >= MAX_USERS) {
        printf("User limit reached!\n");
        return;
    }

    char uname[50], pwd[50];
    printf("Enter username: ");
    scanf("%s", uname);

    // Check if username already exists
    for(int i = 0; i < userCount; i++) {
        if(strcmp(users[i].username, uname) == 0) {
            printf("Username already taken! Try a different one.\n");
            return;
        }
    }

    printf("Enter password: ");
    scanf("%s", pwd);

    strcpy(users[userCount].username, uname);
    strcpy(users[userCount].password, pwd);
    userCount++;
    printf("Registration successful!\n");
}

// Login user
void loginUser() {
    char uname[50], pwd[50];
    printf("Enter username: ");
    scanf("%s", uname);
    printf("Enter password: ");
    scanf("%s", pwd);

    for(int i = 0; i < userCount; i++) {
        if(strcmp(users[i].username, uname) == 0 &&
           strcmp(users[i].password, pwd) == 0) {
            printf("Login successful! Welcome, %s.\n", uname);
            return;
        }
    }
    printf("Login failed! Invalid username or password.\n");
}

int main() {
    int choice;
    do {
        printf("\nUser Authentication System Menu:\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: registerUser(); break;
            case 2: loginUser(); break;
            case 3: printf("Exiting program.\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 3);

    return 0;
}