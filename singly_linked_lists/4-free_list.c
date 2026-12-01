#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "lists.h"

/**
 * free_list - frees the memory of all the elements in the linked list starting
 * at head
 * @head: The memory address of the first element of the linked list
 */
void free_list(list_t *head)
{
	list_t *prev;

	if (head == NULL)
	{
		return;
	}
	while ((*head).next != NULL)
	{
		prev = head;
		head = (*prev).next;
		free((*prev).str);
		free(prev);
	}
	free((*head).str);
	free(head);
}
