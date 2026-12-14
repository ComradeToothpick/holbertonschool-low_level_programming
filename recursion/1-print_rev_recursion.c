#include "main.h"

/**
 * _print_rev_recursion - Prints a string in reverse
 * @s: The memory address of the beginning of the string to print
 */
void _print_rev_recursion(char *s)
{
	char c;

	c = '0';
	c = *(s);
	if (c != 0)
	{
		_print_rev_recursion(s + 1);
		_putchar(c);
	}
}
