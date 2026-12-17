#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <stddef.h>
#include <string.h>
#include "main.h"

/**
 * append_text_to_file - Appends text at the end of a file
 * @filename: The name of the file to append to
 * @text_content: The content to append to the end of the file
 * Return: 1 on success, 0 on fail
 */
int append_text_to_file(const char *filename, char *text_content)
{
	ssize_t write_count;
	int filedes;

	write_count = 0;
	if (filename == NULL)
		return (-1);
	filedes = open(filename, O_WRONLY | O_APPEND);
	if (filedes == -1)
		return (-1);
	if (text_content != NULL)
	{
		write_count = write(filedes, text_content, strlen(text_content));
		if (write_count == -1)
			return (-1);
	}
	return (1);
}
