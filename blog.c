#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define POST 500

void registerUser();
int loginUser(char username[]);
void createPost(char username[]);
void viewPosts(char username[]);

int main() {
    int choice;
    char username[MAX];

    while (1) {
        printf("\n==== PERSONAL BLOGGING PLATFORM ====\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            registerUser();
            break;

        case 2:
            if (loginUser(username)) {
                int opt;
                do {
                    printf("\n--- Welcome %s ---\n", username);
                    printf("1. Create Post\n");
                    printf("2. View Posts\n");
                    printf("3. Logout\n");
                    printf("Enter option: ");
                    scanf("%d", &opt);

                    switch (opt) {
                    case 1:
                        createPost(username);
                        break;
                    case 2:
                        viewPosts(username);
                        break;
                    case 3:
                        printf("Logged out successfully!\n");
                        break;
                    default:
                        printf("Invalid option!\n");
                    }
                } while (opt != 3);
            }
            break;

        case 3:
            printf("Exiting program...\n");
            exit(0);

        default:
            printf("Invalid choice!\n");
        }
    }
    return 0;
}

void registerUser() {
    FILE *fp;
    char username[MAX], password[MAX];

    fp = fopen("users.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter username: ");
    scanf("%s", username);
    printf("Enter password: ");
    scanf("%s", password);

    fprintf(fp, "%s %s\n", username, password);
    fclose(fp);

    printf("Registration successful!\n");
}

int loginUser(char username[]) {
    FILE *fp;
    char user[MAX], pass[MAX], password[MAX];

    fp = fopen("users.txt", "r");
    if (fp == NULL) {
        printf("No users registered yet!\n");
        return 0;
    }

    printf("Enter username: ");
    scanf("%s", username);
    printf("Enter password: ");
    scanf("%s", password);

    while (fscanf(fp, "%s %s", user, pass) != EOF) {
        if (strcmp(user, username) == 0 &&
            strcmp(pass, password) == 0) {
            fclose(fp);
            printf("Login successful!\n");
            return 1;
        }
    }

    fclose(fp);
    printf("Invalid username or password!\n");
    return 0;
}

void createPost(char username[]) {
    FILE *fp;
    char filename[MAX];
    char post[POST];

    sprintf(filename, "posts_%s.txt", username);
    fp = fopen(filename, "a");

    if (fp == NULL) {
        printf("Error creating post file!\n");
        return;
    }

    getchar(); // clear newline
    printf("Write your blog post:\n");
    fgets(post, POST, stdin);

    fprintf(fp, "%s\n----------------\n", post);
    fclose(fp);

    printf("Post saved successfully!\n");
}

void viewPosts(char username[]) {
    FILE *fp;
    char filename[MAX];
    char ch;

    sprintf(filename, "posts_%s.txt", username);
    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("No posts found!\n");
        return;
    }

    printf("\n--- YOUR BLOG POSTS ---\n");
    while ((ch = fgetc(fp)) != EOF) {
        putchar(ch);
    }

    fclose(fp);
}
