# Makefile for the Social Media Platform ADT
# Implements C compilation as required

# Compiler and flags
CC = gcc
# Enforcing C99 standard, enabling all warnings, and treating warnings as errors
# Define POSIX feature test macro so strdup() is visible on strict standards
CFLAGS = -std=c99 -Wall -Werror -g -D_POSIX_C_SOURCE=200809L

# Source directory
SRCDIR = code

# Target executable name
TARGET = social_platform

# Object files
OBJS = main.o platform.o post.o comment.o reply.o

# Default rule: build the target executable
all: $(TARGET)

# Rule to link the executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Rule to compile .c files into .o files
main.o: $(SRCDIR)/main.c $(SRCDIR)/platform.h
	$(CC) $(CFLAGS) -c $(SRCDIR)/main.c -o main.o

platform.o: $(SRCDIR)/platform.c $(SRCDIR)/platform.h $(SRCDIR)/post.h
	$(CC) $(CFLAGS) -c $(SRCDIR)/platform.c -o platform.o

post.o: $(SRCDIR)/post.c $(SRCDIR)/post.h $(SRCDIR)/comment.h
	$(CC) $(CFLAGS) -c $(SRCDIR)/post.c -o post.o

comment.o: $(SRCDIR)/comment.c $(SRCDIR)/comment.h $(SRCDIR)/reply.h
	$(CC) $(CFLAGS) -c $(SRCDIR)/comment.c -o comment.o

reply.o: $(SRCDIR)/reply.c $(SRCDIR)/reply.h
	$(CC) $(CFLAGS) -c $(SRCDIR)/reply.c -o reply.o

# Clean rule to remove build artifacts
clean:
	rm -f $(TARGET) $(OBJS)