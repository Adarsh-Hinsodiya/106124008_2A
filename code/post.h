/*
 * post.h
 * Defines the Post ADT structure and its constructor.
 * A Post holds a linked list of Comments.
 * Posts form a doubly-linked list to allow for next/previous traversal.
 */

#ifndef POST_H
#define POST_H

#include "comment.h"

// Data Type 2.2.1: Post
typedef struct Post {
    char* username;     
    char* caption;      
    Comment* comments;  // Head of the comments list
    struct Post* next;  // Next post (older)
    struct Post* prev;  // Previous post (newer)
} Post;

/**
 * @brief Creates a new post node.
 * Function 2.3.1
 * @param username Username of the user posting.
 * @param caption Caption for the post.
 * @return A pointer to the newly allocated Post.
 */
Post* createPost(char* username, char* caption);

#endif // POST_H