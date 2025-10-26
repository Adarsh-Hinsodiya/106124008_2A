/*
 * platform.c
 * Implements all logic for the Social Media Platform ADT.
 * Manages linked lists of posts, comments, and replies.
 */

#include "platform.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Definition of the global platform instance
Platform* socialMediaPlatform = NULL;

// --- Helper Functions for Memory Management ---

/**
 * @brief Frees all replies in a given reply list.
 */
void freeReplies(Reply* head) {
    Reply* current = head;
    while (current != NULL) {
        Reply* toDelete = current;
        current = current->next;
        free(toDelete->username);
        free(toDelete->content);
        free(toDelete);
    }
}

/**
 * @brief Frees all comments and their replies in a given comment list.
 */
void freeComments(Comment* head) {
    Comment* current = head;
    while (current != NULL) {
        Comment* toDelete = current;
        current = current->next;
        
        // Free all replies for this comment
        freeReplies(toDelete->replies); 
        
        free(toDelete->username);
        free(toDelete->content);
        free(toDelete);
    }
}

/**
 * @brief Frees all posts, comments, and replies, and the platform itself.
 */
void freePlatform() {
    if (socialMediaPlatform == NULL) {
        return;
    }

    Post* current = socialMediaPlatform->posts_head;
    while (current != NULL) {
        Post* toDelete = current;
        current = current->next;

        // Free all comments and replies for this post
        freeComments(toDelete->comments); 

        free(toDelete->username);
        free(toDelete->caption);
        free(toDelete);
    }
    
    // Finally, free the platform struct itself
    free(socialMediaPlatform);
    socialMediaPlatform = NULL;
}

// --- Helper Functions for "nth Recent" Logic ---

/**
 * @brief Finds the Nth-from-end comment on a post.
 * "nth recent comment" is interpreted as Nth-from-end
 * to match sample I/O.
 */
Comment* getNthRecentComment(Post* post, int n) {
    if (!post || !post->comments) return NULL;

    int len = 0;
    Comment* curr = post->comments;
    while (curr) {
        len++;
        curr = curr->next;
    }

    if (n <= 0 || n > len) return NULL; // Out of bounds

    int targetIndex = len - n; // 0-based index from the start
    curr = post->comments;
    for (int i = 0; i < targetIndex; i++) {
        curr = curr->next;
    }
    return curr;
}

/**
 * @brief Finds the Nth-from-end reply on a comment.
 * "mth recent reply"
 */
Reply* getNthRecentReply(Comment* comment, int m) {
    if (!comment || !comment->replies) return NULL;
    
    int len = 0;
    Reply* curr = comment->replies;
    while (curr) {
        len++;
        curr = curr->next;
    }

    if (m <= 0 || m > len) return NULL; // Out of bounds

    int targetIndex = len - m; // 0-based index from the start
    curr = comment->replies;
    for (int i = 0; i < targetIndex; i++) {
        curr = curr->next;
    }
    return curr;
}

// --- Platform ADT Function Implementations ---

// Function 2.3.4: createPlatform
Platform* createPlatform() {
    if (socialMediaPlatform != NULL) {
        return socialMediaPlatform; // Only one instance
    }
    socialMediaPlatform = (Platform*)malloc(sizeof(Platform));
    if (!socialMediaPlatform) return NULL;

    socialMediaPlatform->posts_head = NULL;
    socialMediaPlatform->posts_tail = NULL;
    socialMediaPlatform->lastViewedPost = NULL;
    socialMediaPlatform->post_count = 0;
    
    return socialMediaPlatform;
}

// Function 2.3.4: addPost
bool addPost(char* username, char* caption) {
    Post* newPost = createPost(username, caption); 
    if (!newPost) return false;

    if (socialMediaPlatform->posts_head == NULL) {
        // First post
        socialMediaPlatform->posts_head = newPost;
        socialMediaPlatform->posts_tail = newPost;
    } else {
        // Add to the head (most recent)
        newPost->next = socialMediaPlatform->posts_head;
        socialMediaPlatform->posts_head->prev = newPost;
        socialMediaPlatform->posts_head = newPost;
    }

    socialMediaPlatform->post_count++;
    // "If this does not hold... it is the most recently added post"
    socialMediaPlatform->lastViewedPost = newPost; 
    return true;
}

// Function 2.3.4: viewPost
Post* viewPost(int n) {
    if (n <= 0 || n > socialMediaPlatform->post_count) {
        return NULL; // Not existing
    }

    // "nth recent post" means nth from the head
    Post* current = socialMediaPlatform->posts_head;
    for (int i = 1; i < n; i++) {
        if (current == NULL) return NULL; // Should not happen if count is correct
        current = current->next;
    }
    
    if (current != NULL) {
        // "By view, it means the one of which the details were shown latestly."
        socialMediaPlatform->lastViewedPost = current;
    }

    return current;
}

