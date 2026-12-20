# Compilation flags
CC = gcc
CFLAGS = -Wall -Wextra -ggdb -O0

# Executable file
ifeq ($(OS), Windows_NT)
	TARGET = week13.exe
else
	TARGET = week13
endif

.PHONY: all clean

all: week13

week13: graph.o stack.o queue.o
	$(CC) $(CFLAGS) $^ -o $@

graph.o: graph.c graph.h
	$(CC) $(CFLAGS) -c $< -o $@

stack.o: ../w03-stack/stack.c ../w03-stack/stack.h
	$(CC) $(CFLAGS) -c $< -o $@

queue.o: ../w04-queue/queue.c ../w04-queue/queue.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
