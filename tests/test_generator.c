#include "structure.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_names(void) {
  const char *developers[] = {DEVELOPER_NAMES};
  const char *districts[] = {DISTRICT_NAMES};
  House house = generate_house();
  bool developer_found = false;
  bool district_found = false;

  for (size_t i = 0; i < sizeof(developers) / sizeof(developers[0]); ++i) {
    if (!strcmp(house.developer, developers[i])) developer_found = true;
  }
  for (size_t i = 0; i < sizeof(districts) / sizeof(districts[0]); ++i) {
    if (!strcmp(house.district, districts[i])) district_found = true;
  }
  assert(developer_found && district_found);
}

static void test_generate_house(void) {
  House house = generate_house();
  assert(house.type < TYPES_COUNT);
  assert(house.year >= FIRST_BUILD_YEAR && house.year <= LAST_BUILD_YEAR);
  assert(house.floors_count >= MIN_FLOORS_COUNT);
  assert(house.floors_count <= MAX_FLOORS_COUNT);
  assert(house.lift == (house.floors_count >= LIFT_FROM_FLOOR));
  assert(house.average_area >= MIN_AREA / AREA_DIVISOR);
  assert(house.average_area <= MAX_AREA / AREA_DIVISOR);
  assert(house.flats_count % house.floors_count == 0);
  int flats = house.flats_count / house.floors_count;
  assert(flats >= MIN_ENTRANCES_COUNT * MIN_FLATS_PER_FLOOR);
  assert(flats <= MAX_ENTRANCES_COUNT * MAX_FLATS_PER_FLOOR);
}

int main(void) {
  for (int i = 0; i < 300; ++i) {
    test_names();
    test_generate_house();
  }
  puts("Generator tests: OK");
  return 0;
}
