CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -Iinclude

ifeq ($(OS),Windows_NT)
TARGET = bin/scaffold.exe
else
TARGET = bin/scaffold
endif

SRC = src/main.c src/app.c src/menu.c src/management.c src/record.c src/storage.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)