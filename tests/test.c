#include "header.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define HOUSE_COUNT 300
#define FIRST_YEAR 1980
#define SECOND_YEAR 2000
#define TEST_CSV "\"A, \"\"B\"\"\",Sokol,1,2000,1,0,100,10,53.20" ENDL
#define INVALID_CSV "PIK,Sokol,1,2000,7,0,100,10,53.20" ENDL

static void test_structure(void) {
  for (int i = 0; i < HOUSE_COUNT; ++i) {
    House house = generate_house();
    assert(house.developer[0] && house.district[0]);
    assert(house.type < TYPES_COUNT);
    assert(house.year >= FIRST_BUILD_YEAR && house.year <= LAST_BUILD_YEAR);
    assert(house.floors_count >= MIN_FLOORS_COUNT);
    assert(house.floors_count <= MAX_FLOORS_COUNT);
    assert(house.flats_count % house.floors_count == 0);
    assert(house.lift == (house.floors_count >= LIFT_FROM_FLOOR));
    assert(house.average_area >= MIN_AREA / AREA_DIVISOR);
    assert(house.average_area <= MAX_AREA / AREA_DIVISOR);
  }
  House a = {.year = FIRST_YEAR};
  House b = {.year = SECOND_YEAR};
  assert(compare_year_asc(&a, &b) < 0);
  assert(compare_year_desc(&a, &b) > 0);
  assert(compare_year_asc(&a, &a) == 0);
  assert(compare_year_desc(&a, &a) == 0);
}

static void test_deque(void) {
  Deque deque;
  init_deque(&deque);
  assert(!get_size(&deque));
  assert(!first_house(&deque) && !last_house(&deque));
  assert(!pop_back(&deque) && !pop_front(&deque));
  assert(!remove_house(&deque, 0));
  assert(!deque_to_array(&deque));
  assert(!array_to_deque(&deque, NULL, 1));

  // Сначала край массива окажется между первым и вторым домом.
  House house = {.year = SECOND_YEAR};
  assert(!insert_house(&deque, 1, house));
  assert(push_back(&deque, house));
  house.year = FIRST_YEAR;
  assert(push_front(&deque, house));
  House *first = first_house(&deque);
  House *last = last_house(&deque);
  assert(first->year == FIRST_YEAR && last->year == SECOND_YEAR);
  assert(next_house(&deque, first) == last);
  assert(previous_house(&deque, last) == first);
  assert(!previous_house(&deque, first) && !next_house(&deque, last));
  swap_houses(first, last);
  assert(first->year == SECOND_YEAR && last->year == FIRST_YEAR);
  assert(pop_front(&deque) && pop_back(&deque));

  for (int i = 0; i < HOUSE_COUNT; ++i) {
    house.year = FIRST_YEAR + i;
    assert(push_front(&deque, house));
  }
  assert(get_size(&deque) == HOUSE_COUNT);
  assert(!get_house(&deque, HOUSE_COUNT));
  assert(insert_house(&deque, 1, house));
  assert(get_house(&deque, 1)->year == house.year);
  assert(remove_house(&deque, 1));
  assert(insert_house(&deque, 0, house));
  assert(remove_house(&deque, 0));
  House *array = deque_to_array(&deque);
  assert(array);
  clear_deque(&deque);
  assert(array_to_deque(&deque, array, HOUSE_COUNT));
  free(array);
  for (int i = 0; i < HOUSE_COUNT; ++i) {
    assert(get_house(&deque, i)->year == FIRST_YEAR + HOUSE_COUNT - i - 1);
  }
  assert(array_to_deque(&deque, NULL, 0));
  assert(!get_size(&deque));
  clear_deque(&deque);
}

static int compare_flats(const House *a, const House *b) {
  return a->flats_count - b->flats_count;
}

