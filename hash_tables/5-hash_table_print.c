#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "hash_tables.h"

/**
 * hash_table_print - Prints the contents of a given hash table
 * @ht: The address of the hash table to be printed
 */
void hash_table_print(const hash_table_t *ht)
{
	unsigned long int i, j;
	hash_node_t *head_cpy;

	i = 0;
	j = 0;
	printf("{");
	while (i < ht->size)
	{
		head_cpy = ht->array[i];
		if (head_cpy != NULL && j > 0)
			printf(", ");
		while (head_cpy != NULL)
		{
			j++;
			printf("'%s': '%s'", head_cpy->key, head_cpy->value);
			head_cpy = head_cpy->next;
			if (head_cpy != NULL)
				printf(", ");
		}
		i++;
	}
	printf("}\n");
}
