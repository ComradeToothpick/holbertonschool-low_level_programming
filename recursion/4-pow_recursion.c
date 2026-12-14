#include "main.h"

/**
 * _pow_recursion - Calculates x to the power of y recursively
 * @x: The base
 * @y: The power
 * Return: -1 if y < 0, 1 if y == 0, or x * _pow_recursion(x, y - 1)
 */
int _pow_recursion(int x, int y)
{
	if (y < 0)
		return (-1);
	if (y == 0)
		return (1);
	return (x * _pow_recursion(x, y - 1));
}
