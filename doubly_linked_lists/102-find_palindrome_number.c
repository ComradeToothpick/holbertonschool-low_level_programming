#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>

/**
 * int_to_str - converts integer to string
 * @num: the input
 * @str: the string int turns into
 *
 * Return: the string int turns into
 */
char * _int_to_str(int num)
{
	char *str;
	int pow_ten, temp, sign;
	char newchar;
	int i = 0;
	int length = 0;

	sign = 1;
	if (num < 0)
	{
		sign = -1;
		length++;
		i++;
	}
	for (pow_ten = 1; pow_ten < sign * num; pow_ten *= 10)
		length++;
	str = malloc(length);
	while (pow_ten > 1)
	{
		pow_ten /= 10;
		temp = sign * (num - num % pow_ten)/pow_ten;
		num -= sign * temp * pow_ten;
		newchar = temp + '0';
		str[i] = newchar;
		i++;
	}
	if (sign == -1)
		str[0] = '-';
	return (str);
}
/**
 * is_palindrome - checks the given number to see if it is a palindrome
 * @n: The number to check
 * Return: true if it is a palindrome, otherwise false
 */
bool is_palindrome(int n)
{
	char *str;
	str = _int_to_str(n);
	if (str == NULL)
	{
		printf("OOM\n");
		exit(1);
	}
	char c1, c2;
	int len = strlen(str);
	len--;
	int i = 0;
	while (i <= len / 2)
	{
		c1 = *(str + i);
		c2 = *(str + len - i);
		if (c1 != c2)
		{
			free(str);
			return (false);
		}
		i++;
	}
	free(str);
	return (true);
}

/**
 * find_palindrome_numbers - Finds the largest palindrome composite number
 * that is the product of two 3 digit numbers
 */
int find_palindrome_numbers(void)
{
	int num1 = 999;
	int num2 = 999;
	int product;
	int largest_palindrome = 10000;
	while (num1 >= 100)
	{
		num2 = num1;
		while (num2 >= 100)
		{
			product = num1 * num2;
			if (product < largest_palindrome)
			{
				num2 = 99;
				continue;
			}
			if (is_palindrome(product))
			{
				largest_palindrome = num1 * num2;
				num2 = 99;
			}
			num2--;
		}
		num1--;
	}
	return (largest_palindrome);
}

/**
 * main - Entry point
 * Return: always 0
 */
int main(void)
{
	char *str;
	int output;

	output = find_palindrome_numbers();
	str = _int_to_str(output);
	if (str != NULL)
		write(1, str, strlen(str));
	free(str);
	return (0);
}
