#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "lists.h"

/**
 * get_dnodeint_at_index - Gets the node in the list starting at head that is
 * index elements down
 * @head: The address of the first element in the list
 * @index: The number of elements to go down the list to find the node to
 * return
 * Return: The address of the node that is index elements down the list
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	dlistint_t *head_cpy;
	unsigned int i;

	head_cpy = head;
	i = 0;
	while (i < index)
	{
		if (head_cpy == NULL)
			return (NULL);
		head_cpy = head_cpy->next;
		i++;
	}
	return (head_cpy);
}
