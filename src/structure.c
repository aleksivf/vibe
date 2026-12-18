#include "structure.h"
#include <stdlib.h>
#include <string.h>

static int random_number(int min, int max) {
  return min + rand() % (max - min + 1);
}

House generate_house(void) {
  static const char developers[][MAX_LETTERS_COUNT] = {DEVELOPER_NAMES};
  static const char districts[][MAX_LETTERS_COUNT] = {DISTRICT_NAMES};
  int developers_count = sizeof(developers) / sizeof(developers[0]);
  int districts_count = sizeof(districts) / sizeof(districts[0]);
  House house = {0};

  strcpy(house.developer, developers[rand() % developers_count]);
  strcpy(house.district, districts[rand() % districts_count]);
  house.type = rand() % TYPES_COUNT;
  house.year = random_number(FIRST_BUILD_YEAR, LAST_BUILD_YEAR);
  house.floors_count = random_number(MIN_FLOORS_COUNT, MAX_FLOORS_COUNT);
  house.lift = house.floors_count >= LIFT_FROM_FLOOR;
  house.chute = random_number(false, true);

  int entrances_count = random_number(MIN_ENTRANCES_COUNT, MAX_ENTRANCES_COUNT);
  int flats = random_number(MIN_FLATS_PER_FLOOR, MAX_FLATS_PER_FLOOR);
  house.flats_count = entrances_count * flats * house.floors_count;
  house.average_area = random_number(MIN_AREA, MAX_AREA) / AREA_DIVISOR;
  return house;
}

int compare_year_asc(const House *first, const House *second) {
  if (first->year < second->year) {
    return -1;
  }
  if (first->year > second->year) {
    return 1;
  }
  return 0;
}

int compare_year_desc(const House *first, const House *second) {
  return compare_year_asc(second, first);
}
