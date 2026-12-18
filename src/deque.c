#include "deque.h"
#include <stdint.h>
#include <stdlib.h>

void init_deque(Deque *deque) {
  deque->houses_array = NULL;
  deque->start = 0;
  deque->size = 0;
  deque->capacity = 0;
}

void clear_deque(Deque *deque) {
  free(deque->houses_array);
  init_deque(deque);
}

size_t get_size(const Deque *deque) {
  return deque->size;
}

static size_t position(const Deque *deque, size_t index) {
  // После последней ячейки массива снова идёт нулевая.
  return (deque->start + index) % deque->capacity;
}

House *get_house(const Deque *deque, size_t index) {
  if (index >= deque->size) {
    return NULL;
  }
  return &deque->houses_array[position(deque, index)];
}

House *first_house(const Deque *deque) {
  return get_house(deque, 0);
}

House *last_house(const Deque *deque) {
  if (!deque->size) {
    return NULL;
  }
  return get_house(deque, deque->size - 1);
}

House *next_house(const Deque *deque, House *house) {
  if (!house || house == last_house(deque)) {
    return NULL;
  }
  if (house == &deque->houses_array[deque->capacity - 1]) {
    return deque->houses_array;
  }
  return house + 1;
}

House *previous_house(const Deque *deque, House *house) {
  if (!house || house == first_house(deque)) {
    return NULL;
  }
  if (house == deque->houses_array) {
    return &deque->houses_array[deque->capacity - 1];
  }
  return house - 1;
}

static bool make_place(Deque *deque) {
  if (deque->size < deque->capacity) {
    return true;
  }
  if (deque->capacity > SIZE_MAX / sizeof(House) / GROWTH_FACTOR) {
    return false;
  }
  size_t capacity = START_CAPACITY;
  if (deque->capacity) {
    capacity = deque->capacity * GROWTH_FACTOR;
  }
  House *array = malloc(capacity * sizeof(House));
  if (!array) {
    return false;
  }
  for (size_t i = 0; i < deque->size; ++i) {
    array[i] = deque->houses_array[position(deque, i)];
  }
  free(deque->houses_array);
  deque->houses_array = array;
  deque->capacity = capacity;
  deque->start = 0;
  return true;
}

bool push_back(Deque *deque, House house) {
  if (!make_place(deque)) {
    return false;
  }
  deque->houses_array[position(deque, deque->size)] = house;
  ++deque->size;
  return true;
}

bool push_front(Deque *deque, House house) {
  if (!make_place(deque)) {
    return false;
  }
  if (!deque->start) {
    deque->start = deque->capacity;
  }
  --deque->start;
  ++deque->size;
  deque->houses_array[deque->start] = house;
  return true;
}

bool pop_front(Deque *deque) {
  if (!deque->size) {
    return false;
  }
  deque->start = (deque->start + 1) % deque->capacity;
  --deque->size;
  return true;
}

bool pop_back(Deque *deque) {
  if (!deque->size) {
    return false;
  }
  --deque->size;
  return true;
}

void swap_houses(House *first, House *second) {
  House temp = *first;
  *first = *second;
  *second = temp;
}

bool insert_house(Deque *deque, size_t index, House house) {
  if (!index) {
    return push_front(deque, house);
  }
  if (index > deque->size || !push_back(deque, house)) {
    return false;
  }
  for (size_t i = deque->size - 1; i > index; --i) {
    deque->houses_array[position(deque, i)] = deque->houses_array[position(deque, i - 1)];
  }
  deque->houses_array[position(deque, index)] = house;
  return true;
}

bool remove_house(Deque *deque, size_t index) {
  if (index >= deque->size) {
    return false;
  }
  if (!index) {
    return pop_front(deque);
  }
  for (size_t i = index; i + 1 < deque->size; ++i) {
    deque->houses_array[position(deque, i)] = deque->houses_array[position(deque, i + 1)];
  }
  return pop_back(deque);
}

bool array_to_deque(Deque *deque, const House array[], size_t size) {
  Deque temp;
  init_deque(&temp);
  if (!array && size) {
    return false;
  }
  for (size_t i = 0; i < size; ++i) {
    if (!push_back(&temp, array[i])) {
      clear_deque(&temp);
      return false;
    }
  }
  clear_deque(deque);
  *deque = temp;
  return true;
}

House *deque_to_array(const Deque *deque) {
  if (!deque->size) {
    return NULL;
  }
  House *array = malloc(deque->size * sizeof(House));
  if (!array) {
    return NULL;
  }
  for (size_t i = 0; i < deque->size; ++i) {
    array[i] = *get_house(deque, i);
  }
  return array;
}
