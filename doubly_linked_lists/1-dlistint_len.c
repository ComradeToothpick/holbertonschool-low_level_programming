#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "lists.h"

/**
 * dlistint_len - returns the number of elements in a dlistint_t list
 * @h: The memory address of the head of the list to print
 * Return: The number of nodes
 */
size_t dlistint_len(const dlistint_t *h)
{
	size_t count;

	if (h == NULL)
	{
		return (0);
	}
	count = 0;
	while (h->prev != NULL || count == 0)
	{
		count++;
		if (h->next == NULL)
		{
			return (count);
		}
		h = h->next;
	}
	return (count);
}
