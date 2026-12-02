#ifndef GENERIC_LIST_H
#define GENERIC_LIST_H

#include <stdio.h>
#include <stdlib.h>

typedef struct generic_node_s {
	void *data;
	struct generic_node_s *next;
} generic_node_t;

typedef struct generic_list_s {
	generic_node_t *head;
	void (*print_item)(void *data);
} generic_list_t;

void add_generic_node(generic_node_t **head, void *data);
void print_generic_list(generic_list_t *list);

#endif
