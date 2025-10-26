# Task 2a - Social Media Platform ADT

## Problem Overview
This program implements a comprehensive social media platform ADT in C, which includes:
1. **Post Management**: Creating, viewing, deleting, and navigating through posts
2. **Comment System**: Adding and deleting comments on posts
3. **Reply System**: Adding and deleting replies to comments (Bonus feature)

## Problem Description

### Core Features (40 points)
The social media platform supports the following operations:
- **Platform Management**: Create and initialize the platform
- **Post Operations**: Add posts with username and caption, view specific posts, delete posts, navigate between posts
- **Comment Operations**: Add comments to current post, delete specific comments, view all comments
- **Navigation**: Move to next/previous posts in chronological order

### Bonus Features (10 points)
Extended functionality includes:
- **Reply System**: Users can reply to specific comments
- **Reply Management**: Delete specific replies from comments
- **Hierarchical Structure**: Comments contain replies in a nested structure

## Algorithm Explanation

### Post Management (Linked List)
The platform uses a doubly-linked list for posts:
- **Add Post**: Append to the end of the list, update current post pointer
- **Delete Post**: Remove from list, handle current post pointer updates
- **Navigation**: Move current post pointer forward/backward

### Comment Management (Dynamic Array)
Each post maintains comments in a dynamic array:
- **Add Comment**: Append to post's comment array, resize as needed
- **Delete Comment**: Use "nth recent" indexing (1-based from end)
- **View Comments**: Display all comments for current post

### Reply Management (Dynamic Array per Comment)
Each comment can have multiple replies:
- **Add Reply**: Append to specific comment's reply array
- **Delete Reply**: Remove specific reply from specific comment

**Time Complexity**: Most operations are O(1), except deletion which can be O(n)

## Compilation

```bash
make
```

Or manually:
```bash
gcc -o social_platform main.c platform.c post.c comment.c reply.c -Wall -std=c99
```

## Input Format

The program uses a command-line interface with line-by-line input:

```
command
parameter1
parameter2
...
```

**Important Notes**:
- Each command and parameter must be on separate lines
- Commands are case-sensitive and use underscores
- No parameters should be on the same line as the command

## Commands Reference

### Platform Commands
- `create_platform` - Initialize the platform (no parameters)

### Post Commands
- `add_post` - Add a new post
  - Next line: username
  - Next line: caption
- `view_post` - View a specific post
  - Next line: n (post number, 1-indexed)
- `delete_post` - Delete a specific post
  - Next line: n (post number, 1-indexed)
- `current_post` - Display current post (no parameters)
- `next_post` - Move to next post (no parameters)
- `previous_post` - Move to previous post (no parameters)

### Comment Commands
- `add_comment` - Add comment to current post
  - Next line: username
  - Next line: content
- `delete_comment` - Delete specific comment
  - Next line: n (nth recent comment, 1-indexed from end)
- `view_comments` - Display all comments (no parameters)

### Reply Commands (Bonus)
- `add_reply` - Add reply to specific comment
  - Next line: username
  - Next line: content
  - Next line: n (nth recent comment to reply to)
- `delete_reply` - Delete specific reply
  - Next line: n m (comment number and reply number)

## Usage Examples

### Example 1: Basic Post Operations
**Input**:
```
create_platform
add_post
john_doe
Hello world! This is my first post.
view_post
1
```

**Output**:
```
Platform created successfully.
Post added successfully.
Post 1:
Username: john_doe
Caption: Hello world! This is my first post.
```

### Example 2: Comment Operations
**Input**:
```
create_platform
add_post
alice
Beautiful sunset today!
add_comment
bob
Great photo Alice!
add_comment
charlie
Amazing colors!
view_comments
```

**Output**:
```
Platform created successfully.
Post added successfully.
Comment added successfully.
Comment added successfully.
Comments for current post:
1. bob: Great photo Alice!
2. charlie: Amazing colors!
```

### Example 3: Reply Operations (Bonus)
**Input**:
```
create_platform
add_post
alice
Check out this recipe!
add_comment
bob
Looks delicious!
add_reply
alice
Thanks Bob! Let me know if you try it.
1
view_comments
```

**Output**:
```
Platform created successfully.
Post added successfully.
Comment added successfully.
Reply added successfully.
Comments for current post:
1. bob: Looks delicious!
   └─ alice: Thanks Bob! Let me know if you try it.
```

## Testing

Create test scripts for comprehensive validation:

```bash
#!/bin/bash
# Test script for social media platform

echo "Testing basic functionality..."

# Test 1: Platform creation and post management
echo "create_platform
add_post
user1
First post
add_post
user2
Second post
view_post
1
view_post
2" | ./social_platform

echo "---"

# Test 2: Comment system
echo "create_platform
add_post
alice
My vacation photos
add_comment
bob
Great shots!
add_comment
charlie
Where was this taken?
view_comments" | ./social_platform

echo "---"

# Test 3: Navigation
echo "create_platform
add_post
user1
Post 1
add_post
user2
Post 2
add_post
user3
Post 3
current_post
next_post
current_post
previous_post
current_post" | ./social_platform
```

