#include "sort.h"
#include <stddef.h>

void gnome_sort(Deque *deque, Comparator compare) {
    Node *current = next_node(first_node(deque));
    while (current) {
        Node *right = current;
        Node *left = previous_node(right);
        while (left && compare(node_house(left), node_house(right)) > 0) {
            swap_houses(node_house(left), node_house(right));
            right = left;
            left = previous_node(right);
        }
        current = next_node(current);
    }
}

static void quick_sort_part(Node *first, Node *last, ptrdiff_t size, Comparator compare) {
    while (size > 1) {
        Node *middle = first;
        for (ptrdiff_t k = 0; k < (size - 1) / 2; ++k) {
            middle = next_node(middle);
        }
        House pivot = *node_house(middle);

        Node *left = first;
        Node *right = last;
        ptrdiff_t i = 0;
        ptrdiff_t j = size - 1;
        while (i <= j) {
            while (compare(node_house(left), &pivot) < 0) {
                left = next_node(left);
                ++i;
            }
            while (compare(node_house(right), &pivot) > 0) {
                right = previous_node(right);
                --j;
            }
            if (i <= j) {
                swap_houses(node_house(left), node_house(right));
                left = next_node(left);
                right = previous_node(right);
                ++i;
                --j;
            }
        }

        // Рекурсивно сортируем меньшую часть, большую обрабатываем в цикле.
        if (j + 1 < size - i) {
            quick_sort_part(first, right, j + 1, compare);
            first = left;
            size -= i;
        } else {
            quick_sort_part(left, last, size - i, compare);
            last = right;
            size = j + 1;
        }
    }
}

void quick_sort(Deque *deque, Comparator compare) {
    quick_sort_part(first_node(deque), last_node(deque), (ptrdiff_t)get_size(deque), compare);
}
