CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude
SRC = src/structure.c src/deque.c src/sort.c src/patience.c \
      src/arguments.c src/input.c src/output.c
HEADERS = $(wildcard include/*.h)

ifeq ($(OS),Windows_NT)
  EXE = .exe
  REMOVE = cmd /c del /q
else
  REMOVE = rm -f
endif

all: lab3$(EXE)

lab3$(EXE): src/main.c $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) src/main.c $(SRC) -o $@

clean:
	$(REMOVE) lab3$(EXE)

.PHONY: all clean
