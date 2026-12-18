CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -Iinclude

TARGET = bin/scaffold

SRC = src/main.c src/app.c src/menu.c src/management.c src/record.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)