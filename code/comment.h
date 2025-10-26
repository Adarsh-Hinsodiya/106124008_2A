/*
 * comment.h
 * Defines the Comment ADT structure and its constructor.
 * A Comment holds a linked list of Replies.
 * Comments themselves form a singly-linked list.
 */

#ifndef COMMENT_H
#define COMMENT_H

#include "reply.h"

// Data Type 2.2.2: Comment
typedef struct Comment {
    char* username;     
    char* content;      
    Reply* replies;     // Head of the replies list
    struct Comment* next;
} Comment;

/**
 * @brief Creates a new comment node.
 * Function 2.3.2
 * @param username Username of the commenter.
 * @param content Content of the comment.
 * @return A pointer to the newly allocated Comment.
 */
Comment* createComment(char* username, char* content);

#endif // COMMENT_H