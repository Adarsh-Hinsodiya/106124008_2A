/*
 * platform.h
 * Defines the main Platform ADT and all its associated functions.
 * This ADT manages the list of posts and the currently viewed post.
 */

#ifndef PLATFORM_H
#define PLATFORM_H

#include "post.h"
#include <stdbool.h> // For bool return type

// Data Type 2.2.3: Platform
typedef struct Platform {
    Post* posts_head;     // Head of the post list (most recent)
    Post* posts_tail;     // Tail of the post list (oldest)
    Post* lastViewedPost; 
    int post_count;       // To manage post list
} Platform;

// Make Platform a global instance as requested
extern Platform* socialMediaPlatform;

// --- Function Prototypes ---

// 2.3.4 Platform Functions
Platform* createPlatform();
bool addPost(char* username, char* caption);
bool deletePost(int n);
Post* viewPost(int n);
Post* currPost();
Post* nextPost();
Post* previousPost();
bool addComment(char* username, char* content);
bool deleteComment(int n);
Comment* viewComments();

// 2.3.4 Bonus Functions
bool addReply(char* username, char* content, int n);
bool deleteReply(int n, int m);

// Helper function for cleanup
void freePlatform();

#endif // PLATFORM_H