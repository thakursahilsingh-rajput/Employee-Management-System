CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = employee
SOURCE = src/main.c

all:
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe
