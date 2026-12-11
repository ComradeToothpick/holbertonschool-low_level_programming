#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "hash_tables.h"

/**
 * hash_table_delete - Deletes the contents of a given hash table
 * @ht: The address of the hash table to be printed
 */
void hash_table_delete(const hash_table_t *ht)
{
	unsigned long int i;
	hash_node_t *head_cpy, *prev_cpy;

	if (ht == NULL)
		return;
	if (ht->array == NULL)
		return;
	i = 0;
	while (i < ht->size)
	{
		head_cpy = ht->array[i];
		while (head_cpy != NULL)
		{
			prev_cpy = head_cpy;
			head_cpy = head_cpy->next;
			free(prev_cpy->key);
			free(prev_cpy->value);
			free(prev_cpy);
		}
		i++;
	}
	free(ht->array);
	free((void *) ht);
}
