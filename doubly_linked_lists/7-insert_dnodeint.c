#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "lists.h"

/**
 * insert_dnodeint_at_index - Adds a node to the given list at the specified
 * index
 * @h: The double pointer to the start of the list
 * @idx: The index to insert the new node at
 * @n: The value stored in the new node
 * Return: The address of the new node, or NULL on fail
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *head_cpy, *prev_cpy, *new;
	unsigned int i;

	if (h == NULL)
		return (NULL);
	i = 0;
	head_cpy = *h;
	prev_cpy = NULL;
	while (i < idx && head_cpy != NULL)
	{
		prev_cpy = head_cpy;
		head_cpy = head_cpy->next;
		i++;
	}
	if (i == idx)
	{
		new = malloc(sizeof(dlistint_t));
		if (new == NULL)
			return (NULL);
		new->n = n;
		new->next = head_cpy;
		new->prev = prev_cpy;
		if (head_cpy != NULL)
			head_cpy->prev = new;
		if (prev_cpy != NULL)
			prev_cpy->next = new;
		if (i == 0)
			*h = new;
		return (new);
	}
	return (NULL);
}
