#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "lists.h"

/**
 * print_dlistint - prints all of the elements of a dlistint_t list
 * @h: The memory address of the head of the list to print
 * Return: The number of nodes
 */
size_t print_dlistint(const dlistint_t *h)
{
	size_t count;

	if (h == NULL)
	{
		return (0);
	}
	count = 0;
	while (h->prev != NULL || count == 0)
	{
		printf("%d\n", h->n);
		count++;
		if (h->next == NULL)
		{
			return (count);
		}
		h = h->next;
	}
	return (count);
}
