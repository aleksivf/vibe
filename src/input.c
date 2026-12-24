#include "io.h"
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

// Кавычки внутри названия в CSV записываются дважды.
static char *read_name(char *text, char name[]) {
  bool quoted = *text == QUOTE;
  if (quoted) {
    ++text;
  }
  int length = 0;
  while (*text) {
    if (*text == QUOTE) {
      if (!quoted) {
        return NULL;
      }
      ++text;
      if (*text != QUOTE) {
        quoted = false;
        break;
      }
    } else if (*text == CSV_SEPARATOR && !quoted) {
      break;
    }
    if (length == MAX_LETTERS_COUNT - 1) {
      return NULL;
    }
    name[length++] = *text++;
  }
  if (!length || quoted || *text != CSV_SEPARATOR) {
    return NULL;
  }
  name[length] = '\0';
  return text + 1;
}

static char *read_number(char *text, int *number, int min, int max) {
  int value = 0;

  if (*text == CSV_SEPARATOR) {
    return NULL;
  }

  while (*text && *text != CSV_SEPARATOR) {
    if (*text < '0' || *text > '9') {
      return NULL;
    }

    int digit = *text - '0';
    if (value > (INT_MAX - digit) / NUMERAL_SYSTEM_BASE) {
      return NULL;
    }

    value = value * NUMERAL_SYSTEM_BASE + digit;
    ++text;
  }

  if (*text != CSV_SEPARATOR || value < min || value > max) {
    return NULL;
  }

  *number = value;
  return text + 1;
}

static bool read_house(char line[], House *house) {
  int type, lift, chute;
  char *text = read_name(line, house->developer);
  if (!text) return false;
  text = read_name(text, house->district);
  if (!text) return false;
  text = read_number(text, &type, PANEL, TYPES_COUNT - 1);
  if (!text || *text < '1' || *text > '9') return false;
  char *year = text;
  text = read_number(text, &house->year, MIN_YEAR, MAX_YEAR);
  if (!text || text - year != YEAR_LENGTH + 1) return false;
  text = read_number(text, &lift, false, true);
  if (!text) return false;
  text = read_number(text, &chute, false, true);
  if (!text) return false;
  text = read_number(text, &house->flats_count, 1, INT_MAX);
  if (!text) return false;
  text = read_number(text, &house->floors_count, 1, INT_MAX);
  if (!text) return false;

  char *end;
  double area = strtod(text, &end);
  if (text == end || *end || !isfinite(area) ||
      area < MIN_TABLE_AREA || area > MAX_TABLE_AREA) {
    return false;
  }
  house->type = type;
  house->lift = lift;
  house->chute = chute;
  house->average_area = area;
  return true;
}

bool read_csv(FILE *input, Deque *deque) {
  char line[LINE_SIZE];
  int length = 0;
  bool first = true;
  int symbol = 0;

  while (symbol != EOF) {
    symbol = fgetc(input);

    if (symbol == '\r') continue;

    if (symbol != '\n' && symbol != EOF) {
      if (length == LINE_SIZE - 1) {
        return false;
      }
      line[length++] = symbol;
      continue;
    }

    if (!length) continue;

    line[length] = '\0';
    length = 0;

    if (first && !strcmp(line, CSV_HEADER)) {
      first = false;
      continue;
    }

    first = false;
    House house = {0};
    if (!read_house(line, &house) || !push_back(deque, house)) {
      return false;
    }
  }
  return true;
}
