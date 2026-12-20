# Compilation flags
CC = gcc
CFLAGS = -Wall -Wextra -ggdb -O0

# Executable file
ifeq ($(OS), Windows_NT)
	TARGET = week9.exe
else
	TARGET = week9
endif

# Source files and object files
SRCS = $(wildcard *.c)
OBJS := $(SRCS:.c=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
