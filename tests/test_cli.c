#include "arguments.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_default(void) {
  Arguments args;
  char *argv[] = {"lab3", "-s"};
  assert(read_arguments(2, argv, &args));
  assert(args.mode == SORT);
  assert(args.algorithm == GNOME && !args.descending);
  assert(!args.input_file && !args.output_file);
}

static void test_short_args(void) {
  Arguments args;
  char *generate[] = {"lab3", "-g", "15", "-o", "houses.csv"};
  assert(read_arguments(5, generate, &args));
  assert(args.mode == GENERATE && args.houses_count == 15);
  assert(!strcmp(args.output_file, "houses.csv"));

  char *sort[] = {"lab3", "-s", "-t", "D", "-a", "quick"};
  assert(read_arguments(6, sort, &args));
  assert(args.mode == SORT && args.algorithm == QUICK && args.descending);

  char *print[] = {"lab3", "-P", "-i", "test data.csv"};
  assert(read_arguments(4, print, &args));
  assert(args.mode == PRINT && !strcmp(args.input_file, "test data.csv"));
}

static void test_long_args(void) {
  Arguments args;
  char *generate[] = {"lab3", "--generate", "0"};
  assert(read_arguments(3, generate, &args));
  assert(args.mode == GENERATE && args.houses_count == 0);

  char *sort[] = {"lab3", "--sort", "--algorithm=quick", "--type=desc",
                  "--in=data.csv", "--out=sorted.csv"};
  assert(read_arguments(6, sort, &args));
  assert(args.algorithm == QUICK && args.descending);
  assert(!strcmp(args.input_file, "data.csv"));
  assert(!strcmp(args.output_file, "sorted.csv"));

  char *print[] = {"lab3", "--print"};
  assert(read_arguments(2, print, &args));
  assert(args.mode == PRINT && !args.input_file);
}

static void test_wrong_args(void) {
  Arguments args;
  char *wrong[][6] = {
    {"lab3"}, {"lab3", "-s", "-P"}, {"lab3", "-g"}, {"lab3", "-g", "-1"},
    {"lab3", "-g", "1x"}, {"lab3", "-g", "9999999999999999999999"},
    {"lab3", "-g", "5", "-i", "data.csv"}, {"lab3", "-s", "-i"},
    {"lab3", "--sort", "--type=up"}, {"lab3", "-s", "-a", "unknown"},
    {"lab3", "-P", "--out="}, {"lab3", "-P", "-t", "A"}
  };
  for (size_t i = 0; i < sizeof(wrong) / sizeof(wrong[0]); ++i) {
    int count = 0;
    while (wrong[i][count]) ++count;
    assert(!read_arguments(count, wrong[i], &args));
  }
}

int main(void) {
  test_default();
  test_short_args();
  test_long_args();
  test_wrong_args();
  puts("CLI tests: OK");
  return 0;
}
