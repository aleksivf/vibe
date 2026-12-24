#include "structure.h"
#include <assert.h>
#include <stdio.h>

static void test_year(void) {
  House first = {.year = 1980};
  House second = {.year = 2000};

  assert(compare_year_asc(&first, &second) < 0);
  assert(compare_year_desc(&first, &second) > 0);
  assert(compare_year_asc(&first, &first) == 0);
  assert(compare_year_desc(&first, &first) == 0);
}

int main(void) {
  test_year();
  puts("House tests: OK");
  return 0;
}
