#include <stddef.h>
#include <stdio.h>
#include <stdbool.h>
#include "lists.h"

/**
 * list_len - Returns the number of elements in a linked list
 * @h: The first element of the linked list
 * Return: The number of elements in the linked list
 */
size_t list_len(const list_t *h)
{
	list_t current;
	size_t count;
	bool searching;

	count = 0;
	if (h == NULL)
	{
		return (count);
	}
	searching = true;
	current = *h;
	while (searching)
	{
		count++;
		if (current.next != NULL)
		{
			current = *(current.next);
		}
		else
		{
			searching = false;
		}
	}
	return (count);
}
