/*
 * reply.h
 * Defines the Reply ADT structure and its constructor.
 * A Reply is the innermost data type, part of a singly-linked list.
 */

#ifndef REPLY_H
#define REPLY_H

// Data Type 2.2.4: Reply
typedef struct Reply {
    char* username; 
    char* content;  
    struct Reply* next;
} Reply;

/**
 * @brief Creates a new reply node.
 * Function 2.3.3
 * @param username Username of the replier.
 * @param content Content of the reply.
 * @return A pointer to the newly allocated Reply.
 */
Reply* createReply(char* username, char* content);

#endif // REPLY_H