#include <stdio.h>

/**
 * premain - Example of code that runs before main
 */
void __attribute__ ((constructor)) premain()
{
	printf("You're beat! and yet, you must allow,\n"
			"I bore my house upon my back!\n");
}
