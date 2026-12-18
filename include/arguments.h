#pragma once

#include <stdbool.h>
#include <stddef.h>

typedef enum { NO_MODE, GENERATE, SORT, PRINT } Mode;
typedef enum { GNOME, QUICK, PATIENCE } Algorithm;

typedef struct {
  Mode mode;
  Algorithm algorithm;
  size_t houses_count;
  bool descending;
  const char *input_file;
  const char *output_file;
} Arguments;

bool read_arguments(int argc, char *argv[], Arguments *arguments);
