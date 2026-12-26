CC = clang
CFLAGS = -Wall -Wextra -Wpedantic -g -O0 -Iinclude

TARGET = tests/test_allocator
OBJS = src/zalloc.o tests/test_allocator.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
