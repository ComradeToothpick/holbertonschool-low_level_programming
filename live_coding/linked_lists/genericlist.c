#include "genericlist.h"

void add_generic_node(generic_node_t **head, void *data)
{
	generic_node_t *new_node;

	new_node = malloc(sizeof(generic_node_t));
	if (new_node == NULL)
	{
		printf("OOM\n");
		return;
	}
	new_node->data = data;
	new_node->next = *head;
	*head = new_node;
	// Create a new node and add it to the list
}
/*
 * typedef struct generic_list_s {
 * 	generic_node_t *head;
 * 	void (*print_item)(void *data);
 * } generic_list_t;
 */
void print_generic_list(generic_list_t *list)
{
	generic_node_t *head;

	head = list->head;
	while (head->next != NULL)
	{
		list->print_item(head->data);
		head = head->next;
	}
	list->print_item(head->data);
	// Print the whole list
}
