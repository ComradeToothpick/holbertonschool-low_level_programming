#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include "hash_tables.h"

/**
 * hash_table_get - Retrieves the value of the entry in the hash table with
 * the given key @key
 * @ht: The memory address of the hash table to search
 * @key: The key to match with in the hash table
 * Return: The pointer to the first character of the value, or NULL on fail
 */
char *hash_table_get(const hash_table_t *ht, const char *key)
{
	hash_node_t *head_cpy;
	unsigned long int index;

	if (ht == NULL || key == NULL)
		return (NULL);
	index = key_index((const unsigned char *) key, ht->size);
	head_cpy = ht->array[index];
	while (head_cpy != NULL)
	{
		if (strcmp(head_cpy->key, key) == 0)
		{
			return (head_cpy->value);
		}
		head_cpy = head_cpy->next;
	}
	return (NULL);
}
