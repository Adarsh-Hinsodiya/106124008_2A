/*
 * post.c
 * Implements the Post ADT functions.
 */

#include "post.h"
#include <stdlib.h>
#include <string.h>

// Function 2.3.1: createPost
Post* createPost(char* username, char* caption) {
    Post* newPost = (Post*)malloc(sizeof(Post));
    if (!newPost) {
        return NULL; // Allocation failed
    }

    newPost->username = strdup(username);
    newPost->caption = strdup(caption);
    newPost->comments = NULL; // No comments initially
    newPost->next = NULL;
    newPost->prev = NULL;

    return newPost;
}