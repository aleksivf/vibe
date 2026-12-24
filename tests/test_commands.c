#include "io.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define PROGRAM "bin\\lab3.exe "
#else
#define PROGRAM "./bin/lab3 "
#endif

#define INPUT "build/test_input.csv"
#define OUTPUT "build/test_output.csv"
#define TABLE "build/test_table.txt"
#define FIRST "PIK,Sokol,0,2019,1,0,72,9,49.25"
#define SECOND "MR Group,Mitino,2,2024,1,1,30,5,53.00"

static void check_file(const char *name, const char *expected) {
  char text[LINE_SIZE];
  FILE *file = fopen(name, "r");
  assert(file);
  size_t size = fread(text, 1, sizeof(text) - 1, file);
  text[size] = '\0';
  assert(!strcmp(text, expected));
  fclose(file);
}

static void test_files(void) {
  assert(system(PROGRAM "--generate 500 --out=" INPUT) == 0);
  assert(system(PROGRAM "-s -a quick -t D -i " INPUT " -o " OUTPUT) == 0);
  Deque deque;
  init_deque(&deque);
  FILE *file = fopen(OUTPUT, "r");
  assert(file && read_csv(file, &deque));
  fclose(file);
  assert(get_size(&deque) == 500);
  for (size_t i = 1; i < get_size(&deque); ++i) {
    assert(get_house(&deque, i - 1)->year >= get_house(&deque, i)->year);
  }
  clear_deque(&deque);
}

static void test_streams(void) {
  FILE *file = fopen(INPUT, "w");
  assert(file);
  fputs(SECOND ENDL FIRST, file);
  fclose(file);
  assert(system(PROGRAM "-s < " INPUT " > " OUTPUT) == 0);
  check_file(OUTPUT, FIRST ENDL SECOND ENDL);
  assert(system(PROGRAM "--sort --algorithm=quick --type=desc --in=" OUTPUT
                " --out=" OUTPUT) == 0);
  check_file(OUTPUT, SECOND ENDL FIRST ENDL);
  assert(system(PROGRAM "--print --in=" OUTPUT " --out=" TABLE) == 0);
  file = fopen(INPUT, "w");
  assert(file);
  fputs(OUTPUT ENDL, file);
  fclose(file);
  assert(system(PROGRAM "-P < " INPUT " > " OUTPUT ".txt") == 0);
  file = fopen(TABLE, "r");
  assert(file);
  char table[LINE_SIZE];
  size_t size = fread(table, 1, sizeof(table) - 1, file);
  table[size] = '\0';
  fclose(file);
  assert(strstr(table, "MR Group") && strstr(table, "PIK"));
  check_file(OUTPUT ".txt", table);
  remove(OUTPUT ".txt");
}

static void test_errors(void) {
  FILE *file = fopen(INPUT, "w");
  assert(file);
  fputs(FIRST ENDL "wrong" ENDL, file);
  fclose(file);
  file = fopen(OUTPUT, "w");
  assert(file);
  fputs("original", file);
  fclose(file);
  assert(system(PROGRAM "-s -i " INPUT " -o " OUTPUT " 2>build/test_error.txt") != 0);
  check_file(OUTPUT, "original");
  assert(system(PROGRAM "-g 1 -o build 2>build/test_error.txt") != 0);
  remove(INPUT);
  assert(system(PROGRAM "-s -i " INPUT " 2>build/test_error.txt") != 0);
  remove("build/test_error.txt");
}

int main(void) {
  test_files();
  test_streams();
  test_errors();
  remove(OUTPUT);
  remove(TABLE);
  puts("Command tests: OK");
  return 0;
}
