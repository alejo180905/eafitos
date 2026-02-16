# Makefile para compilar la shell EAFITos
CC = gcc
CFLAGS = -Iinclude -Wall -Wextra
SRC = $(wildcard src/core/*.c src/commands/*.c src/utils/*.c)
OBJ = $(SRC:.c=.o)
TARGET = eafitos

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)
