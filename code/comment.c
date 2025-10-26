/*
 * comment.c
 * Implements the Comment ADT functions.
 */

#include "comment.h"
#include <stdlib.h>
#include <string.h>

// Function 2.3.2: createComment
Comment* createComment(char* username, char* content) {
    Comment* newComment = (Comment*)malloc(sizeof(Comment));
    if (!newComment) {
        return NULL; // Allocation failed
    }

    newComment->username = strdup(username);
    newComment->content = strdup(content);
    newComment->replies = NULL; // No replies initially
    newComment->next = NULL;

    return newComment;
}
