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
	new_node = add_node(&(ht->array[index]), key, value);
	if (new_node == NULL)
		return (0);
	return (1);
}

/**
 * add_node - Updates the value of a node if the key is already in use, or
 * adds a node to the start of a linked list
 * @head: The linked list to append to
 * @key: The key to include in the node
 * @value: The value to include in the node
 * Return: The address of the new node, or NULL if it failed
 */
hash_node_t *add_node(hash_node_t **head, const char *key, const char *value)
{
	hash_node_t *head_cpy;
	hash_node_t *new_node;

	head_cpy = *head;
	while (head_cpy != NULL)
	{
		if (strcmp(head_cpy->key, key) == 0)
		{
			free(head_cpy->value);
			head_cpy->value = strdup(value);
			return (head_cpy);
		}
		head_cpy = head_cpy->next;
	}

	new_node = malloc(sizeof(hash_node_t));
	if (new_node == NULL)
	{
		return (NULL);
	}
	new_node->key = strdup(key);
	new_node->value = strdup(value);
	new_node->next = *head;
	*head = new_node;
	return (new_node);
}
