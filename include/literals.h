#pragma once

#define MAX_LETTERS_COUNT 64
#define MIN_YEAR 1000
#define MAX_YEAR 9999
#define YEAR_LENGTH 4
#define MIN_TABLE_AREA 0.01
#define ENDL "\n"
#define START_CAPACITY 8
#define GROWTH_FACTOR 2

#define DEVELOPER_NAMES "PIK", "LSR", "A101", "Donstroy", "MR Group"
#define DISTRICT_NAMES "Mitino", "Arbat", "Sokol", "Ramenki", "Yasenevo"
#define FIRST_BUILD_YEAR 2005
#define LAST_BUILD_YEAR 2026
#define MIN_FLOORS_COUNT 5
#define MAX_FLOORS_COUNT 20
#define MIN_ENTRANCES_COUNT 1
#define MAX_ENTRANCES_COUNT 5
#define MIN_FLATS_PER_FLOOR 2
#define MAX_FLATS_PER_FLOOR 6
#define LIFT_FROM_FLOOR 6
#define MIN_AREA 2500
#define MAX_AREA 12000
#define AREA_DIVISOR 100.0

#define GENERATE_FLAG "-g"
#define GENERATE_LONG "--generate"
#define SORT_FLAG "-s"
#define SORT_LONG "--sort"
#define PRINT_FLAG "-P"
#define PRINT_LONG "--print"
#define INPUT_FLAG "-i"
#define INPUT_LONG "--in"
#define OUTPUT_FLAG "-o"
#define OUTPUT_LONG "--out"
#define ORDER_FLAG "-t"
#define ORDER_LONG "--type"
#define ALGORITHM_FLAG "-a"
#define ALGORITHM_LONG "--algorithm"
#define ASCENDING "asc"
#define DESCENDING "desc"
#define ASCENDING_SHORT "A"
#define DESCENDING_SHORT "D"
#define GNOME_NAME "gnome"
#define QUICK_NAME "quick"
#define PATIENCE_NAME "patience"
#define NUMERAL_SYSTEM_BASE 10
#define VALUE_SEPARATOR '='

#define LINE_SIZE 1024
#define FILE_NAME_SIZE 1024
#define CSV_SEPARATOR ','
#define QUOTE '"'
#define LINE_ENDS "\r\n"
#define CSV_HEADER "developer,district,type,year,lift,chute,flats,floors,area"
#define CSV_FORMAT ",%d,%d,%d,%d,%d,%d,%.2f" ENDL
#define MAX_TABLE_AREA 9999999.99
#define NAME_WIDTH 22
#define TABLE_HEADER "Developer              District               " \
  "Type       Year Lift  Chute      Flats     Floors       Area" ENDL
#define TABLE_FORMAT " %-10s %4d %-5s %-5s %10d %10d %10.2f" ENDL
#define HOUSE_TYPES "Panel", "Brick", "Monolith"
#define YES "YES"
#define NO "NO"
#define SPACE ' '
#define UTF8_MASK 0xC0
#define UTF8_CONTINUATION 0x80

#define READ_MODE "r"
#define WRITE_MODE "w"
#define USAGE "lab3 -g N [-o output.csv]" ENDL \
  "lab3 -s [-a gnome|quick|patience] [-t A|D] [-i input.csv] [-o output.csv]" ENDL \
  "lab3 -P [-i input.csv] [-o output.txt]" ENDL
#define ERROR_FILE_NAME "Не удалось прочитать имя файла." ENDL
#define ERROR_INPUT_FILE "Не удалось открыть входной файл." ENDL
#define ERROR_INPUT "Ошибка чтения CSV. Проверьте поля и формат данных." ENDL
#define ERROR_OUTPUT "Не удалось записать результат." ENDL
#define ERROR_MEMORY "Не удалось выделить память." ENDL
