
CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGET = restoran
SOURCES = main.c Proje1.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

main.o: main.c Proje1.h
	$(CC) $(CFLAGS) -c main.c

Proje1.o: Proje1.c Proje1.h
	$(CC) $(CFLAGS) -c Proje1.c

run: all
	./$(TARGET)

clean:
	del /Q main.o Proje1.o restoran.exe 2>NUL

.PHONY: all run clean
