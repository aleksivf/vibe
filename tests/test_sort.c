#include "sort.h"
#include <assert.h>
#include <stdio.h>

typedef void (*Sort)(Deque *, Comparator);

static int compare_flats(const House *a, const House *b) {
  return a->flats_count - b->flats_count;
}

static void test_order(Sort sort, House array[], size_t size, Comparator compare) {
  Deque *deque = create_deque();
  init_deque(deque);
  assert(array_to_deque(deque, array, size));
  sort(deque, compare);
  assert(get_size(deque) == size);

  bool found[300] = {false};
  for (size_t i = 0; i < size; ++i) {
    House *house = get_house(deque, i);
    if (i) assert(compare(get_house(deque, i - 1), house) <= 0);
    int index = house->flats_count - 1;
    assert(index >= 0 && (size_t)index < size);
    assert(!found[index] && house->year == array[index].year);
    found[index] = true;
  }
  clear_deque(deque);
}

static void test_cases(Sort sort) {
  House array[300];
  for (int i = 0; i < 300; ++i) {
    array[i] = generate_house();
    array[i].flats_count = i + 1;
  }
  test_order(sort, array, 0, compare_year_asc);
  test_order(sort, array, 1, compare_year_desc);
  test_order(sort, array, 300, compare_year_asc);
  test_order(sort, array, 300, compare_year_desc);
  test_order(sort, array, 300, compare_flats);
  for (int i = 0; i < 300; ++i) {
    array[i].year = 1980 + i;
  }
  test_order(sort, array, 300, compare_year_desc);
  for (int i = 0; i < 300; ++i) {
    array[i].year = 1980;
  }
  test_order(sort, array, 300, compare_year_asc);
}

int main(void) {
  test_cases(gnome_sort);
  test_cases(quick_sort);
  puts("Sort tests: OK");
  return 0;
}
