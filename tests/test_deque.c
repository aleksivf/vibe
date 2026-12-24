#include "deque.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static House create_house(int year) {
  House house = {.year = year};
  return house;
}

static void check_years(Deque *deque, const int years[], size_t size) {
  assert(get_size(deque) == size);
  House *house = first_house(deque);
  for (size_t i = 0; i < size; ++i) {
    assert(house && house == get_house(deque, i));
    assert(house->year == years[i]);
    house = next_house(deque, house);
  }
  assert(!house);
  house = last_house(deque);
  for (size_t i = size; i > 0; --i) {
    assert(house == get_house(deque, i - 1));
    house = previous_house(deque, house);
  }
  assert(!house);
}

static void test_empty(void) {
  Deque deque;
  init_deque(&deque);
  check_years(&deque, NULL, 0);
  assert(!get_house(&deque, 0));
  assert(!pop_front(&deque));
  assert(!pop_back(&deque));
  assert(!remove_house(&deque, 0));
  assert(!insert_house(&deque, 1, create_house(2000)));
  assert(!deque_to_array(&deque));
  assert(!array_to_deque(&deque, NULL, 1));
  clear_deque(&deque);
}

static void test_push_pop(void) {
  Deque deque;
  init_deque(&deque);
  assert(push_back(&deque, create_house(2000)));
  assert(first_house(&deque) == last_house(&deque));
  assert(push_front(&deque, create_house(1980)));
  int years[] = {1980, 2000};
  check_years(&deque, years, 2);
  swap_houses(first_house(&deque), last_house(&deque));
  assert(first_house(&deque)->year == 2000);
  assert(last_house(&deque)->year == 1980);
  assert(pop_front(&deque));
  assert(first_house(&deque)->year == 1980);
  assert(pop_back(&deque));
  check_years(&deque, NULL, 0);
  clear_deque(&deque);
}

static void test_insert_remove(void) {
  Deque deque;
  init_deque(&deque);
  assert(insert_house(&deque, 0, create_house(1990)));
  assert(insert_house(&deque, 1, create_house(2010)));
  assert(insert_house(&deque, 1, create_house(2000)));
  int years[] = {1990, 2000, 2010};
  check_years(&deque, years, 3);
  assert(!remove_house(&deque, 3));
  assert(remove_house(&deque, 1));
  assert(remove_house(&deque, 0));
  assert(get_size(&deque) == 1 && first_house(&deque)->year == 2010);
  clear_deque(&deque);
}

static void test_array(void) {
  Deque deque;
  init_deque(&deque);
  int years[300];
  for (int i = 0; i < 300; ++i) {
    years[i] = 1700 + i;
  }
  for (int i = 299; i >= 0; --i) {
    assert(push_front(&deque, create_house(years[i])));
  }
  check_years(&deque, years, 300);
  assert(!get_house(&deque, 300));
  House *array = deque_to_array(&deque);
  assert(array);
  clear_deque(&deque);
  assert(array_to_deque(&deque, array, 300));
  free(array);
  check_years(&deque, years, 300);
  assert(array_to_deque(&deque, NULL, 0));
  check_years(&deque, NULL, 0);
  clear_deque(&deque);
}

int main(void) {
  test_empty();
  test_push_pop();
  test_insert_remove();
  test_array();
  puts("Deque tests: OK");
  return 0;
}
