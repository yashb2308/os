#include <stdio.h>
#include <string.h>

#define MAX_FILES 100

typedef struct {
    char name[50];
    char type[20];
    int size;
} File;

File directory[MAX_FILES];
int fileCount = 0;

// Create file
void createFile() {
    if(fileCount >= MAX_FILES) {
        printf("Directory full! Cannot create more files.\n");
        return;
    }

    File f;
    printf("Enter file name: ");
    scanf("%s", f.name);

    // Check for duplicate file name
    for(int i = 0; i < fileCount; i++) {
        if(strcmp(directory[i].name, f.name) == 0) {
            printf("File with this name already exists!\n");
            return;
        }
    }

    printf("Enter file type (text/binary/executable): ");
    scanf("%s", f.type);

    printf("Enter file size (in bytes): ");
    scanf("%d", &f.size);

    directory[fileCount++] = f;
    printf("File '%s' created successfully!\n", f.name);
}

// Search file
void searchFile() {
    char fname[50];
    printf("Enter file name to search: ");
    scanf("%s", fname);

    for(int i = 0; i < fileCount; i++) {
        if(strcmp(directory[i].name, fname) == 0) {
            printf("File Found!\n");
            printf("Name: %s, Type: %s, Size: %d bytes\n",
                   directory[i].name, directory[i].type, directory[i].size);
            return;
        }
    }
    printf("File not found!\n");
}

// Delete file
void deleteFile() {
    char fname[50];
    printf("Enter file name to delete: ");
    scanf("%s", fname);

    for(int i = 0; i < fileCount; i++) {
        if(strcmp(directory[i].name, fname) == 0) {
            for(int j = i; j < fileCount - 1; j++) {
                directory[j] = directory[j+1];
            }
            fileCount--;
            printf("File '%s' deleted successfully!\n", fname);
            return;
        }
    }
    printf("File not found!\n");
}

// Display all files
void displayFiles() {
    if(fileCount == 0) {
        printf("Directory is empty.\n");
        return;
    }
    printf("\nFiles in directory:\n");
    printf("Name\tType\tSize(bytes)\n");
    for(int i = 0; i < fileCount; i++) {
        printf("%s\t%s\t%d\n", directory[i].name, directory[i].type, directory[i].size);
    }
}

int main() {
    int choice;
    do {
        printf("\nSingle-Level Directory Menu:\n");
        printf("1. Create File\n");
        printf("2. Search File\n");
        printf("3. Delete File\n");
        printf("4. Display Files\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: createFile(); break;
            case 2: searchFile(); break;
            case 3: deleteFile(); break;
            case 4: displayFiles(); break;
            case 5: printf("Exiting program.\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 5);

    return 0;
}