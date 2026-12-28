#include "io.h"
#include <assert.h>
#include <string.h>

#define TEST_CSV "\"A, \"\"B\"\"\",Sokol,1,2000,1,0,100,10,53.20\n"

static FILE *create_file(const char *text) {
  FILE *file = tmpfile();
  assert(file);
  assert(fputs(text, file) != EOF);
  rewind(file);
  return file;
}

static void test_empty(void) {
  Deque *deque = create_deque();
  init_deque(deque);
  FILE *file = create_file("");
  assert(read_csv(file, deque));
  assert(get_size(deque) == 0);
  rewind(file);
  assert(write_csv(file, deque));
  rewind(file);
  assert(fgetc(file) == EOF);
  fclose(file);
  clear_deque(deque);
}

static void test_read_write(void) {
  Deque *deque = create_deque();
  init_deque(deque);
  FILE *file = create_file(CSV_HEADER ENDL TEST_CSV);
  assert(read_csv(file, deque));
  assert(get_size(deque) == 1);
  House *house = first_house(deque);
  assert(!strcmp(house->developer, "A, \"B\""));
  assert(!strcmp(house->district, "Sokol"));
  assert(house->type == BRICK && house->year == 2000);
  assert(house->lift && !house->chute);
  assert(house->flats_count == 100 && house->floors_count == 10);
  assert(house->average_area == 53.20);
  fclose(file);

  char line[LINE_SIZE];
  file = create_file("");
  assert(write_csv(file, deque));
  rewind(file);
  assert(fgets(line, sizeof(line), file));
  assert(!strcmp(line, TEST_CSV));
  assert(fgetc(file) == EOF);
  fclose(file);
  clear_deque(deque);
}

static void test_wrong_data(void) {
  const char *wrong[] = {
    "wrong", "A,B,0,2000,1,0,30,5,45,more", "A,B,0,024,1,0,30,5,45",
    "A,B,0,02024,1,0,30,5,45", "A,B,3,2000,1,0,30,5,45",
    "A,B,0,2000,7,0,30,5,45", "A,B,0,2000,1,0,30,-1,45",
    "A,B,0,2000,1,0,999999999999,5,45", "A,B,0,2000,1,0,30,5,nan",
    "A,B,0,2000,1,0,30,5,-12", "\"\"A,B,0,2000,1,0,30,5,45"
  };
  Deque *deque = create_deque();
  init_deque(deque);
  for (size_t i = 0; i < sizeof(wrong) / sizeof(wrong[0]); ++i) {
    FILE *file = create_file(wrong[i]);
    assert(!read_csv(file, deque));
    assert(!get_size(deque));
    fclose(file);
  }
  FILE *file = create_file("");
  for (int i = 0; i < MAX_LETTERS_COUNT; ++i) fputc('a', file);
  fputs(",B,0,2000,1,0,30,5,45\n", file);
  rewind(file);
  assert(!read_csv(file, deque));
  fclose(file);
  file = create_file("");
  for (int i = 0; i < LINE_SIZE * 2; ++i) fputc('a', file);
  rewind(file);
  assert(!read_csv(file, deque));
  fclose(file);
  clear_deque(deque);
}

static void test_table(void) {
  Deque *deque = create_deque();
  init_deque(deque);
  FILE *file = create_file(TEST_CSV "PIK,Sokol,0,2019,1,0,72,9,49.25");
  assert(read_csv(file, deque));
  assert(get_size(deque) == 2);
  fclose(file);
  file = create_file("");
  assert(print_table(file, deque));
  rewind(file);
  char line[LINE_SIZE];
  assert(fgets(line, sizeof(line), file) && !strcmp(line, TABLE_HEADER));
  assert(fgets(line, sizeof(line), file));
  assert(strlen(line) == strlen(TABLE_HEADER));
  assert(strstr(line, YES) && strstr(line, NO) && strstr(line, "53.20"));
  assert(fgets(line, sizeof(line), file) && strstr(line, "49.25"));
  fclose(file);
  clear_deque(deque);
}

int main(void) {
  test_empty();
  test_read_write();
  test_wrong_data();
  test_table();
  puts("IO tests: OK");
  return 0;
}
