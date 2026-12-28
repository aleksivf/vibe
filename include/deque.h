#pragma once

#include "structure.h"
#include <stddef.h>

typedef struct Deque Deque;
typedef struct Node Node;

Deque *create_deque();
void init_deque(Deque *deque);
void clear_deque(Deque *deque);
size_t get_size(const Deque *deque);
House *get_house(const Deque *deque, size_t index);
House *first_house(const Deque *deque);
House *last_house(const Deque *deque);

Node *first_node(const Deque *deque);
Node *last_node(const Deque *deque);
Node *next_node(const Node *node);
Node *previous_node(const Node *node);
House *node_house(Node *node);

bool push_front(Deque *deque, House house);
bool push_back(Deque *deque, House house);
bool insert_house(Deque *deque, size_t index, House house);
bool pop_front(Deque *deque);
bool pop_back(Deque *deque);
bool remove_house(Deque *deque, size_t index);
void swap_houses(House *first, House *second);
bool array_to_deque(Deque *deque, const House array[], size_t size);
House *deque_to_array(const Deque *deque);
