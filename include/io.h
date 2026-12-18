#pragma once

#include "deque.h"
#include <stdio.h>

bool read_csv(FILE *input, Deque *deque);
bool write_csv(FILE *output, const Deque *deque);
bool print_table(FILE *output, const Deque *deque);
