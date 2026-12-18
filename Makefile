CC = gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude
TARGET = build/rtos_project01

all:
	mkdir -p build results
	$(CC) $(CFLAGS) src/main.c -o $(TARGET)

clean:
	rm -rf build results