static void check_sort(House array[], size_t size, Comparator compare) {
  Deque deque;
  init_deque(&deque);
  for (int algorithm = GNOME; algorithm <= PATIENCE; ++algorithm) {
    assert(array_to_deque(&deque, array, size));
    if (algorithm == GNOME) gnome_sort(&deque, compare);
    if (algorithm == QUICK) quick_sort(&deque, compare);
    if (algorithm == PATIENCE) assert(patience_sort(&deque, compare));
    assert(get_size(&deque) == size);
    bool found[HOUSE_COUNT] = {false};
    for (size_t i = 0; i < size; ++i) {
      House *house = get_house(&deque, i);
      if (i) assert(compare(get_house(&deque, i - 1), house) <= 0);
      int index = house->flats_count - 1;
      assert(index >= 0 && (size_t)index < size);
      assert(!found[index] && array[index].year == house->year);
      found[index] = true;
    }
  }
  clear_deque(&deque);
}

static void test_sort(void) {
  House array[HOUSE_COUNT];
  for (int i = 0; i < HOUSE_COUNT; ++i) {
    array[i] = generate_house();
    array[i].flats_count = i + 1;
  }
  check_sort(array, 0, compare_year_asc);
  check_sort(array, 1, compare_year_desc);
  check_sort(array, HOUSE_COUNT, compare_year_asc);
  check_sort(array, HOUSE_COUNT, compare_year_desc);
  check_sort(array, HOUSE_COUNT, compare_flats);
  for (int i = 0; i < HOUSE_COUNT; ++i) {
    array[i].year = FIRST_YEAR + i;
  }
  check_sort(array, HOUSE_COUNT, compare_year_desc);
  for (int i = 0; i < HOUSE_COUNT; ++i) {
    array[i].year = FIRST_YEAR;
  }
  check_sort(array, HOUSE_COUNT, compare_year_asc);
}

static void test_arguments(void) {
  Arguments args;
  char *generate[] = {"lab3", "-g", "15"};
  assert(read_arguments(3, generate, &args));
  assert(args.mode == GENERATE && args.houses_count == 15);
  assert(!read_arguments(2, generate, &args));
  char *sort[] = {"lab3", "--sort", "--algorithm=quick", "--type=desc"};
  assert(read_arguments(4, sort, &args));
  assert(args.mode == SORT && args.algorithm == QUICK && args.descending);
  char *print[] = {"lab3", "-P", "--in=a.csv", "-o", "b.txt"};
  assert(read_arguments(5, print, &args));
  assert(args.mode == PRINT && !strcmp(args.input_file, "a.csv"));
  assert(!strcmp(args.output_file, "b.txt"));
  char *wrong[] = {"lab3", "-s", "-P"};
  assert(!read_arguments(3, wrong, &args));
}

static void test_io(void) {
  Deque deque;
  init_deque(&deque);
  char line[LINE_SIZE];
  FILE *file = tmpfile();
  assert(file);
  fputs(CSV_HEADER ENDL TEST_CSV, file);
  rewind(file);
  assert(read_csv(file, &deque));
  assert(get_size(&deque) == 1);
  assert(!strcmp(first_house(&deque)->developer, "A, \"B\""));
  fclose(file);

  file = tmpfile();
  assert(file);
  assert(write_csv(file, &deque));
  rewind(file);
  assert(fgets(line, sizeof(line), file) && !strcmp(line, TEST_CSV));
  fclose(file);

  file = tmpfile();
  assert(file);
  assert(print_table(file, &deque));
  rewind(file);
  assert(fgets(line, sizeof(line), file) && !strcmp(line, TABLE_HEADER));
  assert(fgets(line, sizeof(line), file));
  assert(strlen(line) == strlen(TABLE_HEADER));
  assert(strstr(line, YES) && strstr(line, NO) && strstr(line, "53.20"));
  fclose(file);
  clear_deque(&deque);

  file = tmpfile();
  assert(file);
  fputs(INVALID_CSV, file);
  rewind(file);
  assert(!read_csv(file, &deque));
  clear_deque(&deque);
  fclose(file);
}

int main(void) {
  test_structure();
  test_deque();
  test_sort();
  test_arguments();
  test_io();
  puts("All unit tests passed");
  return 0;
}
