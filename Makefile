CC = gcc
PY = python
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

TESTS = test_house test_generator test_deque test_cli test_sort test_io
TEST_BINS = $(addprefix bin/,$(addsuffix $(EXE),$(TESTS)))

all: bin/lab3$(EXE) $(TEST_BINS) bin/benchmark_lab$(EXE)

build bin:
	mkdir $@

build/%.o: %.c $(HEADERS) | build
	$(CC) $(CFLAGS) -c $< -o $@

bin/lab3$(EXE): build/main.o $(OBJ) | bin
	$(CC) $^ -o $@

$(TEST_BINS): bin/%$(EXE): build/%.o $(OBJ) | bin
	$(CC) $^ -o $@

$(TESTS): %: bin/%$(EXE)
	./bin/$@$(EXE)

test_commands: bin/lab3$(EXE)

test: $(TESTS)

check: test

bin/benchmark_lab$(EXE): build/benchmark.o $(OBJ) | bin
	$(CC) $^ -o $@

bench: bin/benchmark_lab$(EXE)
	./bin/benchmark_lab$(EXE)

clean:
	$(if $(wildcard build),$(REMOVE) build)
	$(if $(wildcard bin),$(REMOVE) bin)

graph:
	$(PY) ./benchmark/graph.py

.PHONY: all clean test check bench $(TESTS)
