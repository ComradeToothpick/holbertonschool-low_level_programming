#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "hash_tables.h"

/**
 * key_index - Generates and returns an index for a hash table of size @size
 * @key: The pointer to the begining of the key string
 * @size: The number of elements in the hash table
 * Return: The index of the key in the hash table
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	unsigned long int output;

	output = hash_djb2(key);
	return (output % size);
}
