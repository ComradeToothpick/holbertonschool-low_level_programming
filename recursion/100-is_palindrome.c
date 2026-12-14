#include "main.h"

/**
 * is_palindrome - Checks if a string is a palindrome
 * @s: The address of the start of the string
 * Return: 1 if yes, otherwise 0
 */
int is_palindrome(char *s)
{
	int len;

	len = not_a_loop_len(s, 0) - 1;
	return (not_a_loop_str(s, len, 0));
}

/**
 * not_a_loop_str - loops through positions in s and compares them
 * @s: The address of the beginning of the string
 * @len: Total string length
 * @i: The current position in the string
 * Return: 0 if discrepency, 1 if i >= len - i,
 * otherwise not_a_loop_str(s, len, i + 1)
 */
int not_a_loop_str(char *s, int len, int i)
{
	char c, d;

	if (i >= len - i)
		return (1);
	c = *(s + i);
	d = *(s + len - i);
	if (c != d)
		return (0);
	return (not_a_loop_str(s, len, i + 1));
}

/**
 * not_a_loop_len - counts the length of the string s recursively
 * @s: The address of the string to check
 * @i: The position in s
 * Return: 0 if *(s + i) == 0, otherwise 1 + not_a_loop_len(s, i + 1)
 */
int not_a_loop_len(char *s, int i)
{
	if (*(s + i) == 0)
		return (0);
	return (1 + not_a_loop_len(s, i + 1));
}
