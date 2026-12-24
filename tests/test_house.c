#include "structure.h"
#include <assert.h>
#include <stdio.h>

static void test_year(void) {
  House first = {.year = 1980};
  House second = {.year = 2000};

  assert(compare_year_asc(&first, &second) < 0);
  assert(compare_year_asc(&second, &first) > 0);
  assert(compare_year_desc(&first, &second) > 0);
  assert(compare_year_desc(&second, &first) < 0);
}

static void test_equal_year(void) {
  House first = {.year = 2000, .floors_count = 5};
  House second = {.year = 2000, .floors_count = 10};

  assert(compare_year_asc(&first, &second) == 0);
  assert(compare_year_desc(&first, &second) == 0);
}

int main(void) {
  test_year();
  test_equal_year();
  puts("House tests: OK");
  return 0;
}
