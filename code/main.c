/*
 * main.c
 * Driver code for the Social Media Platform ADT.
 * Provides a command-line interface to interact with the platform.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "platform.h"

#define MAX_CMD_LEN 50
#define MAX_INPUT_LEN 1024

/**
 * @brief Reads a full line from stdin, handling spaces.
 * Allocates memory for the line. Caller must free.
 */
char* readLine() {
    char buffer[MAX_INPUT_LEN];
    // Read a line, handling potential newline
    if (fgets(buffer, MAX_INPUT_LEN, stdin) == NULL) {
        return NULL; // Handle EOF
    }
    
    // Remove trailing newline character
    buffer[strcspn(buffer, "\n")] = 0;
    
    return strdup(buffer);
}

/**
 * @brief Prints all comments and replies for the current post.
 * Matches the format from Sample I/O
 */
void printComments() {
    Comment* comments = viewComments(); 
    if (comments == NULL) {
        // No comments to show, but not an error
        return;
    }

    Comment* currComment = comments;
    while (currComment != NULL) {
        printf("%s %s\n", currComment->username, currComment->content);
        
        // Print replies for this comment
        Reply* currReply = currComment->replies;
        while (currReply != NULL) {
            // Indent replies for clarity, matching sample output style
            printf("  %s %s\n", currReply->username, currReply->content);
            currReply = currReply->next;
        }
        currComment = currComment->next;
    }
}

int main() {
    char cmd[MAX_CMD_LEN];

    // Use while(scanf(...) == 1) to handle EOF
    while (scanf("%s", cmd) == 1) {
        // Consume the rest of the line (the newline character)
        // This is crucial before calling readLine()
        while(getchar() != '\n'); 

        if (strcmp(cmd, "create_platform") == 0) {
            if (socialMediaPlatform == NULL) {
                createPlatform(); 
            }
        } else if (strcmp(cmd, "add_post") == 0) {
            char* user = readLine();
            char* cap = readLine();
            if (!addPost(user, cap)) { 
                printf("Error: Could not add post.\n");
            }
            free(user);
            free(cap);
        } else if (strcmp(cmd, "view_post") == 0) {
            int n;
            scanf("%d", &n);
            Post* post = viewPost(n); 
            if (post) {
                printf("%s %s\n", post->username, post->caption);
            } else {
                /* fixed: include n in the format to avoid a format-warning/error */
                printf("Post %d does not exist.\n", n);
            }
        } else if (strcmp(cmd, "delete_post") == 0) {
            int n;
            scanf("%d", &n);
            if (!deletePost(n)) { 
                printf("Error: Could not delete post %d.\n", n);
            }
        } else if (strcmp(cmd, "current_post") == 0) {
            Post* post = currPost(); 
            if (post) {
                printf("%s %s\n", post->username, post->caption);
            } else {
                printf("No post exists.\n"); 
            }
        } else if (strcmp(cmd, "next_post") == 0) {
            Post* post = nextPost(); 
            if (post) {
                printf("%s %s\n", post->username, post->caption);
            } else {
                printf("Next post does not exist.\n"); 
            }
        } else if (strcmp(cmd, "previous_post") == 0) {
            Post* post = previousPost(); 
            if (post) {
                printf("%s %s\n", post->username, post->caption);
            } else {
                printf("Previous post does not exist.\n"); 
            }
        } else if (strcmp(cmd, "add_comment") == 0) {
            char* user = readLine();
            char* content = readLine();
            if (!addComment(user, content)) { 
                printf("Error: Could not add comment.\n");
            }
            free(user);
            free(content);
        } else if (strcmp(cmd, "delete_comment") == 0) {
            int n;
            scanf("%d", &n);
            if (!deleteComment(n)) { 
                printf("Error: Could not delete comment %d.\n", n);
            }
        } else if (strcmp(cmd, "view_comments") == 0 || strcmp(cmd, "view_all.comments") == 0) {
            printComments();
        } else if (strcmp(cmd, "add_reply") == 0) {
            // This is a bonus function
            char* user = readLine();
            char* content = readLine();
            int n;
            scanf("%d", &n);
            if (!addReply(user, content, n)) { 
                printf("Error: Could not add reply to comment %d.\n", n);
            }
            free(user);
            free(content);
        } else if (strcmp(cmd, "delete_reply") == 0) {
            // This is a bonus function
            int n, m;
            scanf("%d %d", &n, &m);
            if (!deleteReply(n, m)) { 
                printf("Error: Could not delete reply %d from comment %d.\n", m, n);
            }
        } else {
            printf("Error: Unknown command.\n");
        }
    }

    // Clean up all allocated memory before exiting
    freePlatform();
    return 0;
}