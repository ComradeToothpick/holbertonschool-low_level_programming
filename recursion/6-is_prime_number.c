#include "main.h"

/**
 * is_prime_number - Uses recursion to find if @n is prime
 * @n: The number to check if it is prime or not
 * Return: 1 if n is prime, otherwise 0
 */
int is_prime_number(int n)
{
	return (not_a_loop(n, 2));
}

/**
 * not_a_loop - uses recursion to loop over numbers i < n/2
 * to check if n % i != 0
 * @n: The original number to check against
 * @i: The itteration to check
 * Return: 0 if n % i == 0, or 1 if i > n / 2, or not_a_loop(n, i + 1)
 */
int not_a_loop(int n, int i)
{
	if (n <= 1)
		return (0);
	if (i >= n / 2 && n % i != 0)
		return (1);
	if (n % i == 0)
		return (0);
	return (not_a_loop(n, i + 1));
}
