#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "lists.h"

/**
 * free_dlistint - Frees the memory allocated to all the nodes in a dlistint
 * @head: The pointer to the start of the list to be freed
 */
void free_dlistint(dlistint_t *head)
{
	dlistint_t *head_cpy1, *head_cpy2;

	head_cpy1 = head;
	while (head_cpy1 != NULL)
	{
		head_cpy2 = head_cpy1->next;
		free(head_cpy1);
		head_cpy1 = head_cpy2;
	}
}
