CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -Iinclude

TARGET = bin/scaffold

SRC = src/main.c src/app.c src/management.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)