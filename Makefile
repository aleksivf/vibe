CC = gcc
PYTHON = python
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude
OBJ = build/structure.o build/deque.o build/sort.o build/arguments.o \
      build/input.o build/output.o
vpath %.c src tests benchmark
HEADERS = $(wildcard include/*.h)

ifeq ($(OS),Windows_NT)
  EXE = .exe
  REMOVE = cmd /c rmdir /s /q
else
  REMOVE = rm -rf
endif

all: bin/lab3$(EXE)

build bin:
	mkdir $@

build/%.o: %.c $(HEADERS) | build
	$(CC) $(CFLAGS) -c $< -o $@

bin/lab3$(EXE): build/main.o $(OBJ) | bin
	$(CC) $^ -o $@

bin/test_lab$(EXE): build/test.o $(OBJ) | bin
	$(CC) $^ -o $@

test: bin/test_lab$(EXE)
	./bin/test_lab$(EXE)

check: all test
	$(PYTHON) tests/commands.py

bin/benchmark_lab$(EXE): build/benchmark.o $(OBJ) | bin
	$(CC) $^ -o $@

bench: bin/benchmark_lab$(EXE)
	./bin/benchmark_lab$(EXE)

clean:
	$(if $(wildcard build),$(REMOVE) build)
	$(if $(wildcard bin),$(REMOVE) bin)

.PHONY: all clean test check bench
