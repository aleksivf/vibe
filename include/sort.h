#pragma once

#include "deque.h"

typedef int (*Comparator)(const House *, const House *);

void gnome_sort(Deque *deque, Comparator compare);
void quick_sort(Deque *deque, Comparator compare);
bool patience_sort(Deque *deque, Comparator compare);
