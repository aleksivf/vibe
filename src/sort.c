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
    // Дом уже на месте. Возвращаемся к первому непроверенному.
    i = next;
    ++next;
  }
}

static void sort_part(Deque *deque, ptrdiff_t left, ptrdiff_t right, Comparator compare) {
  while (left < right) {
    ptrdiff_t i = left;
    ptrdiff_t j = right;
    ptrdiff_t middle = left + (right - left) / 2;
    House pivot = *get_house(deque, middle);

    while (i <= j) {
      while (compare(get_house(deque, i), &pivot) < 0) {
        ++i;
      }
      while (compare(get_house(deque, j), &pivot) > 0) {
        --j;
      }
      if (i <= j) {
        swap_houses(get_house(deque, i), get_house(deque, j));
        ++i;
        --j;
      }
    }
    // Для меньшей части вызываем функцию, большую разбираем в цикле.
    if (j - left < right - i) {
      sort_part(deque, left, j, compare);
      left = i;
    } else {
      sort_part(deque, i, right, compare);
      right = j;
    }
  }
}

void quick_sort(Deque *deque, Comparator compare) {
  sort_part(deque, 0, (ptrdiff_t)get_size(deque) - 1, compare);
}
