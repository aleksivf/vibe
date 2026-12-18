#include "arguments.h"
#include "literals.h"
#include <stdint.h>
#include <string.h>

static bool read_count(const char *text, size_t *count) {
  size_t number = 0;
  for (size_t i = 0; text[i]; ++i) {
    if (text[i] < '0' || text[i] > '9') {
      return false;
    }
    size_t digit = text[i] - '0';
    if (number > (SIZE_MAX - digit) / NUMERAL_SYSTEM_BASE) {
      return false;
    }
    number = number * NUMERAL_SYSTEM_BASE + digit;
  }
  *count = number;
  return true;
}

static bool is_flag(const char *arg, const char *short_name, const char *long_name) {
  size_t length = strlen(long_name);
  return !strcmp(arg, short_name) ||
         (!strncmp(arg, long_name, length) &&
          (!arg[length] || arg[length] == VALUE_SEPARATOR));
}

bool read_arguments(int argc, char *argv[], Arguments *arguments) {
  Arguments result = {0};
  bool order_set = false;
  bool algorithm_set = false;

  for (int i = 1; i < argc; ++i) {
    const char *arg = argv[i];
    bool sort = !strcmp(arg, SORT_FLAG) || !strcmp(arg, SORT_LONG);
    bool print = !strcmp(arg, PRINT_FLAG) || !strcmp(arg, PRINT_LONG);
    if (sort || print) {
      if (result.mode != NO_MODE) {
        return false;
      }
      result.mode = sort ? SORT : PRINT;
      continue;
    }

    // Значение стоит либо за знаком '=', либо следующим аргументом.
    const char *value = strchr(arg, VALUE_SEPARATOR);
    if (value) {
      ++value;
    } else if (i + 1 < argc) {
      value = argv[++i];
    }
    if (!value || !value[0] || value[0] == '-') {
      return false;
    }

    if (is_flag(arg, GENERATE_FLAG, GENERATE_LONG)) {
      if (result.mode != NO_MODE || !read_count(value, &result.houses_count)) {
        return false;
      }
      result.mode = GENERATE;
    } else if (is_flag(arg, INPUT_FLAG, INPUT_LONG) && !result.input_file) {
      result.input_file = value;
    } else if (is_flag(arg, OUTPUT_FLAG, OUTPUT_LONG) && !result.output_file) {
      result.output_file = value;
    } else if (is_flag(arg, ORDER_FLAG, ORDER_LONG) && !order_set) {
      order_set = true;
      if (!strcmp(value, DESCENDING) || !strcmp(value, DESCENDING_SHORT)) {
        result.descending = true;
      } else if (strcmp(value, ASCENDING) && strcmp(value, ASCENDING_SHORT)) {
        return false;
      }
    } else if (is_flag(arg, ALGORITHM_FLAG, ALGORITHM_LONG) && !algorithm_set) {
      algorithm_set = true;
      if (!strcmp(value, QUICK_NAME)) {
        result.algorithm = QUICK;
      } else if (!strcmp(value, PATIENCE_NAME)) {
        result.algorithm = PATIENCE;
      } else if (strcmp(value, GNOME_NAME)) {
        return false;
      }
    } else {
      return false;
    }
  }
  if (result.mode == NO_MODE || (result.mode == GENERATE && result.input_file) ||
      (result.mode != SORT && (order_set || algorithm_set))) {
    return false;
  }
  *arguments = result;
  return true;
}