## Data Structures Used

### 1. Post Structure
```c
typedef struct Post {
    char* username;
    char* caption;
    Comment** comments;
    int comment_count;
    int comment_capacity;
    struct Post* next;
    struct Post* prev;
} Post;
```

### 2. Comment Structure
```c
typedef struct Comment {
    char* username;
    char* content;
    Reply** replies;
    int reply_count;
    int reply_capacity;
} Comment;
```

### 3. Reply Structure (Bonus)
```c
typedef struct Reply {
    char* username;
    char* content;
} Reply;
```

### 4. Platform Structure
```c
typedef struct Platform {
    Post* head;
    Post* tail;
    Post* current;
    int post_count;
} Platform;
```

## Memory Management

The program implements comprehensive memory management:
- **Dynamic Allocation**: All strings are allocated using `malloc()`/`strdup()`
- **Proper Cleanup**: All allocated memory is freed when objects are deleted
- **Cascading Deletion**: Deleting a post frees all its comments and replies
- **No Memory Leaks**: All `malloc()` calls have corresponding `free()` calls

## Error Handling

The program handles various error conditions:
- **Invalid Commands**: Unrecognized commands are reported
- **Out of Range**: Invalid post/comment numbers are handled gracefully
- **Empty Platform**: Operations on empty platform are handled
- **Memory Allocation**: Failed allocations are detected and reported

## Implementation Details

### "nth recent" Interpretation
Based on the assignment specification and sample I/O:
- `n=1` refers to the most recent (last) item
- `n=2` refers to the second most recent (second-to-last) item
- This applies to both `delete_comment` and `add_reply` operations

### String Management
- All user input strings are copied using `strdup()`
- Maximum input buffer size: 1024 characters
- Strings are null-terminated and properly managed

### Platform State
- Current post pointer tracks the active post for operations
- Navigation commands update this pointer
- Platform maintains head, tail, and current post references

## Constraints

1. Maximum input line length: 1024 characters
2. Dynamic arrays grow as needed (no fixed limits)
3. Commands must match exactly (case-sensitive, underscores required)
4. Parameters must be on separate lines from commands

## Time Complexity

- **Add Post**: O(1) - append to linked list
- **View Post**: O(n) - traverse to specific post
- **Delete Post**: O(1) - remove from linked list (if current)
- **Add Comment**: O(1) amortized - dynamic array append
- **Delete Comment**: O(k) where k is number of comments
- **Add Reply**: O(1) amortized - dynamic array append
- **Delete Reply**: O(r) where r is number of replies

## Space Complexity

- **Posts**: O(n) where n is number of posts
- **Comments**: O(c) where c is total number of comments
- **Replies**: O(r) where r is total number of replies
- **Overall**: O(n + c + r)

## Code Architecture

The implementation follows modular design principles:
- **`main.c`**: Command-line interface and program entry point
- **`platform.h/.c`**: Core platform functionality and command processing
- **`post.h/.c`**: Post ADT implementation
- **`comment.h/.c`**: Comment ADT implementation
- **`reply.h/.c`**: Reply ADT implementation (Bonus)
- **`Makefile`**: Build configuration

## Assumptions

1. **Input Format**: All inputs follow the specified line-by-line format
2. **Command Syntax**: Commands use exact spelling with underscores
3. **Memory Availability**: Sufficient memory for dynamic allocation
4. **User Input**: Well-formed input (no malicious or corrupted data)
5. **Platform Lifecycle**: Platform is created before any operations

## Submission Checklist

- [x] Compiles without warnings (`-Wall -std=c99`)
- [x] Implements all required functionality
- [x] Includes bonus features (Reply system)
- [x] Proper memory management (no leaks)
- [x] Follows modular design principles
- [x] Handles error conditions gracefully
- [x] Includes comprehensive documentation
- [x] Makefile builds `social_platform` executable

## Testing Strategy

1. **Unit Testing**: Test individual functions for correctness
2. **Integration Testing**: Test complete command sequences
3. **Edge Case Testing**: Test boundary conditions and error cases
4. **Memory Testing**: Verify no memory leaks using valgrind
5. **Performance Testing**: Test with large datasets

## Common Issues and Troubleshooting

### Issue 1: Commands not recognized
**Cause**: Incorrect command spelling or case
**Solution**: Ensure exact spelling with underscores (e.g., `add_post` not `add post`)

### Issue 2: Parameters not read correctly
**Cause**: Parameters on same line as command
**Solution**: Put each parameter on a separate line

### Issue 3: "nth recent" confusion
**Cause**: Misunderstanding of indexing
**Solution**: Remember n=1 is most recent (last item), n=2 is second most recent

### Issue 4: Memory errors
**Cause**: Double-free or use-after-free
**Solution**: Ensure proper cleanup order (replies → comments → posts)

## License

This code is submitted as part of CSPC32 - Data Structures Assignment 2, Task 2a.