#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include "hash_tables.h"

/**
 * hash_table_set - Adds an element to the given hash table
 * @ht: The pointer to the hash table
 * @key: The key of the new node
 * @value: The value of the new node
 * Return: 1 on success, otherwise 0
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *new_node;

	if (ht == NULL || key == NULL)
		return (0);
	if (*key == 0 || ht->array == NULL)
		return (0);
	index = key_index((const unsigned char *) key, ht->size);
	new_node = add_node_end(&(ht->array[index]), key, value);
	if (new_node == NULL)
		return (0);
	return (1);
}

/**
 * add_node_end - Adds a node to the end of a linked list
 * @head: The linked list to append to
 * @str: The string to include in the node
 * Return: The address of the new node, or NULL if it failed
 */
hash_node_t *add_node_end(hash_node_t **head, const char *key, const char *value)
{
	hash_node_t *head_copy;
	hash_node_t *new_node;

	new_node = malloc(sizeof(hash_node_t));
	if (new_node == NULL)
	{
		return (NULL);
	}
	new_node->key = strdup(key);
	new_node->value = strdup(value);
	new_node->next = NULL;
	head_copy = *head;
	if (head_copy == NULL)
	{
		*head = new_node;
		return (new_node);
	}
	else
	{
		while (head_copy->next != NULL)
		{
			head_copy = head_copy->next;
		}
		head_copy->next = new_node;
		return (new_node);
	}
}
