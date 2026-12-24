#include "structure.h"
#include <stdlib.h>
#include <string.h>

static int range_random(int min, int max) {
  return min + rand() % (max - min + 1);
}

House generate_house(void) {
  static const char developers[][MAX_LETTERS_COUNT] = {DEVELOPER_NAMES};
  static const char districts[][MAX_LETTERS_COUNT] = {DISTRICT_NAMES};
  int developers_count = sizeof(developers) / sizeof(developers[0]);
  int districts_count = sizeof(districts) / sizeof(districts[0]);
  House house = {0};

  strncpy(house.developer, developers[rand() % developers_count], MAX_LETTERS_COUNT);
  strncpy(house.district, districts[rand() % districts_count], MAX_LETTERS_COUNT);
  house.type = rand() % TYPES_COUNT;
  house.year = range_random(FIRST_BUILD_YEAR, LAST_BUILD_YEAR);
  house.floors_count = range_random(MIN_FLOORS_COUNT, MAX_FLOORS_COUNT);
  house.lift = house.floors_count >= LIFT_FROM_FLOOR;
  house.chute = range_random(false, true);

  int entrances_count = range_random(MIN_ENTRANCES_COUNT, MAX_ENTRANCES_COUNT);
  int flats_per_floor = range_random(MIN_FLATS_PER_FLOOR, MAX_FLATS_PER_FLOOR);
  house.flats_count = entrances_count * flats_per_floor * house.floors_count;
  house.average_area = range_random(MIN_AREA, MAX_AREA) / AREA_DIVISOR;
  return house;
}

int compare_developer_asc(const House *first, const House *second) {
  return strcmp(first->developer, second->developer);
}

int compare_district_asc(const House *first, const House *second) {
  return strcmp(first->district, second->district);
}

int compare_type_asc(const House *first, const House *second) {
  return (first->type - second->type);
}

int compare_year_asc(const House *first, const House *second) {
  return (first->year - second->year);
}

int compare_lift_asc(const House *first, const House *second) {
  return (first->lift - second->lift);
}

int compare_chute_asc(const House *first, const House *second) {
  return (first->chute - second->chute);
}

int compare_flats_count_asc(const House *first, const House *second) {
  return (first->flats_count - second->flats_count);
}

int compare_floors_count_asc(const House *first, const House *second) {
  return (first->floors_count - second->floors_count);
}

int compare_average_area_asc(const House *first, const House *second) {
  double eps = 1e-6;
  if (first->average_area - second->average_area > eps) return 1;
  else if (first->average_area - second->average_area < -eps) return -1;
  else return 0;
}




int compare_developer_desc(const House *first, const House *second) {
  return compare_developer_asc(second, first);
}

int compare_district_desc(const House *first, const House *second) {
  return compare_district_asc(second, first);
}

int compare_type_desc(const House *first, const House *second) {
  return compare_type_asc(second, first);
}

int compare_year_desc(const House *first, const House *second) {
  return compare_year_asc(second, first);
}

int compare_lift_desc(const House *first, const House *second) {
  return compare_lift_asc(second, first);
}

int compare_chute_desc(const House *first, const House *second) {
  return compare_chute_asc(second, first);
}

int compare_flats_count_desc(const House *first, const House *second) {
  return compare_flats_count_asc(second, first);
}

int compare_floors_count_desc(const House *first, const House *second) {
  return compare_floors_count_asc(second, first);
}

int compare_average_area_desc(const House *first, const House *second) {
  return compare_average_area_asc(second, first);
}
































