#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "lists.h"

/**
 * add_node - Adds a node to the beggining of a linked list
 * @head: The linked list to prepend to
 * @str: The string to include in the node
 * Return: The address of the new element, or NULL if it failed
 */
list_t *add_node(list_t **head, const char *str)
{
	list_t *new_node;

	new_node = malloc(sizeof(list_t));
	if (new_node == NULL)
	{
		return (NULL);
	}
	(*new_node).str = strdup(str);
	(*new_node).len = _strlen(str);
	(*new_node).next = *head;
	*head = new_node;
	return (*head);
}

/**
 * _strlen - returns the length of a string excluding null char
 * @str: The string to get the length of
 * Return: The length of the string excluding null char
 */
unsigned int _strlen(const char *str)
{
	unsigned int i;
	char c;

	i = 0;
	c = '0';
	while (c != 0)
	{
		c = *(str + i);
		if (c != 0)
		{
			i++;
		}
	}
	return (i);
}
