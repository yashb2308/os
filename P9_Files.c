#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char type[20];
    long size;
    int read;
    int write;
    int execute;
} File;

// Function to display file attributes
void displayFileAttributes(File f) {
    printf("\nFile Name: %s\n", f.name);
    printf("File Type: %s\n", f.type);
    printf("File Size: %ld bytes\n", f.size);
    printf("Permissions: %c%c%c\n", 
           f.read ? 'r' : '-', 
           f.write ? 'w' : '-', 
           f.execute ? 'x' : '-');
}

int main() {
    File f;
    char choice;
    FILE *fp;
    char content[1000];

    // Input file attributes
    printf("Enter file name: ");
    scanf("%s", f.name);

    printf("Enter file type (text/binary/executable): ");
    scanf("%s", f.type);

    printf("Set permissions (1 for yes, 0 for no)\n");
    printf("Read permission: ");
    scanf("%d", &f.read);
    printf("Write permission: ");
    scanf("%d", &f.write);
    printf("Execute permission: ");
    scanf("%d", &f.execute);

    // Display attributes
    displayFileAttributes(f);

    // File Operations
    do {
        printf("\nFile Operations Menu:\n");
        printf("1. Create and Write File\n");
        printf("2. Read File\n");
        printf("3. Display Attributes\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf(" %c", &choice);

        switch(choice) {
            case '1':
                if(f.write) {
                    fp = fopen(f.name, "w");
                    if(fp == NULL) {
                        printf("Error creating file!\n");
                        break;
                    }
                    printf("Enter content to write: ");
                    getchar(); // clear newline
                    fgets(content, sizeof(content), stdin);
                    fputs(content, fp);
                    fclose(fp);
                    f.size = strlen(content);
                    printf("File written successfully!\n");
                } else {
                    printf("Write permission denied!\n");
                }
                break;

            case '2':
                if(f.read) {
                    fp = fopen(f.name, "r");
                    if(fp == NULL) {
                        printf("Error opening file!\n");
                        break;
                    }
                    printf("File content:\n");
                    while(fgets(content, sizeof(content), fp) != NULL) {
                        printf("%s", content);
                    }
                    fclose(fp);
                } else {
                    printf("Read permission denied!\n");
                }
                break;

            case '3':
                displayFileAttributes(f);
                break;

            case '4':
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != '4');

    return 0;
}