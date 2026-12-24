#include "sort.h"

void gnome_sort(Deque *deque, Comparator compare) {
  size_t size = get_size(deque);
  size_t i = 1;
  size_t next = i + 1;

  while (i < size) {
    House *left = get_house(deque, i - 1);
    House *right = get_house(deque, i);
    if (compare(left, right) > 0) {
      swap_houses(left, right);
      --i;
      if (i > 0) {
        continue;
      }
    }
    i = next;
    ++next;
  }
}

static void quick_sort_part(Deque *deque, ptrdiff_t left, ptrdiff_t right, Comparator compare) {
  if (left >= right) {
    return;
  }

  ptrdiff_t i = left;
  ptrdiff_t j = right;
  ptrdiff_t middle = left + (right - left) / 2;
  House pivot = *get_house(deque, middle);

  while (i <= j) {
    while (compare(get_house(deque, i), &pivot) < 0) ++i;
    while (compare(get_house(deque, j), &pivot) > 0) --j;
    if (i <= j) {
      swap_houses(get_house(deque, i), get_house(deque, j));
      ++i;
      --j;
    }
  }

  quick_sort_part(deque, left, j, compare);
  quick_sort_part(deque, i, right, compare);
}

void quick_sort(Deque *deque, Comparator compare) {
  quick_sort_part(deque, 0, (ptrdiff_t)get_size(deque) - 1, compare);
}
