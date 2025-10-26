/*
 * reply.c
 * Implements the Reply ADT functions.
 */

#include "reply.h"
#include <stdlib.h>
#include <string.h>

// Function 2.3.3: createReply
Reply* createReply(char* username, char* content) {
    Reply* newReply = (Reply*)malloc(sizeof(Reply));
    if (!newReply) {
        return NULL; // Allocation failed
    }

    // Use strdup to allocate memory and copy the strings
    newReply->username = strdup(username);
    newReply->content = strdup(content);
    newReply->next = NULL;

    return newReply;
}