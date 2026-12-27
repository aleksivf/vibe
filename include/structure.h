#pragma once

#include "literals.h"
#include <stdbool.h>

typedef enum { PANEL, BRICK, MONOLITH, TYPES_COUNT } House_type;

typedef struct {
  char developer[MAX_LETTERS_COUNT];
  char district[MAX_LETTERS_COUNT];
  House_type type;
  int year;
  bool lift;
  bool chute;
  int flats_count;
  int floors_count;
  double average_area;
} House;

House generate_house(void);
int compare_developer_asc(const House *first, const House *second);
int compare_district_asc(const House *first, const House *second);
int compare_type_asc(const House *first, const House *second);
int compare_year_asc(const House *first, const House *second);
int compare_lift_asc(const House *first, const House *second);
int compare_chute_asc(const House *first, const House *second);
int compare_flats_count_asc(const House *first, const House *second);
int compare_floors_count_asc(const House *first, const House *second);
int compare_average_area_asc(const House *first, const House *second);

int compare_developer_desc(const House *first, const House *second);
int compare_district_desc(const House *first, const House *second);
int compare_type_desc(const House *first, const House *second);
int compare_year_desc(const House *first, const House *second);
int compare_lift_desc(const House *first, const House *second);
int compare_chute_desc(const House *first, const House *second);
int compare_flats_count_desc(const House *first, const House *second);
int compare_floors_count_desc(const House *first, const House *second);
int compare_average_area_desc(const House *first, const House *second);
