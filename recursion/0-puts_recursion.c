#include "main.h"

/**
 * _puts_recursion - Prints a string, followed by a new line
 * @s: The memory address of the beginning of the string to print
 */
void _puts_recursion(char *s)
{
	char c;

	c = '0';
	c = *(s);
	if (c != 0)
	{
		_putchar(c);
		_puts_recursion(s + 1);
	}
	else
	{
		_putchar('\n');
	}
}
