#include "header.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

static bool input_data(Deque *deque, Arguments arguments) {
  FILE *input = stdin;
  char name[FILE_NAME_SIZE];
  if (arguments.mode == PRINT && !arguments.input_file) {
    if (!fgets(name, sizeof(name), stdin) ||
        (!strchr(name, '\n') && !feof(stdin))) {
      fputs(ERROR_FILE_NAME, stderr);
      return false;
    }
    name[strcspn(name, LINE_ENDS)] = '\0';
    arguments.input_file = name;
  }
  if (arguments.input_file) {
    input = fopen(arguments.input_file, READ_MODE);
    if (!input) {
      fputs(ERROR_INPUT_FILE, stderr);
      return false;
    }
  }
  bool success = read_csv(input, deque);
  if (input != stdin) {
    fclose(input);
  }
  if (!success) {
    fputs(ERROR_INPUT, stderr);
  }
  return success;
}

static bool output_data(const Deque *deque, Arguments arguments) {
  FILE *output = stdout;
  if (arguments.output_file) {
    output = fopen(arguments.output_file, WRITE_MODE);
    if (!output) {
      return false;
    }
  }
  bool success;
  if (arguments.mode == PRINT) {
    success = print_table(output, deque);
  } else {
    success = write_csv(output, deque);
  }
  if (output == stdout) {
    return fflush(output) == 0 && success;
  }
  return fclose(output) == 0 && success;
}

static bool sort_data(Deque *deque, Arguments arguments) {
  Comparator compare = compare_year_asc;
  if (arguments.descending) {
    compare = compare_year_desc;
  }
  switch (arguments.algorithm) {
    case GNOME:
      gnome_sort(deque, compare);
      break;
    case QUICK:
      quick_sort(deque, compare);
      break;
    case PATIENCE:
      return patience_sort(deque, compare);
  }
  return true;
}

int main(int argc, char *argv[]) {
  Arguments arguments;
  if (!read_arguments(argc, argv, &arguments)) {
    fputs(USAGE, stderr);
    return EXIT_FAILURE;
  }

  Deque deque;
  init_deque(&deque);
  bool success = true;
  if (arguments.mode == GENERATE) {
    srand((unsigned)time(NULL));
    for (size_t i = 0; i < arguments.houses_count; ++i) {
      if (!push_back(&deque, generate_house())) {
        fputs(ERROR_MEMORY, stderr);
        success = false;
        break;
      }
    }
  } else {
    success = input_data(&deque, arguments);
  }

  if (success && arguments.mode == SORT && !sort_data(&deque, arguments)) {
    fputs(ERROR_MEMORY, stderr);
    success = false;
  }
  if (success && !output_data(&deque, arguments)) {
    fputs(ERROR_OUTPUT, stderr);
    success = false;
  }
  clear_deque(&deque);
  return success ? EXIT_SUCCESS : EXIT_FAILURE;
}
