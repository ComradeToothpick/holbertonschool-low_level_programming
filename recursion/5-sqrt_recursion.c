#include "main.h"

/**
 * _sqrt_recursion - Calculates the square root of n recursively
 * @n: The number to get the square root of
 * Return: a * a = n
 */
int _sqrt_recursion(int n)
{
	return (not_a_loop(n, 0));
}

/**
 * not_a_loop - Loops through values of i to find sqrt(n)
 * @n: Number to find sqrt of
 * @i: Current number to check
 * Return: -1 if i == n, i if i * i == n, or not_a_loop(n, i + 1)
 */
int not_a_loop(int n, int i)
{
	if (i >= n)
		return (-1);
	if (i * i == n)
		return (i);
	return (not_a_loop(n, i + 1));
}
