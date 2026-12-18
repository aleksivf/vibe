#include "io.h"
#include <string.h>

static void write_name(FILE *output, const char name[]) {
  bool quoted = strchr(name, CSV_SEPARATOR) || strchr(name, QUOTE);
  if (quoted) fputc(QUOTE, output);
  for (int i = 0; name[i]; ++i) {
    if (name[i] == QUOTE) fputc(QUOTE, output);
    fputc(name[i], output);
  }
  if (quoted) fputc(QUOTE, output);
}

bool write_csv(FILE *output, const Deque *deque) {
  for (size_t i = 0; i < get_size(deque); ++i) {
    House *house = get_house(deque, i);
    write_name(output, house->developer);
    fputc(CSV_SEPARATOR, output);
    write_name(output, house->district);
    if (fprintf(output, CSV_FORMAT, (int)house->type, house->year,
                house->lift, house->chute, house->flats_count,
                house->floors_count, house->average_area) < 0) {
      return false;
    }
  }
  return !ferror(output);
}

// В UTF-8 у русской буквы два байта, но в таблице она занимает одно место.
static void print_name(FILE *output, const char name[]) {
  int length = 0;
  int i = 0;
  while (name[i] && length < NAME_WIDTH) {
    fputc(name[i++], output);
    while (((unsigned char)name[i] & UTF8_MASK) == UTF8_CONTINUATION) {
      fputc(name[i++], output);
    }
    ++length;
  }
  while (length < NAME_WIDTH) {
    fputc(SPACE, output);
    ++length;
  }
}

bool print_table(FILE *output, const Deque *deque) {
  const char *types[] = {HOUSE_TYPES};
  if (fputs(TABLE_HEADER, output) == EOF) {
    return false;
  }
  for (size_t i = 0; i < get_size(deque); ++i) {
    House *house = get_house(deque, i);
    print_name(output, house->developer);
    fputc(SPACE, output);
    print_name(output, house->district);
    if (fprintf(output, TABLE_FORMAT, types[house->type], house->year,
                house->lift ? YES : NO, house->chute ? YES : NO,
                house->flats_count, house->floors_count, house->average_area) < 0) {
      return false;
    }
  }
  return !ferror(output);
}
