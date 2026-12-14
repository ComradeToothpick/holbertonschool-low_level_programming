#include "main.h"

/**
 * factorial - Recusively calculates n!
 * @n: The next number in the stack
 * Return: n * factorial(n - 1), or -1 if n < 0
 */
int factorial(int n)
{
	if (n == 0)
		return (1);
	if (n < 0)
		return (-1);
	return (n * factorial(n - 1));
}
