#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "hash_tables.h"

/**
 * hash_table_create - creates a hash table with the given size
 * @size: The maximum number of elements to be contained in the hash table
 * Return: A pointer to the newly created hash table, or NULL on fail
 */
hash_table_t *hash_table_create(unsigned long int size)
{
	unsigned long int i;
	hash_table_t *new;
	hash_node_t **array;

	i = 0;
	new = malloc(sizeof(hash_table_t));
	if (new == NULL)
		return (NULL);
	array = malloc(sizeof(hash_node_t *) * size);
	if (array == NULL)
	{
		free(new);
		return (NULL);
	}
	new->array = array;
	while (i < size)
	{
		new->array[i] = NULL;
		i++;
	}
	new->size = size;
	return (new);
}
