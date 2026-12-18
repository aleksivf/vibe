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
int compare_year_asc(const House *first, const House *second);
int compare_year_desc(const House *first, const House *second);
