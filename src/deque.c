#include "deque.h"
#include <stdint.h>
#include <stdlib.h>

typedef struct Node {
  struct Node *prev;
  struct Node *next;
  House house;
} Node;

typedef struct Deque {
  Node *head;
  Node *tail;
  size_t size;
} Deque;

Deque *create_deque() {
  Deque *deque = malloc(sizeof(Deque));
  if (deque) init_deque(deque);
  else return NULL;
  return deque;
}

void init_deque(Deque *deque) {
  deque->head = NULL;
  deque->tail = NULL;
  deque->size = 0;
}

void clear_deque(Deque *deque) {
    if (!deque) return;
    Node *cur = deque->head;
    while (cur) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    deque->head = NULL;
    deque->tail = NULL;
    deque->size = 0;
}

size_t get_size(const Deque *deque) {
  return deque->size;
}

static Node *get_node(const Deque *deque, size_t index) {
  if (index >= deque->size) {
    return NULL;
  }
  Node *cur = deque->head;
  for (size_t i = 0; i < index; ++i) {
    cur = cur->next;
  }
  return cur;
}

House *get_house(const Deque *deque, size_t index) {
  return &get_node(deque, index)->house;
}

House *first_house(const Deque *deque) {
  if (!deque->size) {
    return NULL;
  }
  return &(deque->head)->house;
}

House *last_house(const Deque *deque) {
  if (!deque->size) {
    return NULL;
  }
  return &(deque->tail)->house;
}

bool push_back(Deque *deque, House house) {
    Node *house_n = malloc(sizeof(Node));
    if (!house_n) return false;

    house_n->house = house;
    house_n->next = NULL;
    house_n->prev = deque->tail;

    if (deque->tail == NULL) {
        deque->head = house_n;
    } else {
        deque->tail->next = house_n;
    }
    deque->tail = house_n;
    ++deque->size;
    return true;
}

bool push_front(Deque *deque, House house) {
    Node *house_n = malloc(sizeof(Node));
    if (!house_n) return false;

    house_n->house = house;
    house_n->prev = NULL;
    house_n->next = deque->head;

    if (deque->head == NULL) {
        deque->tail = house_n;
    } else {
        deque->head->prev = house_n;
    }
    deque->head = house_n;
    ++deque->size;
    return true;
}

bool pop_front(Deque *deque) {
    if (!deque->size) {
        return false;
    }
    Node *cur = deque->head;
    deque->head = cur->next;
    if (deque->head != NULL) {
        deque->head->prev = NULL;
    } else {
        deque->tail = NULL;
    }
    free(cur);
    --deque->size;
    return true;
}

bool pop_back(Deque *deque) {
    if (!deque->size) {
        return false;
    }
    Node *cur = deque->tail;
    deque->tail = cur->prev;

    if (deque->tail != NULL) {
        deque->tail->next = NULL;
    } else {
        deque->head = NULL;
    }
    free(cur);
    --deque->size;
    return true;
}

void swap_houses(House *first, House *second) {
  House temp = *first;
  *first = *second;
  *second = temp;
}

bool insert_house(Deque *deque, size_t index, House house) {
  if (index > deque->size || !push_front(deque, house)) {
    return false;
  }
  Node *cur = deque->head;
  for (size_t i = 0;
     i < index
     ; ++i, swap_houses(&cur->house, &cur->next->house), cur = cur->next);
  return true;
}

bool remove_house(Deque *deque, size_t index) {
    if (index >= deque->size) {
        return false;
    }
    if (!index) {
        return pop_front(deque);
    }
    Node *cur = get_node(deque, index);
    cur->prev->next = cur->next;
    if (cur->next != NULL) {
        cur->next->prev = cur->prev;
    } else {
        deque->tail = cur->prev;
    }
    free(cur);
    --deque->size;
    return true;
}

bool array_to_deque(Deque *deque, const House array[], size_t size) {
    if (!array && size) return false;
    clear_deque(deque);
    for (size_t i = 0; i < size; ++i) {
        if (!push_back(deque, array[i])) return false;
    }
    return true;
}

House *deque_to_array(const Deque *deque) {
    if (!deque->size) return NULL;
    House *array = malloc(deque->size * sizeof(House));
    if (!array) return NULL;
    for (size_t i = 0; i < deque->size; ++i) {
        array[i] = *get_house(deque, i);
    }
    return array;
}

House *next_house(const Deque *deque, const House *house) {
    Node *cur = deque->head;
    while (cur && &cur->house != house) cur = cur->next;
    if (!cur || !cur->next) return NULL;
    return &cur->next->house;
}

House *previous_house(const Deque *deque, const House *house) {
    Node *cur = deque->head;
    while (cur && &cur->house != house) cur = cur->next;
    if (!cur || !cur->prev) return NULL;
    return &cur->prev->house;
}