#include <stddef.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include "main.h"

/**
 * create_file - Creates a file
 * @filename: The name of the new file
 * @text_content: A NULL terminated string to write to the file
 * Return: 1 on success, -1 on fail
 */
int create_file(const char *filename, char *text_content)
{
	ssize_t write_count;
	int filedes;

	if (filename == NULL)
		return (-1);
	if (text_content == NULL)
		text_content = "";
	filedes = open(filename, O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
	if (filedes == -1)
		return (-1);
	write_count = write(filedes, text_content, strlen(text_content));
	close(filedes);
	if (write_count == -1)
	{
		return (-1);
	}
	return (1);
}
