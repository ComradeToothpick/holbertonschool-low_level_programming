#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "lists.h"

/**
 * sum_dlistint - Returns the sum of all values in the list starting at head
 * @head: The address of the start of the list to sum
 * Return: The sum of the values in the list
 */
int sum_dlistint(dlistint_t *head)
{
	dlistint_t *head_cpy;
	int total;

	head_cpy = head;
	total = 0;
	while (head_cpy != NULL)
	{
		total += head_cpy->n;
		head_cpy = head_cpy->next;
	}
	return (total);
}
