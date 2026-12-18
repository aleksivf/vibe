#include "header.h"
#include <stdlib.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define MIN_SIZE 250
#define MAX_SIZE 3000
#define STEP 250
#define REPEATS 12
#define SEED 13
#define MILLISECONDS 1000.0
#define NANOSECONDS 1000000000.0
#define RESULTS_FILE "benchmark/results.csv"
#define RESULTS_HEADER "size,trial,algorithm,ms" ENDL
#define RESULTS_FORMAT "%d,%d,%s,%.7f" ENDL

static double seconds(void) {
#ifdef _WIN32
  LARGE_INTEGER counter, frequency;
  QueryPerformanceFrequency(&frequency);
  QueryPerformanceCounter(&counter);
  return (double)counter.QuadPart / frequency.QuadPart;
#else
  struct timespec now;
  timespec_get(&now, TIME_UTC);
  return now.tv_sec + now.tv_nsec / NANOSECONDS;
#endif
}

static bool measure(FILE *file, const House array[], int size, int trial,
                    Algorithm algorithm) {
  const char *names[] = {GNOME_NAME, QUICK_NAME, PATIENCE_NAME};
  Deque deque;
  init_deque(&deque);
  if (!array_to_deque(&deque, array, size)) {
    return false;
  }

  bool success = true;
  double start = seconds();
  switch (algorithm) {
    case GNOME:
      gnome_sort(&deque, compare_year_asc);
      break;
    case QUICK:
      quick_sort(&deque, compare_year_asc);
      break;
    case PATIENCE:
      success = patience_sort(&deque, compare_year_asc);
      break;
  }
  double time_ms = (seconds() - start) * MILLISECONDS;

  for (int i = 1; i < size; ++i) {
    if (compare_year_asc(get_house(&deque, i - 1), get_house(&deque, i)) > 0) {
      success = false;
    }
  }
  clear_deque(&deque);
  return success && fprintf(file, RESULTS_FORMAT, size, trial,
                            names[algorithm], time_ms) > 0;
}

int main(void) {
  srand(SEED);
  House *array = malloc(MAX_SIZE * sizeof(House));
  if (!array) return EXIT_FAILURE;
  FILE *file = fopen(RESULTS_FILE, WRITE_MODE);
  if (!file) {
    free(array);
    return EXIT_FAILURE;
  }
  bool success = fputs(RESULTS_HEADER, file) != EOF;
  for (int size = MIN_SIZE; size <= MAX_SIZE && success; size += STEP) {
    for (int trial = 1; trial <= REPEATS && success; ++trial) {
      for (int i = 0; i < size; ++i) {
        array[i] = generate_house();
      }
      for (int method = GNOME; method <= PATIENCE && success; ++method) {
        success = measure(file, array, size, trial, method);
      }
    }
  }
  free(array);
  return fclose(file) == 0 && success ? EXIT_SUCCESS : EXIT_FAILURE;
}
