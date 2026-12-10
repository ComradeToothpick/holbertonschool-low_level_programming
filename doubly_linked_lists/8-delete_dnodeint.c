#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "lists.h"

/**
 * delete_dnodeint_at_index - Gets the node in the list starting at head that
 * is index elements down and deletes it
 * @head: The address of the first element in the list
 * @index: The number of elements to go down the list to find the node to
 * delete
 * Return: 1 on success, -1 on fail
 */
int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
	dlistint_t *head_cpy, *prev_cpy;
	unsigned int i;

	head_cpy = *head;
	prev_cpy = NULL;
	i = 0;
	while (i < index)
	{
		if (head_cpy == NULL)
			return (-1);
		prev_cpy = head_cpy;
		head_cpy = head_cpy->next;
		i++;
	}
	if (head_cpy == NULL)
		return (-1);
	if (head_cpy->next != NULL)
		head_cpy->next->prev = prev_cpy;
	if (prev_cpy != NULL)
		prev_cpy->next = head_cpy->next;
	if (i == 0)
		*head = head_cpy->next;
	free(head_cpy);
	return (1);
}
