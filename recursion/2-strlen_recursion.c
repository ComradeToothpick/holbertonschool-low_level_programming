#include "main.h"

/**
 * _strlen_recursion - Returns the length of the given string,
 * calculated recursively
 * @s: The address of the start of the string to count
 * Return: 0 if c == \0, otherwise 1 + recursive sum
 */
int _strlen_recursion(char *s)
{
	char c;

	c = *s;
	if (c == 0)
		return (0);
	return (1 + _strlen_recursion(s + 1));
}
