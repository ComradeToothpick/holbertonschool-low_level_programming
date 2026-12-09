#include <stddef.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "lists.h"

/**
 * add_dnodeint_end - Adds a new node at the end of a dlistint_t list
 * @head: double pointer to the head of the list to add to
 * @n: the value to store in the new node
 * Return: The address of the new node, or NULL on failure
 */
dlistint_t *add_dnodeint_end(dlistint_t **head, const int n)
{
	dlistint_t *new, *head_cpy;

	if (head == NULL)
	{
		return (NULL);
	}
	if (*head == NULL)
	{
		*head = malloc(sizeof(dlistint_t));
		if (*head == NULL)
		{
			return (NULL);
		}
		(*head)->n = n;
		return (*head);
	}
	new = malloc(sizeof(dlistint_t));
	if (new == NULL)
	{
		return (NULL);
	}
	new->n = n;
	new->next = NULL;
	head_cpy = *head;
	while (head_cpy != NULL)
	{
		if (head_cpy->next == NULL)
		{
			new->prev = head_cpy;
			head_cpy->next = new;
			return (new);
		}
		head_cpy = head_cpy->next;
	}
	free(new);
	return (NULL);
}
