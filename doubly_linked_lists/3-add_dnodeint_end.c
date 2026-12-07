#include <stddef.h>
#include <stdio.h>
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
	dlistint_t *new;
	dlistint_t *head_cpy;

	if (head == NULL)
		return (NULL);
	if (*head == NULL)
	{
		*head = malloc(sizeof(dlistint_t));
		if (*head == NULL)
			return (NULL);
		(*head)->n = n;
		return (*head);
	}
	new = malloc(sizeof(dlistint_t));
	if (new == NULL)
		return (NULL);
	new->n = n;
	new->next = *head;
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
		if (head_cpy == NULL || head_cpy->next == *head)
		{
			new->prev = head_cpy;
			head_cpy->next = new;
			return (new);
		}
	}
	free(new);
	return (NULL);
}