// Function 2.3.4: deletePost
bool deletePost(int n) {
    if (n <= 0 || n > socialMediaPlatform->post_count) {
        return false; // Deletion unsuccessful
    }
    
    // Find the nth recent post
    Post* toDelete = socialMediaPlatform->posts_head;
    for (int i = 1; i < n; i++) {
        if (toDelete == NULL) return false;
        toDelete = toDelete->next;
    }

    if (toDelete == NULL) return false;
    
    // Update lastViewedPost if it's the one being deleted
    // Set it to the most recent post as per default rule
    if (socialMediaPlatform->lastViewedPost == toDelete) {
         socialMediaPlatform->lastViewedPost = socialMediaPlatform->posts_head;
         // If we're deleting the head, it will be updated again below
    }

    // Unlink from doubly-linked list
    if (toDelete->prev) {
        toDelete->prev->next = toDelete->next;
    } else {
        // Deleting the head
        socialMediaPlatform->posts_head = toDelete->next;
    }

    if (toDelete->next) {
        toDelete->next->prev = toDelete->prev;
    } else {
        // Deleting the tail
        socialMediaPlatform->posts_tail = toDelete->prev;
    }

    // If we deleted the head, update lastViewedPost to new head
    if (socialMediaPlatform->lastViewedPost == toDelete) {
        socialMediaPlatform->lastViewedPost = socialMediaPlatform->posts_head;
    }

    // "clear the comments and replies as well"
    freeComments(toDelete->comments);

    free(toDelete->username);
    free(toDelete->caption);
    free(toDelete);

    socialMediaPlatform->post_count--;
    return true;
}

// Function 2.3.4: currPost
Post* currPost() {
    if (socialMediaPlatform->lastViewedPost != NULL) {
        return socialMediaPlatform->lastViewedPost;
    }
    // "if no other post has been viewed... most recent post"
    return socialMediaPlatform->posts_head;
}

// Function 2.3.4: nextPost
Post* nextPost() {
    Post* current = currPost();
    if (current == NULL) return NULL; // No post done

    // "posted just before" = next in list (older)
    if (current->next != NULL) {
        socialMediaPlatform->lastViewedPost = current->next;
        return socialMediaPlatform->lastViewedPost;
    } else {
        // "If... is the first post to be added, then return it."
        return current; // Already the oldest, return itself
    }
}

// Function 2.3.4: previousPost
Post* previousPost() {
    Post* current = currPost();
    if (current == NULL) return NULL;

    // "posted just after" = prev in list (newer)
    if (current->prev != NULL) {
        socialMediaPlatform->lastViewedPost = current->prev;
        return socialMediaPlatform->lastViewedPost;
    } else {
        // "If... is the most recent to be added, then return it."
        return current; // Already the newest, return itself
    }
}

// Function 2.3.4: addComment
bool addComment(char* username, char* content) {
    Post* currentPost = currPost(); // Adds to lastViewedPost
    if (currentPost == NULL) return false;

    Comment* newComment = createComment(username, content);
    if (!newComment) return false;

    // Add to the end of the list ("latest being at last")
    if (currentPost->comments == NULL) {
        currentPost->comments = newComment;
    } else {
        Comment* temp = currentPost->comments;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newComment;
    }
    return true;
}

// Function 2.3.4: deleteComment
bool deleteComment(int n) {
    Post* currentPost = currPost();
    if (currentPost == NULL || currentPost->comments == NULL) return false;

    // Find the Nth-from-end comment
    int len = 0;
    Comment* curr = currentPost->comments;
    while (curr) {
        len++;
        curr = curr->next;
    }

    if (n <= 0 || n > len) return false; // Out of bounds

    int targetIndex = len - n; // 0-based index from the start

    Comment* toDelete = NULL;
    Comment* prev = NULL;
    curr = currentPost->comments;

    if (targetIndex == 0) {
        // Deleting the head
        toDelete = currentPost->comments;
        currentPost->comments = toDelete->next;
    } else {
        for (int i = 0; i < targetIndex; i++) {
            prev = curr;
            curr = curr->next;
        }
        toDelete = curr;
        prev->next = toDelete->next;
    }

    // "clear the replies to the comment as well"
    freeReplies(toDelete->replies);
    free(toDelete->username);
    free(toDelete->content);
    free(toDelete);
    
    return true;
}

// Function 2.3.4: viewComments
Comment* viewComments() {
    Post* currentPost = currPost();
    if (currentPost == NULL) {
        return NULL;
    }
    return currentPost->comments; // Returns the head of the list
}

// Function 2.3.4: addReply [Bonus]
bool addReply(char* username, char* content, int n) {
    Post* currentPost = currPost();
    if (!currentPost) return false;

    // Find the nth recent comment
    Comment* targetComment = getNthRecentComment(currentPost, n);
    if (!targetComment) return false; // Comment not found

    Reply* newReply = createReply(username, content);
    if (!newReply) return false;

    // Add to the end of the reply list ("order... should be the same")
    if (targetComment->replies == NULL) {
        targetComment->replies = newReply;
    } else {
        Reply* temp = targetComment->replies;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newReply;
    }
    return true;
}

// Function 2.3.4: deleteReply [Bonus]
bool deleteReply(int n, int m) {
    Post* currentPost = currPost();
    if (!currentPost) return false;

    // Find the nth recent comment
    Comment* targetComment = getNthRecentComment(currentPost, n);
    if (!targetComment || !targetComment->replies) return false;

    // Find the mth recent reply
    int len = 0;
    Reply* curr = targetComment->replies;
    while (curr) {
        len++;
        curr = curr->next;
    }

    if (m <= 0 || m > len) return false; // Out of bounds

    int targetIndex = len - m; // 0-based index from the start
    
    Reply* toDelete = NULL;
    Reply* prev = NULL;
    curr = targetComment->replies;

    if (targetIndex == 0) {
        // Deleting the head
        toDelete = targetComment->replies;
        targetComment->replies = toDelete->next;
    } else {
        for (int i = 0; i < targetIndex; i++) {
            prev = curr;
            curr = curr->next;
        }
        toDelete = curr;
        prev->next = toDelete->next;
    }

    free(toDelete->username);
    free(toDelete->content);
    free(toDelete);
    
    return true;
}