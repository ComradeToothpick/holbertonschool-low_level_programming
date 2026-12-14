#include "main.h"

/**
 * _puts_recursion - Prints a string, followed by a new line
 * @s: The memory address of the beginning of the string to print
 */
void _puts_recursion(char *s)
{
	int length;
	char c;

	length = 0;
	c = '0';
	while (c != 0)
	{
		c = *(s + length++);
		if (c != 0)
		{
			_putchar(c);
		}
	}
	_putchar('\n');
}
