#include "sort.h"
#include <stdlib.h>

typedef struct Card {
  House *house;
  struct Card *below;
} Card;

// Ищем первую стопку, на которую можно положить очередную карточку.
static size_t find_pile(Card *tops[], size_t count, House *house, Comparator compare) {
  size_t left = 0;
  size_t right = count;
  while (left < right) {
    size_t middle = left + (right - left) / 2;
    if (compare(tops[middle]->house, house) < 0) {
      left = middle + 1;
    } else {
      right = middle;
    }
  }
  return left;
}

// Вершины стопок образуют кучу. Минимальная карточка всегда в tops[0].
static void restore_heap(Card *tops[], size_t count, Comparator compare) {
  size_t parent = 0;
  size_t child = 1;
  while (child < count) {
    if (child + 1 < count &&
        compare(tops[child + 1]->house, tops[child]->house) < 0) {
      ++child;
    }
    if (compare(tops[parent]->house, tops[child]->house) <= 0) {
      break;
    }
    Card *temp = tops[parent];
    tops[parent] = tops[child];
    tops[child] = temp;
    parent = child;
    child = 2 * parent + 1;
  }
}

bool patience_sort(Deque *deque, Comparator compare) {
  size_t size = get_size(deque);
  if (size < 2) {
    return true;
  }
  Card *cards = malloc(size * sizeof(Card));
  Card **tops = calloc(size, sizeof(Card *));
  House *result = malloc(size * sizeof(House));
  if (!cards || !tops || !result) {
    free(cards);
    free(tops);
    free(result);
    return false;
  }

  size_t count = 0;
  for (size_t i = 0; i < size; ++i) {
    House *house = get_house(deque, i);
    size_t pile = find_pile(tops, count, house, compare);
    cards[i].house = house;
    cards[i].below = tops[pile];
    tops[pile] = &cards[i];
    if (pile == count) {
      ++count;
    }
  }

  for (size_t i = 0; i < size; ++i) {
    result[i] = *tops[0]->house;
    tops[0] = tops[0]->below;
    if (!tops[0]) {
      --count;
      tops[0] = tops[count];
    }
    restore_heap(tops, count, compare);
  }

  for (size_t i = 0; i < size; ++i) {
    *get_house(deque, i) = result[i];
  }
  free(result);
  free(tops);
  free(cards);
  return true;
}
